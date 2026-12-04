# lowband

A Hi8 tape played back on a Video8 deck — the luma as a real FM signal, written by Hi8 at
5.7–7.7 MHz and read by a Video8 deck's channel and demodulator built for 4.2–5.4 MHz (5/3
too much contrast, a glow trailing every highlight from the mismatched emphasis, a lifted
black, black streaks after bright edges, highlights that break up first under tape noise;
the colour-under chroma is common to both, so the colour survives) — as an FFGL **effect**
(`SW Lowband`, `LB01`) for Resolume Arena/Avenue. C++/GLSL, CMake MODULE → universal
`.bundle` (macOS) + Windows `.dll`. MIT.

Read `AGENTS.md` before changing the chain, a format's number, a filter or a check's
tolerance.

## Commands (CMake)
- Configure: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
- Fast dev build: add `-DCMAKE_OSX_ARCHITECTURES=arm64`
- Universal (what ships): `cmake -B build-universal -DCMAKE_BUILD_TYPE=Release`
- Build: `cmake --build build --parallel`
- Install into Arena: `cmake --install build` — **not run from a session**, it writes
  into `~/Documents/Resolume Arena/Extra Effects`
- Render a frame offline: `./build/lbtest --out /tmp/f.png --size 1920x1080`
  (90 frames of the moving card at a synthetic 60 fps, then the last one;
  `--average` writes the mean of every frame instead)
- Set anything by name: `--set "Recording=0" --set "Tape Noise=0.8" --set "Head Clog=0.6"`
  (0..1 for sliders, the element index for options — Video8 0, Hi8 1; PAL 0, NTSC 1 —
  0/1 for Sync AGC)
- List parameters, kinds, defaults and ranges: `./build/lbtest --list`
- Other sources: `--source flat --level 0.5`, `--source white`, `--source black`
- The exact GLSL the plugin compiles: `./build/lbtest --dump-shaders DIR`
- Footage through the real plugin — **`--pipe`**, raw RGBA frames in, raw RGBA frames
  out, with `--size WxH`, `--fps N` (frame n is clocked at n / fps) and an optional
  `--script` of `frame Parameter Name value` cues. A slider ramps linearly between
  cues; an option and a boolean STEP (they hold the last cue at or before the frame); an
  event fires on its cue frame only. A cue naming no parameter is refused with exit 2, a
  partial frame at the end of stdin ends the stream cleanly, a failed render or a closed
  stdout exits 1 (SIGPIPE is ignored, so never 141):
  `ffmpeg -i clip.mov -vf fps=60 -f rawvideo -pix_fmt rgba - | ./build/lbtest --pipe --size 1280x720 [--script cues.txt] | ffmpeg -f rawvideo -pix_fmt rgba -s 1280x720 -r 60 -i - out.mov`
- The engine's cost alone at 1, 2, 4 and 8 workers: `./build/lbtest --profile`
- **`--repeat N`** (with `--out`, `--pipe`, `--bench`): draw every frame N times at the same
  host time, as Resolume does (the output, the preview, thumbnails)

## Verify
- Everything: `tools/verify.sh` (fresh universal build + glslc + the reserved-word grep
  + the demo's shaders and `check_port` + 18 checks at 320x180, 960x540 AND 1280x720 AND
  on the software renderer + names/model + the "host" step (`--construct`, `--clock`) +
  --pipe, its repeat check included + the sweep + both bench tables + the bundle + oxbow +
  the "Arena presets" step; ~10 min on this Mac)
