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
