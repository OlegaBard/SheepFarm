export type Vector2 = { x: number; y: number };

export type TileType = "sand" | "rock" | "spice" | "buildable";

export type UnitType = "builder" | "harvester" | "scout" | "tank";
export type BuildingType =
  | "hq"
  | "powerPlant"
  | "refinery"
  | "silo"
  | "factory"
  | "turret";

export type ClientCommand =
  | {
      type: "join";
      name: string;
    }
  | {
      type: "move";
      entityId: string;
      destination: Vector2;
    }
  | {
      type: "attack";
      entityId: string;
      targetId: string;
    }
  | {
      type: "build";
      entityId: string;
      building: BuildingType;
      tile: Vector2;
    }
  | {
      type: "produce";
      buildingId: string;
      unit: UnitType;
    }
  | {
      type: "harvest";
      entityId: string;
      tile: Vector2;
    }
  | {
      type: "stop";
      entityId: string;
    };

export type EntityState = {
  id: string;
  ownerId: string;
  kind: "unit" | "building";
  type: UnitType | BuildingType;
  position: Vector2;
  hp: number;
  maxHp: number;
  isAlive: boolean;
};

export type MapTileState = {
  type: TileType;
  spice: number;
};

export type PlayerState = {
  id: string;
  name: string;
  credits: number;
  power: number;
  powerUsed: number;
  color: string;
};

export type ServerSnapshot = {
  type: "snapshot";
  tick: number;
  map: {
    width: number;
    height: number;
    tiles: MapTileState[];
  };
  players: PlayerState[];
  entities: EntityState[];
  visibility: {
    width: number;
    height: number;
    data: number[];
  };
  events: string[];
  winnerId?: string;
};

export type ServerMessage =
  | ServerSnapshot
  | { type: "welcome"; playerId: string; roomId: string }
  | { type: "error"; message: string };
