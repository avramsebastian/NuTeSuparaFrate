# NuTeSuparaFrate

## Refactor

### Backend (game logic)

- **Removed the "last captured piece" state from `Board`**: `IBoard::MovePiece` now returns the captured piece through an output parameter, so `GetLastCapturedPiece()` and `m_lastCapturedPiece` were removed.
- **`Game` depends on the `IBoard` interface**: the board is injected through the constructor (`Game(dice, board)`), the same way as the dice; `IGame::Produce()` creates both.
- **Game rules separated from notifications**: `RollDice` and `MovePiece` only apply the rules, while `NotifyDiceRolled` and `NotifyPieceMoved` send the listener notifications.
- Renamed `BoardConstants::kPlayerCount` to `kColorCount`, since it is the number of colors on the board, not the number of players in a game.
- Removed the `const_cast` from `Board::GetPieceRef`; piece id validation now happens in one place (`ToStorageIndex`).
- Removed an unused include from `IDice.h`.
- All exception messages translated to English.

### UI

- Split the long `startGame()` method into `createGamePage`, `createInfoPanel`, `startGame`, `rollDice`, `showPlayers` and `updateRollDiceButton`.
- Player labels are kept as members instead of being looked up by their position in the layout.
- The game page is built once, instead of adding a new page every time a game starts.
- The "Roll the dice" button is enabled only when the game is waiting for a roll, so the UI no longer relies on exceptions for the normal flow.
- Repeated style sheets moved into helper functions (`textStyle`, `actionButtonStyle`).
- `BoardWidget`:
  - board geometry computed in one place (`boardSide`, `boardOrigin`, `cellSize`, `pieceRadius`);
  - piece colors defined once; the center triangles are drawn in a loop;
  - uses the game constants (`kTrackLength`, `kPiecesPerPlayer`, `kHomeLength`, `IsValidDiceValue`) instead of hard-coded numbers;
  - `piecePosition` takes only the piece, since the piece already knows its color and index;
  - removed an unused method declaration (`drawTrack`).
- Clearer names: `Pawn` renamed to `Piece` in the UI to match the game logic, `BOARD_SIZE` to `kGridCellCount`, `m_gameInfoLabel` to `m_currentPlayerLabel`.
- All UI messages translated to English (the game title stays "Nu te supara, frate!").

### Tests

- Adapted to the new `IBoard::MovePiece` signature and the new `Game` constructor.
- Added `CreatingGameWithoutBoardThrows`.

## Design Pattern: Strategy

The computer opponent uses the **Strategy** pattern: the algorithm that chooses which piece to move is encapsulated in separate classes that are interchangeable at runtime.

- **Strategy interface**: `IMoveStrategy::ChoosePiece(board, player, diceValue, movablePieces)` returns the index of the piece to move.
- **Concrete strategies**:
  - `RandomMoveStrategy` (Easy): picks a random movable piece.
  - `AggressiveMoveStrategy` (Hard): prefers a move that captures an opponent; otherwise it brings a piece out of the base; otherwise it moves the first movable piece.
- **Context**: `Game` keeps one strategy per computer player and uses it only through `IMoveStrategy`. `PlayComputerTurn()` rolls the dice and moves the piece chosen by the strategy; the usual listener notifications are sent, so the UI updates the same way as for a human move.
- **Choosing the strategy**: the public API exposes only the `EPlayerType` enum (`Human`, `EasyAI`, `HardAI`). `IGame::SetPlayerType` creates the matching strategy inside the game logic, so the UI never sees the strategy classes. The strategy of a player can be changed at any time.
- **Open-Closed principle**: a new difficulty level only needs a new class that implements `IMoveStrategy` and a new `EPlayerType` value; `Game` does not change.

New API members in `IGame`: `SetPlayerType`, `GetPlayerType`, `IsComputerTurn` and `PlayComputerTurn`.

### Game modes

- **Player vs Player**: 2 to 4 human players, as before.
- **Player vs AI**: Red is the human player and Blue is the computer, with an Easy or Hard difficulty. The UI plays the computer turn after a short delay, and the "Roll the dice" button and the board are disabled while the computer plays.

### Tests

- `RandomMoveStrategy` and `AggressiveMoveStrategy` are tested on prepared boards (capture first, then leaving the base, then the first movable piece).
- `Game` is tested with a GMock `IMoveStrategy`, injected through `Game::SetPlayerStrategy`, to check that the computer player asks its strategy and moves the chosen piece.

## Documentation

The code is documented with [Doxygen](https://www.doxygen.nl) comments in the header files of the game logic (the `Nu-Te-Supara-Frate` project). The configuration is in `Doxyfile` and the main page of the documentation is `docs/mainpage.md`.

To generate the documentation:

1. Install Doxygen (for example with `winget install DimitriVanHeesch.Doxygen`). Graphviz is not needed, since the documentation has no diagrams.
2. Open PowerShell in the root folder of the repository and run:

   ```powershell
   & "C:\Program Files\doxygen\bin\doxygen.exe" Doxyfile
   ```

   If Doxygen is in `PATH`, `doxygen Doxyfile` is enough.
3. Open `docs/html/index.html` in a browser:

   ```powershell
   start docs\html\index.html
   ```
