import { randomUUID } from "node:crypto";
import {
  BuildingType,
  ClientCommand,
  EntityState,
  MapTileState,
  PlayerState,
  ServerSnapshot,
  TileType,
  UnitType,
  Vector2,
} from "./protocol.js";

type Order =
  | { type: "move"; destination: Vector2 }
  | { type: "attack"; targetId: string }
  | { type: "harvest"; tile: Vector2 }
  | { type: "idle" };

type UnitRuntime = EntityState & {
  kind: "unit";
  type: UnitType;
  speed: number;
  range: number;
  attackDamage: number;
  cargo: number;
  cargoCapacity: number;
  order: Order;
  lastHarvesterTick: number;
};

type BuildingRuntime = EntityState & {
  kind: "building";
  type: BuildingType;
  queue: UnitType[];
  productionTicks: number;
};

type RuntimeEntity = UnitRuntime | BuildingRuntime;

type RoomOptions = {
  width: number;
  height: number;
};

const BUILDING_COST: Record<BuildingType, number> = {
  hq: 0,
  powerPlant: 200,
  refinery: 300,
  silo: 150,
  factory: 400,
  turret: 250,
};

const UNIT_COST: Record<UnitType, number> = {
  builder: 100,
  harvester: 250,
  scout: 120,
  tank: 300,
};

const UNIT_STATS: Record<
  UnitType,
  Pick<UnitRuntime, "speed" | "range" | "attackDamage" | "cargoCapacity">
> = {
  builder: { speed: 2.2, range: 0, attackDamage: 0, cargoCapacity: 0 },
  harvester: { speed: 1.2, range: 0, attackDamage: 0, cargoCapacity: 140 },
  scout: { speed: 3.2, range: 1.2, attackDamage: 8, cargoCapacity: 0 },
  tank: { speed: 1.5, range: 1.4, attackDamage: 18, cargoCapacity: 0 },
};

const BUILDING_HP: Record<BuildingType, number> = {
  hq: 900,
  powerPlant: 400,
  refinery: 500,
  silo: 300,
  factory: 550,
  turret: 350,
};

const UNIT_HP: Record<UnitType, number> = {
  builder: 120,
  harvester: 200,
  scout: 100,
  tank: 320,
};

const VISIBILITY: Record<UnitType | BuildingType, number> = {
  builder: 5,
  harvester: 4,
  scout: 7,
  tank: 6,
  hq: 9,
  powerPlant: 5,
  refinery: 6,
  silo: 4,
  factory: 6,
  turret: 7,
};

const POWER_OUTPUT: Record<BuildingType, number> = {
  hq: 8,
  powerPlant: 16,
  refinery: 0,
  silo: 0,
  factory: 2,
  turret: 2,
};

const POWER_USAGE: Record<BuildingType, number> = {
  hq: 0,
  powerPlant: 0,
  refinery: 4,
  silo: 1,
  factory: 6,
  turret: 3,
};

const SANDWORM_CHECK_INTERVAL = 40;
const SANDWORM_BASE_CHANCE = 0.04;

const distance = (a: Vector2, b: Vector2) =>
  Math.hypot(a.x - b.x, a.y - b.y);

const clamp = (value: number, min: number, max: number) =>
  Math.max(min, Math.min(max, value));

const toIndex = (width: number, position: Vector2) =>
  Math.floor(position.y) * width + Math.floor(position.x);

const withinBounds = (width: number, height: number, position: Vector2) =>
  position.x >= 0 &&
  position.y >= 0 &&
  position.x < width &&
  position.y < height;

const hasEnoughPower = (player: PlayerState) => player.power >= player.powerUsed;

export class Room {
  readonly id: string;
  readonly width: number;
  readonly height: number;
  readonly map: MapTileState[];
  readonly players = new Map<string, PlayerState>();
  readonly entities = new Map<string, RuntimeEntity>();
  tick = 0;
  winnerId?: string;
  private events: string[] = [];

  constructor(id: string, options: RoomOptions) {
    this.id = id;
    this.width = options.width;
    this.height = options.height;
    this.map = createMap(options.width, options.height);
  }

  addPlayer(playerId: string, name: string, color: string) {
    const player: PlayerState = {
      id: playerId,
      name,
      credits: 600,
      power: 0,
      powerUsed: 0,
      color,
    };
    this.players.set(playerId, player);
    this.spawnStartingBase(playerId);
  }

  removePlayer(playerId: string) {
    this.players.delete(playerId);
    for (const entity of this.entities.values()) {
      if (entity.ownerId === playerId) {
        entity.isAlive = false;
      }
    }
  }

