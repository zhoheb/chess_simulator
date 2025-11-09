# Command Line Chess

A command-line chess game implemented in C++. The game features:

- Complete chess rules implementation
- Two-player gameplay
- Move validation
- Check and checkmate detection
- Stalemate detection
- Command-line interface

## Building the Game

To build the game, use:

```bash
g++ -std=c++11 play.cpp -o chess
```

## Playing the Game

Run the compiled executable:

```bash
./chess
```

Enter moves in algebraic notation (e.g., 'e2 e4' to move from e2 to e4). Type 'quit' to exit the game.

## Features

- Full implementation of chess piece movements
- Smart pointer-based memory management
- Input validation and error handling
- Game state tracking (check, checkmate, stalemate)
- Turn-based gameplay

## License

This project is open source and available under the MIT License.