# lowband

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. The deck is measured rather than
> asserted: an offline harness drives the real plugin class and the engine it runs headlessly
> on a synthetic clock, and reads every property back out. The recorded carriers are counted
> crossing by crossing; Hi8 on a Video8 deck has a gain of 1.66675 against 2.0 / 1.2 =
> 1.66667; the mismatched emphasis leaves a tail of 1.316 µs against Video8's 1.30; and the
> noise at white over the noise at black is 2.6, where the deck band's |H| predicts 2.2.
> Thirteen negative controls prove each check can fail, and the rest of the numbers are under
> [Status](#status). In Resolume on macOS it's only been driven through Arena's REST API:
> v0.1.1 loads in Arena 7.29, and its six presets are listed, recalled exactly and drawn there
> as stills on a test picture, never watched moving. Otherwise the one host it's run in on
> macOS is [oxbow](https://github.com/stoatworks-labs/oxbow), a real FFGL host that isn't
> Resolume. On Windows a CI build of v0.1.0 loads, registers and renders in Resolume Arena
> 7.27.1 on software rendering; v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded it with every control as declared and listed and recalled all 6 presets exactly; the gate passed 9 checks and failed none.

A Hi8 tape played back on a Video8 deck, as an FFGL effect for
[Resolume](https://resolume.com) Arena and Avenue. It's the wrong tape in the wrong deck,
worked out from the physics, since I couldn't find a capture of the real thing to copy.

![Resolume's demo clip Metalive through a Video8 deck playing a Hi8 tape: a gold head of panels, its lit side blown to white and breaking into black sparkle, a glow trailing to the right of every bright edge, a few black streaks, and grey grain where the black should be](docs/hero.jpg)

<sub>One frame, rendered by `lbtest --pipe`, the offline harness, rather than captured from
Resolume. Resolume's bundled demo clip Metalive at the defaults.</sub>

<!-- downloads:start -->

## Download

**[v0.1.0](https://github.com/stoatworks-labs/lowband/releases/tag/v0.1.0)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`lowband-0.1.0-macos-universal.dmg`](https://github.com/stoatworks-labs/lowband/releases/download/v0.1.0/lowband-0.1.0-macos-universal.dmg) | 259 KB |
| Universal (Apple Silicon + Intel) · .zip archive | [`lowband-macos-universal.zip`](https://github.com/stoatworks-labs/lowband/releases/latest/download/lowband-macos-universal.zip) | 219 KB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`lowband-0.1.0-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/lowband/releases/download/v0.1.0/lowband-0.1.0-windows-x86_64-setup.exe) | 236 KB |
| x64 · .zip archive | [`lowband-windows-x86_64.zip`](https://github.com/stoatworks-labs/lowband/releases/latest/download/lowband-windows-x86_64.zip) | 132 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/lowband/releases](https://github.com/stoatworks-labs/lowband/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## The one idea

Hi8 is Video8 with the luma's FM carrier moved up. Video8 records the picture as a
frequency between 4.2 MHz (the sync tip) and 5.4 MHz (peak white), and Hi8 between 5.7 and
7.7 MHz, with 2.0 MHz of deviation where Video8 has 1.2. The colour, heterodyned down under
the luma at 732 kHz (PAL) or 743 kHz (NTSC), stayed put.

So a Video8 deck reads a Hi8 tape through a head, a channel and a demodulator built for a
carrier a megahertz and a half lower, and **lowband models the luma as that FM signal**:
modulated by the tape's format, band-limited by the deck's channel, limited, demodulated by
counting zero crossings at 40.5 MHz, mapped back to volts by the deck's idea of the format
and de-emphasised with the deck's time constant. Nothing in the picture is drawn on.

## What falls out

- **The contrast is 5/3 too high.** The deck maps 1.2 MHz of swing to the full picture, and
  the tape swings 2.0. Midtones go bright and highlights clip.
- **A glow trails every highlight.** Hi8 pre-emphasises with a 0.47 µs time constant and the
  Video8 deck de-emphasises with 1.3 µs. Under the mismatch a step arrives half-way at once
  and creeps the rest of the way over a few microseconds: a bright edge smears to the right,
  a dark one leaves a glow behind it.
- **The black lifts.** The same mismatch on the sync pulse's trailing edge: the back porch,
  where the monitor clamps black, still holds part of the sync when it's read, so black
  comes out about 5 % up (6 % on NTSC).
- **Black streaks after bright edges.** At a black-to-white edge the pre-emphasis throws the
  carrier up to the white clip, 10.1 MHz, where the Video8 deck's band passes a twentieth
  of it. The limiter loses the crossings, the demodulator reads a low frequency, and the
  picture dips well below black just after the edge.
- **The highlights break up first.** Tape noise is the same at every frequency, but the
  carrier for white sits furthest outside the deck's band, so its carrier-to-noise is the
  worst. Raise Tape Noise or Head Clog and the whites dissolve into sparkle while the
  darks, and a Video8 tape at the same settings, stay clean.
- **The colour comes through**: Video8's own soft colour, because the colour-under band
  is common to both formats.

Play a Video8 tape, or use a Hi8 deck (which detects each tape's format and plays it in its
own mode), and the picture is clean. Those are the references the mismatch is measured
against.

![Two of Resolume's demo clips three ways: a Video8 tape on a Video8 deck and a Hi8 tape on a Hi8 deck, both clean; then the Hi8 tape on the Video8 deck, brighter, with a glow trailing right of the figures and the gold head's lit side broken into sparkle](docs/comparison.jpg)

<sub>Rendered by `lbtest --pipe` at the defaults, changing only Recording and Deck: Video8 on
Video8, Hi8 on Hi8, Hi8 on Video8.</sub>

[![Lowband — a Hi8 tape on a Video8 deck, modelled, for Resolume](docs/video-thumb.png)](https://www.youtube.com/watch?v=fpdHTg4QvBk)

*[Watch it](https://www.youtube.com/watch?v=fpdHTg4QvBk) (83 seconds): the defaults, the
clip against both references, the mismatch alone with its glow and lifted black, the black
streaks after the lit pillars, the highlights breaking up under tape noise while a Video8
tape only grains, the head clog, the sync AGC and dropouts. It's all the plugin's own
output. An FFGL plugin doesn't have a window to film, so the footage comes from this repo's
offline harness (`lbtest --pipe`, driven by a cue sheet) rather than captured from
Resolume. The clips are Resolume's bundled demo media.*

### How it differs from Colourunder, Ferric and Old Cathode

[Colourunder](https://github.com/stoatworks-labs/colourunder) is VHS's colour-under chroma,
head switch, tracking and dropout compensator; its luma "FM" is a noise shape, never a
carrier, and it says it has no pre-emphasis clipping. Lowband has no head switch, no
tracking and no chroma heterodyne: its whole subject is the luma carrier and what a deck
built for another one makes of it. [Ferric](https://github.com/stoatworks-labs/ferric) is
the tape transport and the noise-reduction round trip, and
[Old Cathode](https://github.com/stoatworks-labs/old-cathode) the broadcast composite route.
None of them modulates a carrier.

### The honest limit

I couldn't find first-hand what a real Video8 deck shows on a Hi8 tape. Forum summaries say
snow and streaking, and a Sony patent only says the picture "tends to be disturbed", which is
about as much as a patent ever tells you. This picture is the model's prediction. The deck's
channel is a decoder's filters standing in for a real head, equaliser and RF stage (a 1.9 MHz
high-pass and an 8th-order Butterworth at 7.0 MHz); the emphasis is the main shelf only, with
no non-linear emphasis; the white and dark clips come from a comment marked with a question
mark; and I chose the noise levels and the clog's range. There's no head switch, no tracking,
no time-base error, no dropout compensator and no chroma noise: colourunder and ferric have
those.
[ATTRIBUTIONS.md](ATTRIBUTIONS.md) says which figures are sourced.

## Controls

| Group | |
| --- | --- |
| **Tape** | Recording (Video8, Hi8), Tape Noise (off at 0, then a carrier-to-noise ratio from 46 dB down to 10 dB), Dropouts (missing oxide: the carrier dips 30 dB for 1–25 µs). |
| **Deck** | Deck (Video8, Hi8: a Hi8 deck plays each tape in its own mode), Standard (PAL, NTSC), Head Clog (the head-to-tape spacing a dirty head adds, up to 0.15 µm, which costs the high carriers most). |
| **Monitor** | Sync AGC (off: the monitor clamps black and nothing else; on: it also scales the picture so the sync is its nominal height — which on a Hi8 tape takes back only part of the 5/3, because the sync is read through the same mismatched emphasis and measures short: Hi8 on Video8 ends at about 1.23× instead of 1.67×), Mix. |

The defaults are a PAL Hi8 tape on a Video8 deck with some tape noise (24.4 dB), a slightly
dirty head (0.06 µm) and a few dropouts: the highlights break up and the darks hold. I picked
them on Resolume's demo clips. The output is opaque at Mix 1, since a tape has no alpha.

## Presets in Resolume's preset menu

From v0.1.1, Resolume's own preset menu (the dropdown at the top of the effect's panel) has
six presets for SW Lowband. Lowband has no Preset control, so all six are Arena-only. Each
sets Recording, Deck, Tape Noise, Dropouts, Head Clog and Sync AGC:

- **Wrong Deck**: the defaults. A Hi8 tape on a Video8 deck, Tape Noise 0.6 (24.4 dB),
  Dropouts 0.15, Head Clog 0.4 (0.06 µm), Sync AGC off.
- **Wrong Deck with AGC**: the same mismatch, gentler (Tape Noise 0.4, Dropouts 0.1, Head
  Clog 0.25), with Sync AGC on, which takes the contrast back from 1.67× to about 1.23×.
- **Home Video8**: a Video8 tape on its own deck with light wear (Tape Noise 0.3, Dropouts
  0.1, Head Clog 0.15): Video8's soft, clean picture with a little grain.
- **Hi8 Camcorder**: a Hi8 tape on a Hi8 deck with light wear (Tape Noise 0.25, Dropouts
  0.08, Head Clog 0.15): the sharpest of the six, the format as it was meant to play.
- **Clogged Heads**: a Hi8 tape on a Video8 deck with the head fully clogged (Head Clog 1,
  0.15 µm), Tape Noise 0.75 and Dropouts 0.3: the carriers sink under the noise and the
  picture breaks into snow, the highlights first.
- **Chewed Tape**: a worn Video8 tape on its own deck (Tape Noise 0.85, Dropouts 0.6, Head
  Clog 0.6): heavy grain and about 11 dropouts a frame, but none of the wrong deck's look.

Three things worth knowing when you pick one or make your own: Head Clog shows only when
Tape Noise is above 0; with Deck on Hi8 both tapes play cleanly, so the wrong-deck look needs
Recording on Hi8 with Deck on Video8; and Sync AGC matters mostly when the deck and the tape
don't match. `presets/arena.json` has the exact names and values.

There's nothing to install: the first time Arena or Avenue loads Lowband, it writes them into
`Documents/Resolume Arena/Presets/Video Effects/SW Lowband/` (Avenue's own folders in Avenue)
before Resolume reads that folder. Loaded anywhere but Resolume, it writes nothing. No preset
touches Standard (PAL or NTSC is your show's raster, not a look), Mix or Arena's own Opacity.
Lowband only replaces a preset it wrote and you haven't changed: edit one and yours stays,
delete one and it stays gone. Delete the `SW Lowband` folder to get them all back, or set
`STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

## Status

**v0.1.1, and still early days.** v0.1.0 came out on 4 October 2026, for macOS (universal)
and Windows (x64). The [user guide](https://stoatworks-labs.com/software/lowband/guide/) is
the place to start, and the [project page](https://stoatworks-labs.com/software/lowband/) has
the downloads. v0.1.1 adds the presets above, and:

- **The tape and the deck run once a frame, however often Resolume draws it.** Resolume draws
  every frame two or more times (its output, its preview, its thumbnails). v0.1.0 ran the
  whole tape-and-deck simulation on every draw; now a repeat draw of the same moment, with the
  same settings and at the same size, reuses the deck's picture, and only the last pass runs,
  reading the clip and Mix fresh. In the harness, with each frame drawn three times, 11–14 ms
  a frame became 4–5 ms (the table below). Moving Mix no longer reruns the simulation.
- The clock no longer takes a wrong step (up to 0.3 s) on the frame where it settles whether
  the host counts seconds or milliseconds, and the preview and the output read the same time
  for the same frame. No visible change is expected.
- It gives Resolume's drawing state back as it found it, and Resolume's own blending or
  clipping can't spoil its picture. Before, a host that left a pixel-upload buffer bound made
  every frame fail.
- Adding it no longer runs a shell command (about 5 ms), and the log is written whatever your
  home folder's name contains (a quote used to stop it). The log opens on its first line, when
  the plugin first sets up its graphics.

### Measured offline, on macOS

`tools/verify.sh` passes on this machine against a fresh universal Release build, running
every check at 320×180, 960×540 and 1280×720 and again on Apple's software renderer at
320×180. Here's what it shows:

- **Carriers.** Counted crossings in the recorded RF: Video8 4.1997 / 4.5600 / 5.3999 MHz
  at sync tip, blanking and white (PAL), Hi8 5.6988–5.6997 / 6.3001 / 7.7001 MHz, each
  within its window's settling and counting bound.
- **Matched decks.** Video8 on Video8 and Hi8 on Hi8, both standards: flat fields of 0.05,
  0.15 and 0.25 read back to 3.1e-4 at worst, inside the 2f carrier residual's bound.
- **Gain.** Hi8 on Video8: 1.66675 (PAL) and 1.66679 (NTSC) against 2.0 / 1.2 = 1.66667;
  matched decks 1.00003, 0.99980.
- **Emphasis.** Hi8 on Video8: the step's tail decays with 1.30–1.32 µs at the three
  rasters, against the deck's 1.30 µs; a rising step arrives short and creeps up; a
  matched deck leaves no tail (under 5e-4 of white 2.5 µs after the edge).
- **Clamp.** The lifted black reads 0.0497 (PAL) and 0.0581 (NTSC) against 0.0516 and
  0.0603 predicted from the analytic sync response at the clamp's window; a Video8 tape
  reads −0.0003.
- **Threshold.** At 30 dB, Hi8 on Video8 is 2.62× as noisy at white as at black (the
  band's |H| ratio, first order, says 2.17); a Video8 tape on the same deck 1.02 (1.00).
- **Streak.** A black-to-white edge on Hi8 on Video8 dips 0.56 below black, a third of
  the step; on a Hi8 deck 0.001.
- **Wallace.** The clog's 49 taps realise e^(−2πd/λ) less their own truncation to 1e-8,
  and stay within 0.2 dB of the law from 4.2 to 10.1 MHz up to 0.15 µm.
- **Registration.** A matched deck puts a small step 0.24–0.37 raster pixels late, within
  0.07 px of what the filters' own shape predicts once their DC delays are taken out.
- **Intake and display.** The intake is the host's exact area average in Y'UV to 1.3e-7;
  the host picture is the deck's picture read back, within GLSL's own division error.
- **Dropout.** A forced dropout changes its own line only, from 0.7 µs before it starts.
- **Threads.** 1, 3 and 8 workers give the same picture bit for bit, with noise, dropouts
  and a clog.
- **Resize.** A resize to 1.5× and back leaves every subpixel as it would have been.
- **Repeat draws** (from v0.1.1). 40 frames drawn three times each give the pictures drawn
  once, with the engine run 40 times, not 120. Mix moved between two draws of a frame changes
  the picture without running the engine; a deck control or the host's size moved between two
  draws runs it again and gives a fresh instance's picture. A host clock stuck while the clip
  moves shows the frame's picture for 8 draws, then follows the clip (v0.1.0 failed 3 of these
  5). `--pipe` with every frame drawn three times is the stream drawn once, byte for byte; and,
  checked once by hand, the stream drawn once is v0.1.0's.
- **GL state** (from v0.1.1). A host state that is none of the defaults (blend, scissor, depth
  test, culling and a colour mask on, its own program, vertex array, buffers and textures, odd
  pixel-store values, and in one of two runs a pixel-unpack buffer bound) comes back unchanged
  from InitGL, every draw and DeInitGL; no draw fails, and the last frame is a clean context's,
  value for value. Under v0.1.0, 172,800 of 230,400 values were off (by up to 0.75), and with
  an unpack buffer bound every draw failed.
- **Clock** (from v0.1.1). The clock as Resolume hands it over (milliseconds from 499,000,000,
  the unit left to the plugin's vote, each instant drawn two or three times) at 60, 30 and
  25 fps, a millisecond clock 300 ms ahead, and a seconds host: every repeat reads its first
  draw's time, the unit settles by the eighth instant, and every instant steps by the host's
  own frame to within 1e-9 s, the one the unit settles on included (v0.1.0: up to 0.3 s off).
  A host clock that never moves is a stopped clock after 8 draws, and the tape runs on.
- **Load** (from v0.1.1). The process's first constructor takes 9 µs (the bound is 1 ms) and
  makes no log folder; the first log line makes it, through a path with a quote and a space
  in it. v0.1.0 took 4.9 ms and wrote no log under a quoted path.
- **Negative controls.** Hi8 written from Video8's tip fails the carriers; a demodulator
  counting only rising crossings, the matched decks; the deck using the tape's map, the
  gain; the deck using the tape's emphasis, the tail and the clamp; a Video8 band as wide as
  Hi8's, the threshold and the streak; the clog at the other standard's writing speed,
  Wallace; no delay compensation, registration; a dropout two lines down, the dropout;
  noise seeded by worker, the threads; a resize that restarts the clock, the resize; every
  draw running the engine, as v0.1.0 did, the repeat draws. One
  character changed in the shipped GLSL (a Y' weight) fails `--intake`; one in the
  demodulator's B-spline fails `--matched` and `--gain`.
- **No dead controls**: all 8 change the picture.
- **The bundle** is universal, and oxbow sees `SW Lowband`, `LB01`, an effect, and renders
  120 frames through `plugMain`.
- **Arena presets** (from v0.1.1): the preset XML compiled in is what `presets/arena.json`
  says (the preset kit's `build . --check`).

Render cost, `lbtest --bench` at the defaults (best of three, `glFinish` both sides, on a
machine running other builds, 29 November 2026), as a share of a 60 fps frame. Resolume draws
every frame two or more times, so the columns drawn three times are nearer what it asks:

| | drawn once | drawn three times | v0.1.0, drawn three times | state held |
| --- | --- | --- | --- | --- |
| 1280×720 | 3.7 ms (22 %) | 3.7 ms (22 %) | 11.2 ms (67 %) | 26 MB |
| 1920×1080 | 4.1 ms (24 %) | 4.1 ms (25 %) | 12.4 ms (74 %) | 26 MB |
| 3840×2160 | 4.5 ms (27 %) | 5.4 ms (32 %) | 13.9 ms (84 %) | 26 MB |

The figures this README gave for v0.1.0 (3.9 / 4.2 / 5.3 ms) were per draw, so in Resolume
it cost two to three times that. From v0.1.1 a repeat draw runs only the display pass, which
is why three draws cost 0.8 ms more than one at 4K, where that pass costs most. A repeat at
another size runs the whole engine, as v0.1.0 did, and whether Arena draws its thumbnails and
preview at the output's size isn't known, so there's no figure for Resolume itself.

The FM chain runs on the CPU, eight lines in lock step on up to eight worker threads. About
2.6 ms of that is the chain (`lbtest --profile`: 14 ms on one worker), and the rest is the
GPU's intake, the read-back and the upload. The size of the host barely matters, because the
chain always runs on the standard's own 701 × 576 (or 711 × 480) raster.

### In Resolume, on macOS

**v0.1.1 in Resolume Arena 7.29**: Resolume has only driven it through its REST API. It
loads, and each of the six presets is listed under SW Lowband and recalls exactly the values
`presets/arena.json` asks for, read back through the API. Each was drawn there as a still on a
test picture; none was watched moving, so the fixes above are proven by the harness, not in
Resolume. v0.1.0 was never loaded into Resolume on macOS.

### In Resolume, on Windows

v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded it with every control as declared and listed and recalled all 6 presets exactly; the gate passed 9 checks and failed none.

The fleet's Arena gate (`plugin-bench`) loaded a CI build of v0.1.0 into Resolume Arena
7.27.1 on a Windows VM with no GPU (Mesa llvmpipe), 4 October 2026: 9 passed, 0 failed.
`SW Lowband` registers as `LB01`, an effect; all 14 host controls match the declared name,
order, type, range and default, including the two names at Resolume's length limit; the
effect renders; Arena logged no shader or error lines and survived the run. 7 of the 9
controls that can move the picture were shown doing so (Recording, Tape Noise, Deck, Head
Clog, Sync AGC, Mix and Arena's own Opacity). Dropouts and Standard were inconclusive: the
tape noise is drawn afresh every frame, and their change to one frame was no bigger than
that floor. Software rendering says nothing about a GPU, or about speed.

### Not done

- **In Resolume, only driven through Arena's REST API.** On macOS, v0.1.1's presets were
  listed, recalled and drawn as stills in Arena 7.29; nobody has watched it moving in Arena's
  window or in a show. On Windows only v0.1.0, on a VM with no GPU.
  v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded it with every control as declared and listed and recalled all 6 presets exactly; the gate passed 9 checks and failed none.
- **Whether Arena's repeat draws come at one size** is an open question. The saving above
  holds when they do; a thumbnail drawn at another size runs the whole engine, as v0.1.0 did.
- **Never compared with a real deck.** I couldn't find a capture of a Hi8 tape on a Video8
  machine to check the look against.
- Windows' CPU cost is unknown: the lane loops rely on the compiler vectorising them, which
  clang does here and MSVC may not.
- Only seen on Resolume's bundled demo clips, never on camera footage.
- No OpenFX port, and no Preset control: the six presets are only in Resolume's own menu.

## Browser demo

[lowband-demo.stoatworks-labs.com](https://lowband-demo.stoatworks-labs.com/) runs the
plugin's own intake and display shaders in WebGL2, spliced in from `source/Shaders.cpp` by
`demo/tools/sync_shaders.py` and checked by `demo/tools/check_shaders.py` from
`tools/verify.sh` against what `lbtest --dump-shaders` says the plugin compiles, over the
same RGBA32F rasters. Between them, the CPU engine (the FM recording, the tape and the
Video8 deck's demodulator at 40.5 MHz) is a hand port to JavaScript (`demo/engine.js`,
`dsp.js`, `model.js`) running in Web Workers, and the page says so: it shows the last frame
the workers finished, about 30 frames of tape a second on an M4 Max against the plugin's
every frame. `demo/tools/check_port.sh` (also run by verify) compiles the plugin's own
constructor, `ProcessOpenGL` and engine with GL replaced by a recorder and finds the port's
48.6 million uploaded floats over eleven scenarios bit-identical to the C++ as written and to
the Intel slice, and the port's 13 repeat draws uploading nothing where the plugin uploads
nothing; the Apple-silicon slice fuses multiply-adds, and 851 of those floats then differ by
more than 1/255, all under tape noise, at the demodulator's threshold, where one rounding can
add or lose a zero crossing. Driven frame by frame
against `lbtest --pipe --fps 60` on the same input, every pixel agrees to 1/255. Generated
clips only, or your own image or video, which never leaves the page. No sound: the plugin
has none.

## Build

Needs CMake 3.15+, a C++17 compiler and the FFGL SDK submodule.

```sh
git clone --recurse-submodules https://github.com/stoatworks-labs/lowband
cd lowband
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

The macOS bundle is universal (Apple Silicon and Intel). `cmake --install build` copies it
into `~/Documents/Resolume Arena/Extra Effects`; for Avenue, pass
`--prefix "$HOME/Documents/Resolume Avenue/Extra Effects"`.

## Building and testing

```sh
tools/verify.sh                                   # everything, ~10 minutes
./build/lbtest --list                             # the parameters
./build/lbtest --gain --size 320x180              # one check
./build/lbtest --negative                         # every check can fail
./build/lbtest --instant --glstate                # a frame drawn three times is one; the host's GL state
./build/lbtest --clock                            # the clock as Resolume hands it over
./build/lbtest --construct                        # the constructor takes microseconds
./build/lbtest --bench --repeat 3                 # the cost with each frame drawn three times
python3 tools/sweep.py                            # no dead controls
ffmpeg -i clip.mov -vf fps=60 -f rawvideo -pix_fmt rgba - | ./build/lbtest --pipe --size 1280x720 | ffplay -f rawvideo -pixel_format rgba -video_size 1280x720 -framerate 60 -
```

The presets in Resolume's menu are written by hand in `presets/arena.json`.
`arena_presets.py build .`, from the fleet's preset kit
(stoatworks-backend/resolume-presets), turns that into the XML under `presets/arena/`, which
is committed and compiled into the plugin, and `tools/verify.sh` checks it is current.

`CLAUDE.md` is the command reference and `AGENTS.md` the reasoning: the chain, the traps,
which figures are sourced, and where every tolerance comes from.

## License

MIT — see [LICENSE](LICENSE). What it builds on is in [ATTRIBUTIONS.md](ATTRIBUTIONS.md).

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->