- The recorded carriers, by counted crossings: `./build/lbtest --carrier`
- A matched deck gives a flat field back: `./build/lbtest --matched`
- Hi8 on Video8 has the gain 2.0 / 1.2: `./build/lbtest --gain`
- The mismatched emphasis's tail is the deck's 1.3 us: `./build/lbtest --emphasis`
- The lifted black, against its analytic prediction: `./build/lbtest --clamp`
- White noisier than black by the band's |H| ratio: `./build/lbtest --threshold`
- The streak after a bright edge: `./build/lbtest --streak`
- The clog is Wallace's 54.6 d / lambda dB: `./build/lbtest --wallace`
- A matched deck puts an edge back: `./build/lbtest --registration`
- The intake's area average and the display's read-back: `./build/lbtest --intake --display`
- A dropout disturbs its own line: `./build/lbtest --dropout`
- Any worker count gives the same picture: `./build/lbtest --threads`
- The state survives a resize: `./build/lbtest --resize`; alpha: `./build/lbtest --alpha`
- The host's GL state handed back, and none of it in the picture (a dirtied host, with and
  without an unpack buffer bound, through InitGL, eight instants drawn twice and DeInitGL):
  `./build/lbtest --glstate`
- An instant drawn three times is one (the same picture, the engine run once; Mix at a
  repeat runs nothing; a deck control or the host's size runs it again; a stuck clock counts
  again past 8 draws): `./build/lbtest --instant` (the engine-run count is
  `EngineForTest().ProcessCallsForTest()`)
- The clock as Resolume hands it over (ms, the unit left to the vote, each instant drawn
  2-3 times; the wall clock played with `SetWallClockForTest`; 64x36 whatever `--size`):
  `./build/lbtest --clock`
- The process's FIRST constructor under 1 ms and no log folder, the first line opening the
  log through a quoted path (no GL; `main()` runs it first): `./build/lbtest --construct`
- The checks can fail: `./build/lbtest --negative` (13); one perturbation verbosely:
  `./build/lbtest --perturb BITS --gain` (bits in `Model.h`; 1024, `kPerturbEveryDraw`, is
  every draw running the engine, which `--instant` must fail)
- The plugin's numbers against the stated ones, no GL: `./build/lbtest --names --model`
- Every check takes `--size WxH`; CI runs them at 320x180
- CI's renderer, on this Mac: `LBTEST_RENDERER=software ./build/lbtest --display --size 320x180`
- No dead controls: `python3 tools/sweep.py` (`--size WxH`, `--jobs N`)
- Render cost and the state held: `./build/lbtest --bench`; as Resolume draws:
  `./build/lbtest --bench --repeat 3` (ms an instant)
- What a host sees: `~/Projects/resolume/oxbow/build/oxbow probe build-universal/Lowband.bundle`
- The Arena presets are current: verify.sh's "Arena presets" step runs the kit's
  `arena_presets.py build . --check` (kit path overridable with `ARENA_PRESETS_KIT`;
  skipped loudly without the backend checkout)

## Arena presets
- SW Lowband (`presets/arena/Video Effects/SW Lowband/`) has six, all Arena-only (there is
  no Preset control): Wrong Deck (the defaults), Wrong Deck with AGC, Home Video8, Hi8
  Camcorder, Clogged Heads, Chewed Tape. Ledger `LB01`
  (`arena_presets_embed(lowband_core … LB01)`).
- **`presets/arena.json` is hand-written.** Edit it, then
  `python3 ~/Projects/infrastructure/stoatworks-backend/resolume-presets/arena_presets.py build <worktree>`
  for `presets/arena/**.xml`, compiled in by `cmake/ArenaPresets.cmake`. Commit both: the
  build only embeds the XML. Choices are by option NAME, looked up in
  `presets/arena-schema.json`.
