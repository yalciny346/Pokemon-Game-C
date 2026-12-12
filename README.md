# Pokemon Battle Game

A two-player, turn-based Pokemon battle game written in C. Players can attack, switch Pokemon, or move on a 10 × 10 board.

## Build and Run

Requires GCC. Keep `types.txt`, `moves.txt`, and `pokemon.txt` in the project folder, then run these commands there:

```bash
gcc -Wall -Werror -Wextra *.c -o project
./project
```

On Windows PowerShell, use `.\project.exe` to run the game.