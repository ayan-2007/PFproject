<p><img src=".github/banner.svg" width="100%" alt="Tumble Pop: vacuum up ghosts, then fire them at their friends"></p>

A remake of the arcade platformer in C++ and SFML, and one of my first real games. Two heroes, two levels, four kinds of enemy.

| Key | Action |
|---|---|
| <kbd>A</kbd> <kbd>D</kbd> | move |
| <kbd>W</kbd> / <kbd>S</kbd> | jump / drop down |
| <kbd>Space</kbd> + direction | vacuum |
| <kbd>K</kbd> | fire what you caught |

**Green** runs faster. **Yellow** reaches further.

## Run it

The game loads its art from `Data/Assets/`, so copy it there first.

```bash
git clone https://github.com/ayan-2007/PFproject.git
cd PFproject
mkdir -p Data/Assets
cp *.png *.jpg *.ttf Data/Assets/
cp mus.ogg Data/Assets/bgmusic.ogg
g++ tumblepop.cpp -o tumblepop -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
./tumblepop
```

<sub>Made for learning. Tumble Pop belongs to Data East.</sub>
