# Packman Doodle

A small terminal Packman-style game written in C.

This is not meant to be a full Pac-Man clone. It is just a simple colored console game where you move around, collect dots, avoid the ghost, and try to clear the board.

## Files

- `src/packman.c` - the game source code
- `packman.exe` - the compiled game, created after building

## Requirements

You need a C compiler. On Windows, `gcc` from MinGW or WinLibs works fine.

Check if `gcc` is installed:

```powershell
gcc --version
```

## Build

From the project folder:

```powershell
cd Z:\Packman
gcc -std=c99 -O2 src\packman.c -o packman.exe
```

## Run

After building:

```powershell
.\packman.exe
```

## Controls

- `W` + Enter - move up
- `A` + Enter - move left
- `S` + Enter - move down
- `D` + Enter - move right
- `Q` + Enter - quit

## Notes

The game uses ANSI colors in the terminal. On newer Windows terminals and PowerShell, this should work normally.

If Windows shows this message:

```text
Application Control policy has blocked this file
```

then the code compiled correctly, but Windows security is blocking the `.exe` from running. Try building and running it from a normal local folder like:

```powershell
C:\Users\ASUS\PackmanRun
```

If it still gets blocked, the computer may have a security policy that blocks unsigned programs. In that case, you will need to allow it in Windows Security or ask the admin of the computer.
