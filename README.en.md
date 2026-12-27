# Scrubblins

**A toothbrushing timer for primary school children, playable in a GBA emulator.**

Mampf hunts for crumbs, the builder sets up barriers, and Rosa wiggles loose
teeth. Each sweep brightens the teeth and fades the Scrubblins. Finish a zone
to earn a star.

![Scrubblins running in mGBA, showing zone selection and the changing brush angle](docs/animations/scrubblins-en.gif)

[Deutsch](README.md) · [Graphics](assets/) · [Roadmap in German](ROADMAP.md)

## Play

Open **Scrubblins.gba** in [mGBA](https://mgba.io/) at **100% speed**.
Fast-forward speeds up the timer. **Press L or R on the title screen to switch to English.**

| Button | Action |
| --- | --- |
| **L** or **R** | Switch languages on the title screen or in settings |
| **SELECT** | Open settings, including the tooth map |
| **D-pad** | Choose time of day, sweets and brushing zone |
| **A** | Confirm a choice or skip the countdown |
| **START** | Start, pause or resume |
| **B** | Go back in settings or before brushing the first zone |

The brush makes twelve passes in each zone. On the sides it brushes chewing
surfaces first, then turns to clean the outer surfaces. It brushes only the
outer surfaces of the front teeth. It lifts over gaps and uses gentler strokes
on loose teeth.

In **Settings → Zones**, select **You choose**, **Left to right**, or **Random**.
Both automatic modes show the next zone for three seconds before starting.
With six zones, the default brushing times are 2:30, 2:42 and 3:00 minutes.
The time of day changes the background colors. Settings reset when the ROM restarts.

## Build and test

Run `make` with GNU Make, Python 3, Pillow and Zig 0.13.0 on your path.
Alternatively, run these commands from the project root in a Python environment.

```sh
python3 -m pip install ziglang==0.13.0 Pillow
make ZIG="python3 -m ziglang"
```

The ROM is written to `gba/Scrubblins.gba`. Edit the text in [localization](localization/)
and the artwork in [assets/art.py](assets/art.py). Run `make assets` to update the PNG
exports. Use `make check-motion` for logic tests. With libmgba development files
installed, `make check` tests the ROM and `make preview` records both languages.

Tags `v1` through `v11` are imports of the archived Zahnputzzeit source packages.
The first bilingual Scrubblins release is `v12`.

The game uses no camera and does not detect brushing. Extra time for sweets
is a game rule. Real cavities need dental care.
