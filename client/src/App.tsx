import { useEffect, useMemo, useRef, useState } from "react";
import {
  BuildingType,
  ClientCommand,
  EntityState,
  ServerMessage,
  ServerSnapshot,
  UnitType,
  Vector2,
} from "./protocol";

const TILE_SIZE = 14;
const VIEW_PADDING = 8;

type SelectionState = {
  ids: string[];
  rectangle?: { start: Vector2; end: Vector2 };
};

const BUILDING_ACTIONS: { label: string; type: BuildingType }[] = [
  { label: "Power", type: "powerPlant" },
  { label: "Refinery", type: "refinery" },
  { label: "Silo", type: "silo" },
  { label: "Factory", type: "factory" },
  { label: "Turret", type: "turret" },
];

const UNIT_ACTIONS: { label: string; type: UnitType }[] = [
  { label: "Builder", type: "builder" },
  { label: "Harvester", type: "harvester" },
  { label: "Scout", type: "scout" },
  { label: "Tank", type: "tank" },
];

const getEntityAt = (entities: EntityState[], position: Vector2, radius: number) =>
  entities.find(
    (entity) =>
      Math.abs(entity.position.x - position.x) < radius &&
      Math.abs(entity.position.y - position.y) < radius,
  );

const clamp = (value: number, min: number, max: number) =>
  Math.max(min, Math.min(max, value));

