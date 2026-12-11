# Bejeweled (Match-3) in C++ / SFML

A small Bejeweled-style match-3 game I made in my 3rd semester using C++ and SFML.
You get an 8x8 board of gems, click one gem and then a neighbouring one to swap them.
Three or more of the same gem in a row or column fade out, and the gems above fall down to fill the gap.

## What works
- 8x8 grid with 7 gem types, randomly filled at start
- Click-to-swap with an adjacent gem
- Horizontal and vertical match detection (3 or more)
- Fade-out animation and gems falling down, new gems dropping in from the top

## Changes I made
- **Score**: 10 points per gem cleared, shown in the window title. Matches that already exist when the board is created don't count.
- **Swap back**: if a swap doesn't make a match, the two gems swap back.
- **Sound**: short sounds for swapping, matching and a wrong move (`sounds/`).
  If the files are missing the game still runs, just silent.
  I made the sounds with `tools/make_sounds.py` (plain sine beeps).

## Still missing
- No game over / moves limit
- The score is only in the window title, not drawn in the game
- Code is all in one file

## Build
I used Dev-C++ with SFML 2.4.x (MinGW). You need to link:
`-lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system`

With g++ it looks something like:

```
g++ main.cpp -o Bejeweled -I<path-to-SFML>/include -L<path-to-SFML>/lib -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
```

Copy the SFML DLLs (and `openal32.dll`) next to the exe and run it from the project folder, because the
images and sounds are loaded with a relative path (`images/...`, `sounds/...`).

To recreate the sounds: `python tools/make_sounds.py`

## Files
- `main.cpp` - the whole game (`Piece` and `Game` classes)
- `images/` - background and gem sprite sheet
- `sounds/` - sound effects
- `tools/make_sounds.py` - script that generates the sounds

## Credits
This is based on an open-source SFML match-3 project I found on GitHub and then modified.
I no longer have the link to the original, so I can't name the author here. If you recognise it, please open an issue and I'll add the proper credit.
The score, swap-back and sound effects listed above are my additions.
