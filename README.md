# 🃏 Bluff Card Game (C)

A fully playable multiplayer Bluff card game for 2–5 players, implemented in C using low-level systems programming with complete game logic and challenge resolution.

---

## 📌 Overview

This project implements the classic Bluff card game entirely in C. It supports 2 to 5 players with a standard 52-card deck, handling all core game mechanics: deck shuffling, card distribution, turn-based play, bluffing, challenge resolution, and win detection — built without the abstractions of high-level languages.

---

## 👥 Team

| Name | Role |
|------|------|
| Areeba Arif | Team Lead |
| Wishmah Akhtar | Contributor |

---

## 🛠️ Tech Stack

| Tool | Purpose |
|------|---------|
| C | Core language |
| Windows OS | Target platform |

---

## 🎮 How to Play

- A standard 52-card deck is shuffled and distributed equally among 2–5 players
- A lead player is nominated and announces the rank for the round
- Players place cards **face-down**, declaring they match the announced rank (they may bluff)
- On each turn, a player may:
  - **Play** — Place 1 or more cards face-down matching the declared rank
  - **Pass** — Skip their turn (cannot play again that round, but can still challenge)
- Any player can challenge at any time by calling **"Bluff!"**
  - Cards revealed **don't match** → bluffing player picks up the center pile
  - Cards revealed **do match** → challenger picks up the center pile
- If all players pass, the center pile is discarded, and the last player to add becomes the new lead
- **First player to empty their hand wins**

---

## ✨ Features

- ✅ Supports 2–5 players
- ✅ Deck shuffling and equal card distribution
- ✅ Turn-based circular player ordering
- ✅ Pass / Play / Challenge mechanics
- ✅ Bluff challenge detection and pile redistribution
- ✅ Round management with dynamic lead assignment
- ✅ Win condition detection (first to empty hand)
- ✅ Multi-winner placement tracking (1st, 2nd, 3rd...)

---

## 🚀 Getting Started

### Prerequisites

- C compiler (gcc recommended)

### Compile & Run

```bash
gcc -o bluff main.c
./bluff
```

---

## 🧠 Game Logic Structure

```
Initialize deck (52 cards)
      │
Shuffle deck
      │
Distribute cards equally to players
      │
Assign lead player
      │
┌─────▼──────────────────────────┐
│          Round Loop             │
│  Lead announces rank            │
│  Players: Play / Pass / Bluff   │
│  Challenge? → Resolve pile      │
│  All pass? → Discard pile       │
│  New lead assigned              │
└────────────────────────────────┘
      │
Check win condition → Player out of cards wins
```

---

## 📚 Concepts Covered

- Low-level systems programming in C
- Array-based deck, hand, and pile management
- Circular turn-based game loop logic
- Conditional game state branching
- Dynamic player count handling
- Modular function design in C