export default function App() {
  const [playerId, setPlayerId] = useState<string | null>(null);
  const [snapshot, setSnapshot] = useState<ServerSnapshot | null>(null);
  const [selection, setSelection] = useState<SelectionState>({ ids: [] });
  const [buildMode, setBuildMode] = useState<BuildingType | null>(null);
  const canvasRef = useRef<HTMLCanvasElement | null>(null);
  const socketRef = useRef<WebSocket | null>(null);
  const latestSnapshotRef = useRef<ServerSnapshot | null>(null);
  const previousSnapshotRef = useRef<ServerSnapshot | null>(null);
  const snapshotTimeRef = useRef<number>(0);
  const cameraRef = useRef({ x: 0, y: 0, zoom: 1 });
  const pointerDragRef = useRef<{
    active: boolean;
    start: Vector2;
    button: number;
    cameraStart: Vector2;
  }>({ active: false, start: { x: 0, y: 0 }, button: 0, cameraStart: { x: 0, y: 0 } });

  const playerName = useMemo(() => {
    const suffix = Math.floor(100 + Math.random() * 900);
    return `Commander ${suffix}`;
  }, []);

  useEffect(() => {
    const socket = new WebSocket("ws://localhost:8080");
    socketRef.current = socket;
    socket.addEventListener("open", () => {
      const joinCommand: ClientCommand = { type: "join", name: playerName };
      socket.send(JSON.stringify(joinCommand));
    });
    socket.addEventListener("message", (event) => {
      const message = JSON.parse(event.data) as ServerMessage;
      if (message.type === "welcome") {
        setPlayerId(message.playerId);
        return;
      }
      if (message.type === "snapshot") {
        previousSnapshotRef.current = latestSnapshotRef.current;
        latestSnapshotRef.current = message;
        snapshotTimeRef.current = performance.now();
        setSnapshot(message);
      }
    });
    return () => {
      socket.close();
    };
  }, [playerName]);

  useEffect(() => {
    if (!snapshot) {
      return;
    }
    if (cameraRef.current.x === 0 && cameraRef.current.y === 0) {
      cameraRef.current = {
        x: snapshot.map.width / 2,
        y: snapshot.map.height / 2,
        zoom: 1,
      };
    }
  }, [snapshot]);

  useEffect(() => {
    let animationFrame = 0;
    const render = () => {
      const canvas = canvasRef.current;
      const ctx = canvas?.getContext("2d");
      const activeSnapshot = latestSnapshotRef.current;
      if (!canvas || !ctx || !activeSnapshot) {
        animationFrame = requestAnimationFrame(render);
        return;
      }
      const rect = canvas.getBoundingClientRect();
      canvas.width = rect.width * devicePixelRatio;
      canvas.height = rect.height * devicePixelRatio;
      ctx.scale(devicePixelRatio, devicePixelRatio);
      const camera = cameraRef.current;
      ctx.clearRect(0, 0, rect.width, rect.height);
      ctx.save();
      ctx.translate(rect.width / 2, rect.height / 2);
      ctx.scale(camera.zoom, camera.zoom);
      ctx.translate(-camera.x * TILE_SIZE, -camera.y * TILE_SIZE);
      drawMap(ctx, activeSnapshot, camera);
      const now = performance.now();
      const interpolation = clamp((now - snapshotTimeRef.current) / 100, 0, 1);
      drawEntities(
        ctx,
        activeSnapshot,
        previousSnapshotRef.current,
        interpolation,
        playerId,
        selection.ids,
      );
      if (selection.rectangle) {
        drawSelectionRectangle(ctx, selection.rectangle);
      }
      ctx.restore();
      animationFrame = requestAnimationFrame(render);
    };
    animationFrame = requestAnimationFrame(render);
    return () => cancelAnimationFrame(animationFrame);
  }, [playerId, selection]);

  useEffect(() => {
    const handleKey = (event: KeyboardEvent) => {
      if (!snapshot) {
        return;
      }
      const speed = event.shiftKey ? 2.4 : 1.4;
      if (event.key === "w" || event.key === "ArrowUp") {
        cameraRef.current.y = clamp(
          cameraRef.current.y - speed,
          VIEW_PADDING,
          snapshot.map.height - VIEW_PADDING,
        );
      }
      if (event.key === "s" || event.key === "ArrowDown") {
        cameraRef.current.y = clamp(
          cameraRef.current.y + speed,
          VIEW_PADDING,
          snapshot.map.height - VIEW_PADDING,
        );
      }
      if (event.key === "a" || event.key === "ArrowLeft") {
        cameraRef.current.x = clamp(
          cameraRef.current.x - speed,
          VIEW_PADDING,
          snapshot.map.width - VIEW_PADDING,
        );
      }
      if (event.key === "d" || event.key === "ArrowRight") {
        cameraRef.current.x = clamp(
          cameraRef.current.x + speed,
          VIEW_PADDING,
          snapshot.map.width - VIEW_PADDING,
        );
      }
    };
    window.addEventListener("keydown", handleKey);
    return () => window.removeEventListener("keydown", handleKey);
  }, [snapshot]);

  const sendCommand = (command: ClientCommand) => {
    socketRef.current?.send(JSON.stringify(command));
  };

  const handleMouseDown = (event: React.MouseEvent) => {
    if (!canvasRef.current || !snapshot) {
      return;
    }
    if (event.button === 2) {
      return;
    }
    const world = getWorldPosition(event, canvasRef.current, cameraRef.current);
    pointerDragRef.current = {
      active: true,
      start: world,
      button: event.button,
      cameraStart: { x: cameraRef.current.x, y: cameraRef.current.y },
    };
    if (event.button === 0 && buildMode) {
      event.preventDefault();
      const builder = snapshot.entities.find(
        (entity) =>
          entity.ownerId === playerId && entity.kind === "unit" && entity.type === "builder",
      );
      if (builder) {
        sendCommand({
          type: "build",
          entityId: builder.id,
          building: buildMode,
          tile: { x: Math.floor(world.x), y: Math.floor(world.y) },
        });
      }
      setBuildMode(null);
    }
  };

  const handleMouseMove = (event: React.MouseEvent) => {
    if (!pointerDragRef.current.active || !canvasRef.current || !snapshot) {
      return;
    }
    const world = getWorldPosition(event, canvasRef.current, cameraRef.current);
    if (pointerDragRef.current.button === 1) {
      const deltaX = world.x - pointerDragRef.current.start.x;
      const deltaY = world.y - pointerDragRef.current.start.y;
      cameraRef.current.x = clamp(
        pointerDragRef.current.cameraStart.x - deltaX,
        VIEW_PADDING,
        snapshot.map.width - VIEW_PADDING,
      );
      cameraRef.current.y = clamp(
        pointerDragRef.current.cameraStart.y - deltaY,
        VIEW_PADDING,
        snapshot.map.height - VIEW_PADDING,
      );
      return;
    }
    if (pointerDragRef.current.button === 0 && !buildMode) {
      setSelection((current) => ({
        ...current,
        rectangle: { start: pointerDragRef.current.start, end: world },
      }));
    }
  };

  const handleMouseUp = (event: React.MouseEvent) => {
    if (!pointerDragRef.current.active || !snapshot) {
      return;
    }
    const world = getWorldPosition(event, event.currentTarget, cameraRef.current);
    if (pointerDragRef.current.button === 0 && !buildMode) {
      const dragDistance = Math.hypot(
        world.x - pointerDragRef.current.start.x,
        world.y - pointerDragRef.current.start.y,
      );
      if (dragDistance < 0.4) {
        const clickedEntity = getEntityAt(snapshot.entities, world, 0.6);
        if (clickedEntity?.ownerId === playerId) {
          setSelection({ ids: [clickedEntity.id] });
        } else {
          setSelection({ ids: [] });
        }
      } else {
        const rect = selection.rectangle;
        if (rect) {
          const minX = Math.min(rect.start.x, rect.end.x);
          const maxX = Math.max(rect.start.x, rect.end.x);
          const minY = Math.min(rect.start.y, rect.end.y);
          const maxY = Math.max(rect.start.y, rect.end.y);
          const selectedIds = snapshot.entities
            .filter(
              (entity) =>
                entity.ownerId === playerId &&
                entity.kind === "unit" &&
                entity.position.x >= minX &&
                entity.position.x <= maxX &&
                entity.position.y >= minY &&
                entity.position.y <= maxY,
            )
            .map((entity) => entity.id);
          setSelection({ ids: selectedIds });
        }
      }
    }
    pointerDragRef.current.active = false;
    setSelection((current) => ({ ...current, rectangle: undefined }));
  };

  const handleContextMenu = (event: React.MouseEvent) => {
    event.preventDefault();
    if (!snapshot || selection.ids.length === 0) {
      return;
    }
    const world = getWorldPosition(event, event.currentTarget, cameraRef.current);
    const targetEntity = getEntityAt(snapshot.entities, world, 0.7);
    if (targetEntity && targetEntity.ownerId !== playerId) {
      selection.ids.forEach((entityId) => {
        sendCommand({ type: "attack", entityId, targetId: targetEntity.id });
      });
      return;
    }
    const tileIndex =
      Math.floor(world.y) * snapshot.map.width + Math.floor(world.x);
    const tile = snapshot.map.tiles[tileIndex];
    if (tile?.type === "spice") {
      selection.ids.forEach((entityId) => {
        sendCommand({ type: "harvest", entityId, tile: { x: world.x, y: world.y } });
      });
      return;
    }
    selection.ids.forEach((entityId) => {
      sendCommand({ type: "move", entityId, destination: world });
    });
  };

  const handleWheel = (event: React.WheelEvent) => {
    event.preventDefault();
    cameraRef.current.zoom = clamp(
      cameraRef.current.zoom - event.deltaY * 0.001,
      0.6,
      1.6,
    );
  };

  const selectedEntities = snapshot
    ? snapshot.entities.filter((entity) => selection.ids.includes(entity.id))
    : [];
  const selected = selectedEntities[0];
  const activePlayer = snapshot?.players.find((player) => player.id === playerId);

  const canBuild = selected?.type === "builder";
  const canProduce = selected?.type === "factory";

  return (
    <>
      <div className="canvas-wrap">
        <canvas
          ref={canvasRef}
          onMouseDown={handleMouseDown}
          onMouseMove={handleMouseMove}
          onMouseUp={handleMouseUp}
          onContextMenu={handleContextMenu}
          onWheel={handleWheel}
        />
        <div className="status">
          <div>Room: {snapshot ? "Online match" : "Connecting..."}</div>
          <div>Commander: {playerName}</div>
          <div>Selection: {selection.ids.length}</div>
        </div>
        {snapshot?.events.length ? (
          <div className="events">
            {snapshot.events.map((event, index) => (
              <div key={index}>{event}</div>
            ))}
          </div>
        ) : null}
      </div>
      <div className="hud">
        <div className="hud-section">
          <strong>Credits:</strong> {activePlayer?.credits ?? 0}
          <strong>Power:</strong>{" "}
          {activePlayer ? `${activePlayer.powerUsed}/${activePlayer.power}` : "--"}
        </div>
        <div className="hud-section">
          {canBuild &&
            BUILDING_ACTIONS.map((action) => (
              <button
                key={action.type}
                className={buildMode === action.type ? "active" : ""}
                onClick={() =>
                  setBuildMode((current) => (current === action.type ? null : action.type))
                }
              >
                {action.label}
              </button>
            ))}
          {canProduce &&
            UNIT_ACTIONS.map((action) => (
              <button
                key={action.type}
                onClick={() =>
                  sendCommand({ type: "produce", buildingId: selected.id, unit: action.type })
                }
              >
                {action.label}
              </button>
            ))}
          {!canBuild && !canProduce && <span>Обери будівельника або фабрику</span>}
        </div>
        <div className="hud-section">
          {snapshot?.winnerId ? (
            <strong>
              {snapshot.winnerId === playerId ? "Перемога!" : "Поразка"}
            </strong>
          ) : (
            <span>WASD або середня кнопка — панорамування</span>
          )}
        </div>
      </div>
    </>
  );
}

