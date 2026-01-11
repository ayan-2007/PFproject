# Tumble-POP Game

## About
A 2D platformer where you suck up enemies with a vacuum gun. Move through levels, avoid enemies, and capture them all to win.

## How to Compile
```bash
g++ tumblepop.cpp -o tumblepop -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

## Controls
- **A/←** - Move left
- **D/→** - Move right
- **W/↑** - Jump
- **Space** - Use vacuum (hold)
- **K** - Shoot captured enemy
- **Escape** - Quit game

## How to Play
1. Choose your character at the start
2. Move through the level using the controls
3. Suck up enemies with Space (must be close)
4. Avoid touching enemies - you lose 1 life
5. Collect power-ups that appear when enemies are captured
6. Complete Level 1 to unlock Level 2
7. Try to finish quickly for bonus points

## Game Features
- Two playable characters (Green = faster, Yellow = longer range)
- Two levels with different layouts
- Four enemy types (Ghost, Skeleton, Chelnov, Invisible)
- Power-ups: Speed boost, Extra life, Better vacuum
- Shooting captured enemies at other enemies
- Lives system - game over at 0 lives

## Tips
- Jump on platforms to reach enemies
- Shoot captured enemies to hit others from a distance
- Drop through platforms with S key
- Complete levels fast for bonus points

Enjoy the game!
