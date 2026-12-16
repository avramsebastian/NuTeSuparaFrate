# Nu te supara, frate!

This is the documentation of the game logic of a C++ implementation of the board game "Nu te supara, frate!", for 2 to 4 players or one player against the computer.

## Projects

| Project | Type | Contents |
|---|---|---|
| `Nu-Te-Supara-Frate` | static library | the game logic: rules, turns, board, dice and computer players |
| `NuTeSuparaFrateUI` | Qt application | the menus, the board drawing and the game information |
| `Tests` | Google Test | unit tests for the game logic, with Google Mock |

The UI uses the game logic only through interfaces and enums: IGame, IGameListener, IPiece, EColor, EGameState, EMoveResult, EPieceState and EPlayerType.

## Game rules

- The players take turns in the order Red, Blue, Green, Yellow.
- A piece leaves its base only with a 6.
- Landing on an opponent's piece sends it back to its base.
- Two pieces of the same color cannot share a square.
- A 6 gives the same player an extra turn.
- The first player to bring all four pieces into their home column wins.

## Game modes

- **Player vs Player**: 2 to 4 human players.
- **Player vs AI**: Red is the human player and Blue is the computer, with an Easy or a Hard difficulty.

## Design patterns

- **Factory**: IGame::Produce creates a Game with a real Dice and Board; the caller sees only IGame.
- **Observer**: Game notifies every registered IGameListener about dice rolls, moves, captures, turn changes and the end of the game. The main window of the UI is a listener.
- **Strategy**: IMoveStrategy chooses the piece a computer player moves. RandomMoveStrategy is used for the easy level and AggressiveMoveStrategy for the hard level. Game is the context and creates the strategy from the EPlayerType given to IGame::SetPlayerType.
- **Dependency injection**: Game receives an IDice and an IBoard through its constructor, so tests can use mock objects.