- `keep`: Standard (the show's raster, not a look), Mix, Opacity. The About block is never
  carried.
- `presets/arena-schema.json` is `arena_presets.py harvest <worktree>` against a running
  Arena; redo it when a control changes. `check` and `shots` need Arena restarted on the
  new build.
- `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are vendored by the kit's
  `sync.sh`; edit the master. The constructor calls `installBundled`, which writes only
  inside Arena/Avenue, once per process, and never deletes: keep preset names stable once
  shipped.

## Notes
- **The deck, not the look.** `Model.{h,cpp}` holds the numbers: the two formats (FM
  carriers, deviation, emphasis, clips, the deck's bands), the two standards, the noise,
  the clog's taps, the dropouts. `Engine.{h,cpp}` is the chain. `Shaders.cpp` only brings
  the host frame onto the raster and takes the deck's picture back. A wrong format number
  is a fix in `Model.cpp`.
- **Two rates.** The picture at 13.5 MHz (701 pixels of PAL's active line, 711 of NTSC's);
  the FM chain at 40.5 MHz, exactly 2592 or 2574 samples a line. Pixel i's centre is at
  sample activeStart + 3 i + 1.
- **The CPU does the signal.** Read back, eight lines in lock step (`dsp::Cascade::kLanes`)
  per batch, batches shared between up to eight workers, uploaded. A line's arithmetic
  never depends on the worker count (`--threads`).
- **A cascade's state stays in registers** (`RunLanes`, templated on the section count);
  the hot loops are flat or lane-wise with `LB_RESTRICT`. Through memory the IIR chain was
  three times slower; without restrict clang did not vectorise the FM loop.
- **The demodulator** spreads each crossing's unit of area over four samples with a cubic
  B-spline, at a time refined by Newton steps on a cubic. The two-sample split and the
  linear estimate each left a ripple on white (2 %, then 0.7 %).
- **The deck's delay is compensated** with the DC group delay of the chain for its own
  format, as a delay line would be; a small step's 50 % point lands 0.24–0.37 px later,
  which `--registration` predicts from the filters' shapes.
- **Time is seconds since the first frame, in double** (clamp's Clock); only the video
  frame (25 or 29.97 Hz) that seeds the noise and the dropouts reads it. Nothing is carried
  from one frame to the next, except, from one DRAW to the next, the deck's last picture.
- **Repeat draws:** Resolume draws every instant 2+ times at one SetTime. In
  `Clock::Update`, first, a step under `kRepeatSeconds` (0.0005; raw units until the unit
  is known) moves nothing, not the clock and not the vote, for up to `kMaxRepeats` (8) in a
  row; more is a stopped clock and every call counts. `Repeated()` says so, and a repeat
  with `sameDeck` settings, the same host size and raster runs the display pass alone on the
  lines texture (no intake, read-back, engine or upload; the clip and Mix read fresh).
- **A repeat cache keyed on the instant shows the first picture for up to 8 draws** if one
  instance is fed different pictures at a frozen time (`--matched` failed 8 of 12 that
  way): any check that renders different pictures in one session must move the time.
- **The frame the unit is settled on steps on the wall clock**, then the clock re-anchors
  to the host's; never a step across the two clocks (their difference is the host's origin,
  which is anything).
- **`HostGLState` (`GLState.h`, two units)** goes round InitGL, ProcessOpenGL and DeInitGL:
  the `ffglex::Scoped*` bindings leave 0 behind, not the host's state, and InitGL leaked
  too. It saves the host's state and puts it back on every return, and turns blend, depth,
  scissor and cull off, unbinds the pixel buffers and zeroes row lengths and skips for the
  passes. A host's bound pixel-unpack buffer made every v0.1.0 draw fail.
- **Never call `diag::init` from the constructor**: the log's folder (mkdir(2), never a
  shell) and file are made on the first line logged, InitGL's. The constructor makes no
  folder and writes no log line of its own, but inside Resolume its preset install may
  write files, and `presetLog` calls `diag::init` itself.
- **Output alpha is 1 at Mix 1** (`mix( src.a, 1, Mix )`): a tape has no alpha.
- **`Perturb` bits and the `...ForTest` hooks are test hooks**, inert in the plugin.
- **Parameter names must be unique as Arena reduces them** (lower case, no spaces).
- `SetParamInfo` clamps a STANDARD default into 0..1 before `SetParamRange` can widen it.
- Override `SetTextParameter` to return FF_SUCCESS for the About block, or no host can
  instantiate the plugin at all.
- `lowband_core` is an OBJECT library, not STATIC — the plugin registers itself from a
  file-scope constructor nothing references by name.
- macOS build must be universal. Verify with `lipo`, never the build log.
- FFGL id is `LB01`. Display name `SW Lowband`.
- `StoatworksAbout*.h`, `ATTRIBUTIONS.md` and `.github/ISSUE_TEMPLATE/` are GENERATED by
  stoatworks-backend's sync scripts from the fleet tables. Never hand-edit them.
- **Reverting a mutation:** Apple's make compares mtimes to the second. Delete the object
  (`build/CMakeFiles/lowband_core.dir/source/X.cpp.o`) or the reverted source is not rebuilt.

## Browser demo

`demo/` is the page at **lowband-demo.stoatworks-labs.com**, deployed from `wrangler.toml`
(a Worker route over a proxied `AAAA 100::` DNS record, not a custom domain) by any push to
main (`.github/workflows/deploy.yml`) or `cf-run npx wrangler deploy` — no build step; what
is committed is what is served. `demo/vendor/` is copied in by
`~/Projects/infrastructure/stoatworks-backend/resolume-demo/sync.sh lowband` and is not a
place to edit.
- **A shader change in the plugin: `python3 demo/tools/sync_shaders.py`**, then
  `python3 demo/tools/check_shaders.py --dump DIR` after `lbtest --dump-shaders DIR`
  (verify.sh does both). Never hand-edit the generated block.
- **A change to Engine.cpp, Dsp.cpp, Model.cpp, Controls.cpp, Clock.cpp, the constructor or
  ProcessOpenGL means the same change by hand in `demo/engine.js`, `dsp.js` or
  `model.js`**, then `demo/tools/check_port.sh` (verify.sh runs it; `--quick` for three
  scenarios): it compiles the plugin's own code under a recorder and compares every
  uploaded float bit for bit. A C++ `float` operation is one `Math.fround`, in order.
- `check_port` from v0.1.1: 11 scenarios, 44 frames, 13 of them repeat draws; on those
  refport writes NO upload file and the port must agree it showed its last picture.
  `PARAMS p0 .. p7` before a frame's time line changes the floats from that frame on.
  refport stubs `installBundled`, `presetLog` and `HostGLState` (the pasted constructor and
  ProcessOpenGL use them). `model.js` ports the repeat guard and `redraw`; the page ignores
  `redraw` and draws each frame once.
- The engine runs in Web Workers (`demo/engine-worker.js`), one line at a time — the
  plugin's lanes are independent — and the page shows the last finished frame.
- Verify the live page by content:
  `curl -s 'https://lowband-demo.stoatworks-labs.com/?cb=1' | grep -o '<title>[^<]*'`.

## Not done yet
- **In Resolume on macOS, only driven through REST**: v0.1.1 loaded in Arena 7.29, all six
  presets listed and recalled exactly (`arena_presets.py check`) and drawn as stills
  (`shots`), never checked moving. The v0.1.1 fixes are proven by the harness, not in
  Arena. Windows: v0.1.0 through the Arena gate (no GPU).
  v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded it with every control as declared and listed and recalled all 6 presets exactly; the gate passed 9 checks and failed none.
- Whether Arena's repeat draws pass the same input size is unknown; a draw at another size
  runs the engine.
- Windows' CPU cost unknown. No OpenFX port, no Preset control (the six presets are
  Arena-only).
- Released v0.1.0 (2026-10-04); v0.1.1 next (the Arena presets and the host fixes).

## Diagnostics

`source/Diag.{h,cpp}` — log file only, no crash handler (this runs inside Resolume).
The folder and file are made on the first line logged (InitGL's), never by the
constructor; `LOWBAND_LOG_DIR` overrides the folder.

    ~/Library/Logs/lowband/lowband.YYYY-MM-DD.log
