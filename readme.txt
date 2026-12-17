# Battle Quest ⚔️

A text-based RPG battle game written in C++. Pick a hero, fight enemies that get tougher the longer you survive, level up, and save your progress to a file.

The project was built to demonstrate the core ideas of Object-Oriented Programming: **inheritance, polymorphism, composition, exception handling and file handling**.

---

## Features

- **Three hero classes**: Warrior, Mage and Archer, each with its own attack and special move
- **Turn-based combat**: attack, use a special move, or drink a potion
- **Energy system**: normal attacks build energy, special attacks spend it
- **Levelling**: gain a level every 2 victories (more HP, more damage, a full heal and a free potion)
- **Scaling enemies**: Goblins, Orcs and a Dragon that grow stronger with every full cycle
- **Save and load**: progress is saved automatically after every victory
- **Input validation**: wrong input, empty potion bag, low energy and damaged save files are all handled without crashing

---

## Getting Started

### Requirements
- A C++ compiler that supports C++11 or newer (g++, clang, or Visual Studio)

### Build and Run
- Made on visual studio code using C++ 17 or higher.

---

## How to Play

1. Enter your hero's name and choose a class.
2. From the main menu, choose **Fight next enemy**.
3. On your turn choose one of:
   - **Attack**: deals damage and gives you +10 energy
   - **Special**: a powerful move that costs 30 energy
   - **Potion**: heals 40 HP
4. The enemy strikes back. The battle ends when one side reaches 0 HP.
5. Win to level up. Lose and the game ends, but your progress up to the last victory is saved.

### Hero classes

| Class | HP | Weapon | Attack | Special (30 energy) |
|---|---|---|---|---|
| Warrior | 120 | Iron Sword (+3) | Slash | **Power Strike**: double damage |
| Mage | 80 | Oak Staff (+2) | Magic bolt | **Fireball**: one huge hit |
| Archer | 100 | Short Bow (+2) | Arrow | **Double Shot**: two arrows |

### Game rules

- **Damage** = base damage + (level × 2) + weapon bonus
- **Energy** starts at 50, goes up to 100, and attacks give +10
- **Potions** heal 40 HP. You start with 2 and can carry up to 10
- **After each victory** you recover 15 HP. Every 2nd victory you level up (+15 max HP, full heal, +1 potion)
- **Enemies** follow a repeating cycle: Goblin, Goblin, Orc, Orc, Dragon. After each cycle of 5 they become stronger

| Enemy | Base HP | Base damage | Added per cycle |
|---|---|---|---|
| Goblin | 40 | 6 | +25 HP, +3 damage |
| Orc | 70 | 10 | +35 HP, +4 damage |
| Dragon | 110 | 14 | +45 HP, +6 damage |

### Example session

```
==============================
        BATTLE QUEST
==============================

Name your hero: Mutahar
1. Warrior (120 HP)
2. Mage (80 HP)
3. Archer (100 HP)
Choose your class: 2
Welcome, Mutahar the Mage!

1. Fight next enemy
2. Show hero
3. Save and quit
Choose: 1

*** Enemy ahead: Goblin! ***

Mutahar HP: 80/80 | Energy: 50 | Potions: 2
Goblin HP: 40/40

1. Attack (+10 energy)  2. Special (30 energy)  3. Potion
Your move: 2
  Mutahar casts FIREBALL!
  Goblin takes 34 damage.
  The Goblin stabs with a rusty dagger!
  Mutahar takes 6 damage.
```

---

## OOP Concepts Demonstrated

| Concept | Where it is used |
|---|---|
| **Inheritance** | `Fighter` → `Character` → `Warrior` / `Mage` / `Archer`, and `Fighter` → `Enemy` → `Goblin` / `Orc` / `Dragon` |
| **Polymorphism** | `attack()`, `specialAttack()` and `getClassName()` are virtual. `strike(Fighter&, Fighter&)` works for any hero or enemy, and the correct `attack()` runs at runtime |
| **Abstraction** | `Fighter`, `Character` and `Enemy` are abstract classes that cannot be instantiated |
| **Composition** | A `Character` has a `Weapon` and an `Inventory`; the `Inventory` holds `Potion` objects; the `Game` has a `SaveManager` |
| **Encapsulation** | Data such as the potion count is private and can only be changed through methods that enforce the rules |
| **Exception handling** | `throw` / `try` / `catch` for invalid input, no potions left, not enough energy, and missing or damaged save files |
| **File handling** | `SaveManager` writes and reads the save file with `ofstream` and `ifstream` |

### Class hierarchy

```
Fighter (abstract)
├── Character (abstract)  ── has a Weapon, has an Inventory (of Potions)
│   ├── Warrior
│   ├── Mage
│   └── Archer
└── Enemy (abstract)
    ├── Goblin
    ├── Orc
    └── Dragon

Game  ── has a SaveManager, owns the current hero
```

---

## Save File

Progress is stored in `battlequest_save.txt`, created automatically in the folder where you run the game. It is a plain text file with five lines:

```
BATTLEQUEST     <- header used to check the file is valid
Mutahar             <- hero name
Mage            <- hero class
3               <- victories (the level is worked out from this)
2               <- potions
```

When you start the game and a save exists, you are asked whether to continue. A damaged or invalid file is detected and the game starts a new game instead of crashing.

---

## Possible Improvements

- Throw standard exceptions (`std::runtime_error`) instead of string literals
- Use smart pointers (`std::unique_ptr`) instead of `new` / `delete`
- Save the hero's current health and energy
- Add more hero classes and enemies
- Add a shop where potions can be bought with gold

---

## Author

Made by **Mutahar** as an Object-Oriented Programming course project.