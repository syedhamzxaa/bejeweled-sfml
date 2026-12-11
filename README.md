# Bejeweled (Match-3) in C++ / SFML

A small Bejeweled-style match-3 game I made in my 3rd semester using C++ and SFML.
You get an 8x8 board of gems, click one gem and then a neighbouring one to swap them.
Three or more of the same gem in a row or column fade out, and the gems above fall down to fill the gap.

## What works
- 8x8 grid with 7 gem types, randomly filled at start
- Click-to-swap with an adjacent gem
- Horizontal and vertical match detection (3 or more)
- Fade-out animation and gems falling down, new gems dropping in from the top

## What's missing
- No score counter
- No sound (the audio library is linked but not used)
- Swaps that don't make a match are not swapped back
- Code is all in one file

## Build
I used Dev-C++ with SFML 2.4.x (MinGW). You need to link:
`-lsfml-graphics -lsfml-window -lsfml-system`

With g++ it looks something like:

```
g++ main.cpp -o Bejeweled -I<path-to-SFML>/include -L<path-to-SFML>/lib -lsfml-graphics -lsfml-window -lsfml-system
```

Copy the SFML DLLs next to the exe and run it from the project folder, because the
images are loaded with a relative path (`images/background.png`, `images/gems.png`).

## Files
- `main.cpp` - the whole game (`Piece` and `Game` classes)
- `images/` - background and gem sprite sheet

## Credits
TODO: add where the base structure/images came from (tutorial or course material).