const getWorldPosition = (
  event: React.MouseEvent,
  canvas: HTMLCanvasElement,
  camera: { x: number; y: number; zoom: number },
) => {
  const rect = canvas.getBoundingClientRect();
  const x = (event.clientX - rect.left - rect.width / 2) / camera.zoom;
  const y = (event.clientY - rect.top - rect.height / 2) / camera.zoom;
  return {
    x: x / TILE_SIZE + camera.x,
    y: y / TILE_SIZE + camera.y,
  };
};

const drawMap = (
  ctx: CanvasRenderingContext2D,
  snapshot: ServerSnapshot,
  camera: { x: number; y: number; zoom: number },
) => {
  const { width, height, tiles } = snapshot.map;
  const startX = clamp(Math.floor(camera.x - 28), 0, width);
  const endX = clamp(Math.floor(camera.x + 28), 0, width);
  const startY = clamp(Math.floor(camera.y - 20), 0, height);
  const endY = clamp(Math.floor(camera.y + 20), 0, height);
  for (let y = startY; y < endY; y += 1) {
    for (let x = startX; x < endX; x += 1) {
      const index = y * width + x;
      const tile = tiles[index];
      const isVisible = snapshot.visibility.data[index] === 1;
      const color = getTileColor(tile.type);
      ctx.fillStyle = isVisible ? color : "#0f0d0b";
      ctx.fillRect(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE);
      if (tile.type === "spice" && isVisible) {
        ctx.fillStyle = tile.spice > 0 ? "#e5c35c" : "#6a5743";
        ctx.fillRect(
          x * TILE_SIZE + TILE_SIZE * 0.2,
          y * TILE_SIZE + TILE_SIZE * 0.2,
          TILE_SIZE * 0.6,
          TILE_SIZE * 0.6,
        );
      }
    }
  }
};