  handleCommand(playerId: string, command: ClientCommand) {
    if (this.winnerId) {
      return;
    }
    const player = this.players.get(playerId);
    if (!player) {
      return;
    }
    if (command.type === "join") {
      return;
    }
    if (command.type === "produce") {
      const building = this.entities.get(command.buildingId);
      if (!building || building.kind !== "building") {
        return;
      }
      if (building.ownerId !== playerId || building.type !== "factory") {
        return;
      }
      const cost = UNIT_COST[command.unit];
      if (player.credits < cost) {
        return;
      }
      player.credits -= cost;
      building.queue.push(command.unit);
      return;
    }
    const entity = this.entities.get(command.entityId);
    if (!entity || entity.ownerId !== playerId || entity.kind !== "unit") {
      return;
    }
    if (command.type === "move") {
      entity.order = { type: "move", destination: command.destination };
      return;
    }
    if (command.type === "attack") {
      const target = this.entities.get(command.targetId);
      if (!target || target.ownerId === playerId || !target.isAlive) {
        return;
      }
      if (!this.isTargetVisible(playerId, target.position)) {
        return;
      }
      entity.order = { type: "attack", targetId: command.targetId };
      return;
    }
    if (command.type === "build") {
      if (entity.type !== "builder") {
        return;
      }
      const cost = BUILDING_COST[command.building];
      if (player.credits < cost) {
        return;
      }
      if (!withinBounds(this.width, this.height, command.tile)) {
        return;
      }
      const tileIndex = toIndex(this.width, command.tile);
      const tile = this.map[tileIndex];
      if (tile.type !== "buildable" && tile.type !== "rock") {
        return;
      }
      if (this.findEntityAtTile(command.tile)) {
        return;
      }
      player.credits -= cost;
      this.spawnBuilding(playerId, command.building, command.tile);
      return;
    }
    if (command.type === "harvest") {
      if (entity.type !== "harvester") {
        return;
      }
      entity.order = { type: "harvest", tile: command.tile };
      return;
    }
    if (command.type === "stop") {
      entity.order = { type: "idle" };
    }
  }

  update() {
    this.tick += 1;
    this.events = [];
    if (this.tick % 10 === 0) {
      this.refreshPower();
    }
    if (this.tick % SANDWORM_CHECK_INTERVAL === 0) {
      this.handleSandwormThreat();
    }
    for (const entity of this.entities.values()) {
      if (!entity.isAlive) {
        continue;
      }
      if (entity.kind === "unit") {
        this.updateUnit(entity);
      } else {
        this.updateBuilding(entity);
      }
    }
    this.cleanupDeadEntities();
    this.checkWinCondition();
  }

  buildSnapshot(playerId: string): ServerSnapshot {
    const visibility = this.buildVisibility(playerId);
    const entities: EntityState[] = [];
    for (const entity of this.entities.values()) {
      if (!entity.isAlive) {
        continue;
      }
      if (
        entity.ownerId === playerId ||
        this.isTargetVisible(playerId, entity.position, visibility.data)
      ) {
        entities.push({
          id: entity.id,
          ownerId: entity.ownerId,
          kind: entity.kind,
          type: entity.type,
          position: entity.position,
          hp: entity.hp,
          maxHp: entity.maxHp,
          isAlive: entity.isAlive,
        });
      }
    }
    return {
      type: "snapshot",
      tick: this.tick,
      map: {
        width: this.width,
        height: this.height,
        tiles: this.map,
      },
      players: Array.from(this.players.values()),
      entities,
      visibility,
      events: this.events,
      winnerId: this.winnerId,
    };
  }

  private spawnStartingBase(playerId: string) {
    const isFirst = Array.from(this.players.keys()).indexOf(playerId) === 0;
    const hqPosition = isFirst
      ? { x: 12, y: 12 }
      : { x: this.width - 14, y: this.height - 14 };
    this.spawnBuilding(playerId, "hq", hqPosition);
    this.spawnBuilding(playerId, "powerPlant", {
      x: hqPosition.x + 3,
      y: hqPosition.y,
    });
    this.spawnBuilding(playerId, "refinery", {
      x: hqPosition.x,
      y: hqPosition.y + 3,
    });
    this.spawnUnit(playerId, "builder", { x: hqPosition.x + 1, y: hqPosition.y + 2 });
    this.spawnUnit(playerId, "harvester", {
      x: hqPosition.x + 2,
      y: hqPosition.y + 2,
    });
    this.refreshPower();
  }

