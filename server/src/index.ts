import { randomUUID } from "node:crypto";
import { WebSocketServer, WebSocket } from "ws";
import { ClientCommand, ServerMessage } from "./protocol.js";
import { Room } from "./game.js";

type ClientConnection = {
  id: string;
  name: string;
  roomId: string;
  socket: WebSocket;
};

const PORT = 8080;
const TICK_RATE = 10;
const ROOM_CAPACITY = 2;
const ROOM_WIDTH = 128;
const ROOM_HEIGHT = 128;

const rooms = new Map<string, Room>();
const clients = new Map<string, ClientConnection>();
const roomAssignments = new Map<string, Set<string>>();
const playerColors = ["#d27a2e", "#3aa4d8"];

const wss = new WebSocketServer({ port: PORT });

const getOrCreateRoom = () => {
  for (const [roomId, players] of roomAssignments) {
    if (players.size < ROOM_CAPACITY) {
      return roomId;
    }
  }
  const roomId = randomUUID();
  rooms.set(roomId, new Room(roomId, { width: ROOM_WIDTH, height: ROOM_HEIGHT }));
  roomAssignments.set(roomId, new Set());
  return roomId;
};

const broadcastSnapshot = () => {
  for (const room of rooms.values()) {
    room.update();
    const players = roomAssignments.get(room.id);
    if (!players) {
      continue;
    }
    for (const playerId of players) {
      const connection = clients.get(playerId);
      if (!connection) {
        continue;
      }
      const snapshot = room.buildSnapshot(playerId);
      const message: ServerMessage = snapshot;
      connection.socket.send(JSON.stringify(message));
    }
  }
};

wss.on("connection", (socket) => {
  const playerId = randomUUID();
  const roomId = getOrCreateRoom();
  const players = roomAssignments.get(roomId)!;
  players.add(playerId);

  let joined = false;

  socket.on("message", (data) => {
    try {
      const command = JSON.parse(data.toString()) as ClientCommand;
      if (!joined) {
        if (command.type !== "join") {
          return;
        }
        const room = rooms.get(roomId);
        if (!room) {
          return;
        }
        const color = playerColors[players.size - 1] ?? "#cccccc";
        const name = command.name || "Commander";
        room.addPlayer(playerId, name, color);
        clients.set(playerId, {
          id: playerId,
          name,
          roomId,
          socket,
        });
        socket.send(
          JSON.stringify({
            type: "welcome",
            playerId,
            roomId,
          } satisfies ServerMessage),
        );
        joined = true;
        return;
      }
      const room = rooms.get(roomId);
      if (room) {
        room.handleCommand(playerId, command);
      }
    } catch (error) {
      socket.send(
        JSON.stringify({
          type: "error",
          message: "Invalid message format.",
        } satisfies ServerMessage),
      );
    }
  });

  socket.on("close", () => {
    const room = rooms.get(roomId);
    room?.removePlayer(playerId);
    clients.delete(playerId);
    const assignment = roomAssignments.get(roomId);
    assignment?.delete(playerId);
  });
});

setInterval(broadcastSnapshot, 1000 / TICK_RATE);

console.log(`RTS server running on ws://localhost:${PORT}`);