const drawEntities = (
  ctx: CanvasRenderingContext2D,
  snapshot: ServerSnapshot,
  previousSnapshot: ServerSnapshot | null,
  interpolation: number,
  playerId: string | null,
  selectedIds: string[],
) => {
  const playerColorMap = new Map(snapshot.players.map((player) => [player.id, player.color]));
  const previousEntities = new Map(
    previousSnapshot?.entities.map((entity) => [entity.id, entity]) ?? [],
  );
  snapshot.entities.forEach((entity) => {
    const previous = previousEntities.get(entity.id);
    const position = previous
      ? {
          x: previous.position.x + (entity.position.x - previous.position.x) * interpolation,
          y: previous.position.y + (entity.position.y - previous.position.y) * interpolation,
        }
      : entity.position;
    const color = playerColorMap.get(entity.ownerId) ?? "#d7d2cb";
    const isSelected = selectedIds.includes(entity.id);
    if (entity.kind === "unit") {
      ctx.fillStyle = color;
      ctx.beginPath();
      ctx.arc(
        position.x * TILE_SIZE,
        position.y * TILE_SIZE,
        TILE_SIZE * 0.3,
        0,
        Math.PI * 2,
      );
      ctx.fill();
    } else {
      ctx.fillStyle = color;
      ctx.fillRect(
        position.x * TILE_SIZE - TILE_SIZE * 0.4,
        position.y * TILE_SIZE - TILE_SIZE * 0.4,
        TILE_SIZE * 0.8,
        TILE_SIZE * 0.8,
      );
    }
    if (isSelected && entity.ownerId === playerId) {
      ctx.strokeStyle = "#ffffff";
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.arc(
        position.x * TILE_SIZE,
        position.y * TILE_SIZE,
        TILE_SIZE * 0.5,
        0,
        Math.PI * 2,
      );
      ctx.stroke();
    }
  });
};

const drawSelectionRectangle = (
  ctx: CanvasRenderingContext2D,
  rect: { start: Vector2; end: Vector2 },
) => {
  ctx.strokeStyle = "rgba(255, 255, 255, 0.6)";
  ctx.lineWidth = 1;
  ctx.setLineDash([4, 3]);
  ctx.strokeRect(
    rect.start.x * TILE_SIZE,
    rect.start.y * TILE_SIZE,
    (rect.end.x - rect.start.x) * TILE_SIZE,
    (rect.end.y - rect.start.y) * TILE_SIZE,
  );
  ctx.setLineDash([]);
};

const getTileColor = (type: string) => {
  switch (type) {
    case "sand":
      return "#c8a46c";
    case "rock":
      return "#7b6b5f";
    case "buildable":
      return "#9b7e55";
    case "spice":
      return "#c7a75b";
    default:
      return "#c8a46c";
  }
};
