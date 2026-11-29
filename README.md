# The Locker Heist

**CL1004 - Object Oriented Programming | BCS 3-A | Fall 2026 | FAST NUCES Faisalabad-Chiniot Campus**

The Locker Heist is a single-player, menu-driven detective game written in C++. A wealthy business owner's locker was robbed during a party at his cottage. The player is a private detective who visits 7 locations and interviews 8 people. Each one gives a letter tile and its board position. The letters are placed on a virtual Scrabble board to reveal two words. Together, the two words point to the culprit's role, and the detective must accuse that suspect before credibility or turns run out.

## Team

| Name | Roll Number | Modules |
|---|---|---|
| Wajeeha Imran | 25F-0587 | 1, 2, 3, 6, 7, 9, 12 |
| Sana Irfan | 25F-0594 | 4, 5, 8, 10, 11, 13, 14 |

Section: CS 3-A | Lab Instructor: *(add instructor name)*

## Project structure

| File / Folder | Purpose |
|---|---|
| `heist.h` | All classes, structs, enums, the `DynamicArray<T>` template and exceptions |
| `heist.cpp` | Implementation of everything declared in `heist.h` |
| `main.cpp` | Driver file: gets the `GameEngine` singleton and catches `GameException` |
| `clue.txt` | Culprit role with its Word 1 and Word 2 |
| `locations.txt` | 7 locations with Word 1 letter assignments |
| `characters.txt` | Victim and suspects with Word 2 letter assignments |
| `rules.txt` | Max turns, starting credibility, penalties, win/lose conditions |
| `about.txt` | Game and team details shown from the main menu |
| `leader/scoreBoard.txt` | Persistent score board, one line appended per finished game |
| `docs/` | Class diagrams (`.png` and Mermaid `.mmd` source) |

## Module division

| Module | Topic | Member |
|---|---|---|
| 1 | 3-file setup, structs and enums | Wajeeha |
| 2 | Game initialization | Wajeeha |
| 3 | Character hierarchy (virtual / diamond inheritance for PA) | Wajeeha |
| 4 | Game boards: `Cottage` and `Scrabble` (DMA) | Sana |
| 5 | Clue system: `TileRack` and `Clue` | Sana |
| 6 | File I/O and leader/score board | Wajeeha |
| 7 | Exception handling (`GameException` and derived classes) | Wajeeha |
| 8 | Templates: `DynamicArray<T>` | Sana |
| 9 | Abstract `Character` and polymorphism | Wajeeha |
| 10 | Class relationships and class diagram | Sana |
| 11 | Operator overloading and friend | Sana |
| 12 | Singleton `GameEngine` | Wajeeha |
| 13 | User interface and menus | Sana |
| 14 | Completion conditions (word formation, win/lose) | Sana |

## OOP concepts used

- **Inheritance:** single, multi-level, multiple and virtual (diamond problem solved for `PA`)
- **Polymorphism:** pure virtual `Character::display()` overridden by every derived class
- **Memory management:** dynamic arrays, deep copy constructors, assignment operators, virtual destructors
- **Templates:** generic `DynamicArray<T>` used by `Cottage`, `Scrabble` and `TileRack`
- **Operator overloading and friend:** `==`, `TileRack + TileRack`, `<<` / `>>`, `GameEngine` as friend class of `Character`
- **Class relationships:** composition, aggregation and association (see `docs/class_diagram.png`)
- **Singleton:** `GameEngine::getInstance()`
- **File handling and exceptions:** all data loaded from `.txt` files, custom exceptions caught in `main()`
- No STL containers are used.

## Build and run

**Visual Studio:** open `OOP Project.sln`, then build and run. The working directory must be the project folder that contains the `.txt` files.

**g++:**
```bash
g++ -std=c++17 heist.cpp main.cpp -o heist
./heist
```
Run it from inside the project folder, otherwise the data files will not be found.

## How to play

1. Choose **New Game** and enter a detective name (use `_` or `.` instead of spaces).
2. **Visit a Location** gives a letter of Word 1; **Interview a Person** gives a letter of Word 2.
3. Letters are placed automatically on the Scrabble board.
4. **View Scrabble Board** is free and does not use a turn.
5. When a row is complete, choose **Form a Word** and type the word.
6. The two words reveal the culprit's role. Choose **Accuse a Suspect** to finish the game.

Rules: maximum 25 turns, starting credibility 100, -5 for each wrong step, -10 for each wrong word.

Interview limits: Victim needs credibility 80 or more, Child 75, Partners 50, PA 35. House help (Cook, Guard, Servant) can be interviewed at any time.

## Deviations from the manual

- `characters.txt` has 8 lines (victim plus 7 suspects), as in the given sample file. The culprit is chosen from the 7 profiles in `clue.txt`.
- Wrong steps (invalid input, early accusation, denied interview) cost -5 credibility, and a wrong word costs -10.
- A new game starts only if all data files load. Otherwise a `HEIST ERROR` is shown and the main menu returns.

## Known limitations

1. **Fixed world:** the game has one set of 7 locations and 8 people.
2. **Random story:** the culprit is random each game, so there is no custom story per game.
3. **Console only:** there are no graphics, and screen clearing uses `cls` / `clear`.
4. **Plain score board:** the score board is a text file and is not sorted or size limited.
5. **Strict file format:** data files must keep the given column format.