  private spawnUnit(ownerId: string, type: UnitType, position: Vector2) {
    const id = `u_${randomUUID()}`;
    const stats = UNIT_STATS[type];
    const unit: UnitRuntime = {
      id,
      ownerId,
      kind: "unit",
      type,
      position,
      hp: UNIT_HP[type],
      maxHp: UNIT_HP[type],
      isAlive: true,
      speed: stats.speed,
      range: stats.range,
      attackDamage: stats.attackDamage,
      cargo: 0,
      cargoCapacity: stats.cargoCapacity,
      order: { type: "idle" },
      lastHarvesterTick: 0,
    };
    this.entities.set(id, unit);
  }

  private spawnBuilding(ownerId: string, type: BuildingType, position: Vector2) {
    const id = `b_${randomUUID()}`;
    const building: BuildingRuntime = {
      id,
      ownerId,
      kind: "building",
      type,
      position,
      hp: BUILDING_HP[type],
      maxHp: BUILDING_HP[type],
      isAlive: true,
      queue: [],
      productionTicks: 0,
    };
    this.entities.set(id, building);
  }

  private updateUnit(unit: UnitRuntime) {
    if (unit.order.type === "move") {
      this.moveUnitTowards(unit, unit.order.destination);
      return;
    }
    if (unit.order.type === "attack") {
      const target = this.entities.get(unit.order.targetId);
      if (!target || !target.isAlive) {
        unit.order = { type: "idle" };
        return;
      }
      const targetDistance = distance(unit.position, target.position);
      if (targetDistance <= unit.range + 0.4) {
        target.hp -= unit.attackDamage;
        if (target.hp <= 0) {
          target.isAlive = false;
        }
      } else {
        this.moveUnitTowards(unit, target.position);
      }
      return;
    }
    if (unit.order.type === "harvest") {
      this.handleHarvest(unit, unit.order.tile);
    }
  }

  private updateBuilding(building: BuildingRuntime) {
    if (building.type !== "factory") {
      return;
    }
    if (building.queue.length === 0) {
      building.productionTicks = 0;
      return;
    }
    if (!hasEnoughPower(this.players.get(building.ownerId)!)) {
      return;
    }
    building.productionTicks += 1;
    if (building.productionTicks < 20) {
      return;
    }
    const nextUnit = building.queue.shift();
    building.productionTicks = 0;
    if (nextUnit) {
      this.spawnUnit(building.ownerId, nextUnit, {
        x: building.position.x + 1,
        y: building.position.y + 1,
      });
    }
  }

  private handleHarvest(unit: UnitRuntime, tile: Vector2) {
    const tileIndex = toIndex(this.width, tile);
    const tileState = this.map[tileIndex];
    if (!tileState || tileState.type !== "spice") {
      unit.order = { type: "idle" };
      return;
    }
    if (distance(unit.position, tile) > 1) {
      this.moveUnitTowards(unit, tile);
      return;
    }
    if (this.tick - unit.lastHarvesterTick < 5) {
      return;
    }
    unit.lastHarvesterTick = this.tick;
    if (unit.cargo < unit.cargoCapacity && tileState.spice > 0) {
      const gathered = Math.min(12, unit.cargoCapacity - unit.cargo, tileState.spice);
      unit.cargo += gathered;
      tileState.spice -= gathered;
    }
    if (unit.cargo >= unit.cargoCapacity || tileState.spice <= 0) {
      const refinery = this.findNearestBuilding(unit.ownerId, "refinery", unit.position);
      if (!refinery) {
        return;
      }
      if (distance(unit.position, refinery.position) > 1.4) {
        this.moveUnitTowards(unit, refinery.position);
        return;
      }
      const player = this.players.get(unit.ownerId);
      if (player) {
        player.credits += unit.cargo;
      }
      unit.cargo = 0;
      unit.order = { type: "idle" };
    }
  }

  private moveUnitTowards(unit: UnitRuntime, destination: Vector2) {
    const direction = {
      x: destination.x - unit.position.x,
      y: destination.y - unit.position.y,
    };
    const distanceToTarget = Math.hypot(direction.x, direction.y);
    if (distanceToTarget < 0.1) {
      unit.position = destination;
      unit.order = { type: "idle" };
      return;
    }
    const step = unit.speed / 10;
    const nextPosition = {
      x: unit.position.x + (direction.x / distanceToTarget) * step,
      y: unit.position.y + (direction.y / distanceToTarget) * step,
    };
    unit.position = {
      x: clamp(nextPosition.x, 0, this.width - 1),
      y: clamp(nextPosition.y, 0, this.height - 1),
    };
  }

  private refreshPower() {
    for (const player of this.players.values()) {
      player.power = 0;
      player.powerUsed = 0;
    }
    for (const entity of this.entities.values()) {
      if (!entity.isAlive || entity.kind !== "building") {
        continue;
      }
      const player = this.players.get(entity.ownerId);
      if (!player) {
        continue;
      }
      player.power += POWER_OUTPUT[entity.type];
      player.powerUsed += POWER_USAGE[entity.type];
    }
  }

