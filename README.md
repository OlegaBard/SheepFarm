# Spice Skirmish RTS (Browser MVP)

Онлайн-RTS 1v1 з повністю оригінальними ассетами та Genesis-натхненням у механіках.

## Запуск

### Server
```bash
cd server
npm install
npm run dev
```

### Client
```bash
cd client
npm install
npm run dev
```

Відкрийте `http://localhost:5173` у двох вкладках для 1v1.

## Основні механіки MVP
- Tile-map 128x128: sand/rock/spice/buildable.
- Базові будівлі: HQ, Power Plant, Refinery, Silo, Factory, Turret.
- Юніти: Builder, Harvester, Scout, Tank.
- Економіка: spice-видобуток, доставка в refinery, кредити.
- Fog of war: видимість на основі юнітів/будівель.
- Sandworm: випадковий ризик на spice-полі для харвестерів.
- Перемога: знищення HQ.

## Керування
- ЛКМ: вибір юнітів, drag-select для групи.
- ПКМ: контекстна команда (move/attack/harvest).
- Коліщатко: зум.
- WASD / середня кнопка: панорамування.

## Що далі
- Pathfinding A* + уникнення колізій.
- Баланс виробництва та DPS.
- 2v2 кімнати + spectator режим.
- Replay/запис матчів.
- Персистентність через Redis.