  private handleSandwormThreat() {
    for (const entity of this.entities.values()) {
      if (!entity.isAlive || entity.kind !== "unit" || entity.type !== "harvester") {
        continue;
      }
      const tileIndex = toIndex(this.width, entity.position);
      const tile = this.map[tileIndex];
      if (!tile || tile.type !== "spice" || tile.spice <= 0) {
        continue;
      }
      const chance = SANDWORM_BASE_CHANCE + tile.spice / 3000;
      if (Math.random() < chance) {
        entity.isAlive = false;
        this.events.push("Sandworm strikes: harvester lost!");
      }
    }
  }

  private cleanupDeadEntities() {
    for (const [id, entity] of this.entities) {
      if (!entity.isAlive) {
        this.entities.delete(id);
      }
    }
  }

  private checkWinCondition() {
    if (this.winnerId) {
      return;
    }
    const hqByPlayer = new Map<string, number>();
    for (const entity of this.entities.values()) {
      if (entity.kind === "building" && entity.type === "hq") {
        hqByPlayer.set(entity.ownerId, (hqByPlayer.get(entity.ownerId) ?? 0) + 1);
      }
    }
    const livingPlayers = Array.from(this.players.keys()).filter(
      (playerId) => (hqByPlayer.get(playerId) ?? 0) > 0,
    );
    if (livingPlayers.length === 1 && this.players.size > 1) {
      this.winnerId = livingPlayers[0];
    }
  }

  private findEntityAtTile(tile: Vector2) {
    for (const entity of this.entities.values()) {
      if (
        Math.floor(entity.position.x) === Math.floor(tile.x) &&
        Math.floor(entity.position.y) === Math.floor(tile.y)
      ) {
        return entity;
      }
    }
    return undefined;
  }

  private findNearestBuilding(
    playerId: string,
    type: BuildingType,
    position: Vector2,
  ) {
    let best: BuildingRuntime | undefined;
    let bestDistance = Number.POSITIVE_INFINITY;
    for (const entity of this.entities.values()) {
      if (
        entity.kind === "building" &&
        entity.ownerId === playerId &&
        entity.type === type
      ) {
        const entityDistance = distance(position, entity.position);
        if (entityDistance < bestDistance) {
          best = entity;
          bestDistance = entityDistance;
        }
      }
    }
    return best;
  }

  private buildVisibility(playerId: string) {
    const data = Array(this.width * this.height).fill(0);
    for (const entity of this.entities.values()) {
      if (!entity.isAlive || entity.ownerId !== playerId) {
        continue;
      }
      const radius = VISIBILITY[entity.type];
      const startX = clamp(Math.floor(entity.position.x - radius), 0, this.width - 1);
      const endX = clamp(Math.floor(entity.position.x + radius), 0, this.width - 1);
      const startY = clamp(Math.floor(entity.position.y - radius), 0, this.height - 1);
      const endY = clamp(Math.floor(entity.position.y + radius), 0, this.height - 1);
      for (let y = startY; y <= endY; y += 1) {
        for (let x = startX; x <= endX; x += 1) {
          if (distance(entity.position, { x, y }) <= radius) {
            data[y * this.width + x] = 1;
          }
        }
      }
    }
    return {
      width: this.width,
      height: this.height,
      data,
    };
  }

  private isTargetVisible(playerId: string, position: Vector2, data?: number[]) {
    const visibilityData = data ?? this.buildVisibility(playerId).data;
    const index = toIndex(this.width, position);
    return visibilityData[index] === 1;
  }
}

const createMap = (width: number, height: number): MapTileState[] => {
  const tiles: MapTileState[] = [];
  for (let y = 0; y < height; y += 1) {
    for (let x = 0; x < width; x += 1) {
      let type: TileType = "sand";
      if (
        (x > 8 && x < 20 && y > 8 && y < 20) ||
        (x > width - 22 && x < width - 10 && y > height - 22 && y < height - 10)
      ) {
        type = "buildable";
      } else if (Math.random() > 0.82) {
        type = "rock";
      }
      tiles.push({ type, spice: 0 });
    }
  }
  const spiceCenter = { x: Math.floor(width / 2), y: Math.floor(height / 2) };
  for (let y = spiceCenter.y - 6; y <= spiceCenter.y + 6; y += 1) {
    for (let x = spiceCenter.x - 6; x <= spiceCenter.x + 6; x += 1) {
      const index = y * width + x;
      if (tiles[index]) {
        tiles[index] = { type: "spice", spice: 1800 };
      }
    }
  }
  return tiles;
};
