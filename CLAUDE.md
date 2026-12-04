# gauge

The film strip itself, as two FFGL plugins for Resolume Arena/Avenue from one core:
**SW Gauge** (`GU01`, effect, `Gauge.bundle`) and **SW Gauge Leader** (`GU02`, source,
`Gauge Leader.bundle`). C++/GLSL, CMake MODULE → universal `.bundle`s (macOS) + Windows
`.dll`s. MIT.

Read `AGENTS.md` before changing the strip's numbers, the camera, the held frames or
the leader.

## Commands (CMake)
- Configure: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
- Fast dev build: add `-DCMAKE_OSX_ARCHITECTURES=arm64`
- Universal (what ships): `cmake -B build-universal -DCMAKE_BUILD_TYPE=Release`
- Build: `cmake --build build --parallel`
- Install into Arena: `cmake --install build` -- **not run from a session**, it writes
  into `~/Documents/Resolume Arena/Extra Effects`
- Render a frame offline: `./build/gutest --out /tmp/f.png --size 1920x1080`
- The source: `--plugin source` on any command
- Set anything by name: `--set "Format=35 mm Scope" --set "Mode=Strip" --set "Travel=0.8"`
  (0..1 for sliders, an option by its element's name or index, 0/1 for booleans);
  anything that is neither a number nor an option is refused with exit 2
- Press an event at a frame: `--press "Roll Leader@10"`
- Feed the FFT input: `--tone 3=0.5` (bin 3, magnitude 0.5; repeatable)
- List parameters, kinds, defaults, ranges and option names: `./build/gutest --list`
- Sources: `--source card|flat|disc|white`, `--level V` for flat
- The transport: `--bpm N` (the harness hands the plugin an exact bar phase every frame)
- Resolume's clock: `--millis` (SetTime in milliseconds from ~499 million, the unit left to
  the plugin's vote, on a wall clock of the harness's own via `SetWallForTest`); default is
  seconds, declared, which never meets the vote
- Resolume's repeat draws: `--repeat N` draws every frame N times at one SetTime (default 1);
  verify.sh uses `--millis --repeat 3` against `--repeat 1` with `--out`
- The exact GLSL the plugin compiles: `./build/gutest --dump-shaders DIR`
- Footage through the real shaders -- **`--pipe`**, raw RGBA frames in, raw RGBA frames
  out, `--size WxH`, `--fps N`, an optional `--script` of `frame Parameter Name value`
  cues (interpolated); the source pipes `--frames` frames with no input. A cue naming no
  parameter is refused with exit 2, a partial frame ends the stream cleanly, a failed
  render or a closed stdout exits 1:
  `ffmpeg -i in.mov -vf fps=60 -f rawvideo -pix_fmt rgba - | ./build/gutest --pipe --size 1920x1080 | ffmpeg …`
- Apple's software renderer instead of the GPU: `--software` (what a GPU-less CI runner
  has; slow: several minutes a check)
- Diagnostics from inside a check: `GU_DEBUG=1 ./build/gutest --perfs`

## Verify
- Everything: `tools/verify.sh` (fresh universal build + glslc + reserved words + the
  browser demo's checks + every check at 320x180 AND 1280x720, 13 a size (10 before
  v0.1.1) + --pipe + the repeats step + the sweep + the bench + both bundles and oxbow +
  the Arena presets; a few minutes, most of it the build and the crosscheck). It prints 62
  ok lines before the Arena presets step (52 before v0.1.1), 63 with it
- The repeats step: four cases (the effect's moving strip and drifting cell with the
  shutter open, the source on a strip and in Cell) on `--millis`, 40 frames at 320x180,
  `--repeat 3` must be byte for byte `--repeat 1`
- Holes where the standards put them, every format: `./build/gutest --perfs`
- Pictures and frame lines: `./build/gutest --aperture`
- The squeeze, from a disc's moments: `./build/gutest --squeeze`
- Frames keep their pictures: `./build/gutest --held`
- The countdown, frame by frame, and on the bar: `./build/gutest --leader`
- A flash is one film frame: `./build/gutest --flash`
- The optical track is the sound at the film's speed: `./build/gutest --track`
- Film opaque, the rest as the controls say; the effect's output premultiplied and the
  source's straight (composited over black and white against Black/Light renders):
  `./build/gutest --alpha`
- Held frames survive a resize: `./build/gutest --resize`
- Resolume's clock: `./build/gutest --clock` (the hand-over steps 0.4 frames like every
  other frame, the countdown right from frame 0, three draws an instant = one, a stopped
  clock holds 8 repeats then runs on the wall; all on `--millis`'s clock)
- The host's GL state back as it was, both plugins, default and dirty host, through InitGL,
  five draws with a resize and DeInitGL: `./build/gutest --glstate`
- The first constructor takes microseconds and makes no log folder; the log comes at the
  first InitGL, through a path with a quote: `./build/gutest --construct`. **Run it on its
  own**: it must time the process's first `GaugePlugin`
- The checks can fail: `./build/gutest --negative` (still ten); one perturbation verbosely:
  `./build/gutest --perturb BITS --perfs` (bits in `Gauge.h`). The v0.1.1 checks have no
  Perturb bit: each fails on v0.1.0's code (AGENTS.md, the negative controls)
- Every check takes `--size WxH`; CI runs them at 320x180
- No dead controls in either plugin: `python3 tools/sweep.py` (`--size`, `--jobs`);
  `--no-context` sweeps on the defaults alone, which is the list of what needs context
- Render cost: `./build/gutest --bench` (best of three; the GPU here is shared)
- What a host sees: `~/Projects/resolume/oxbow/build/oxbow probe "build-universal/Gauge Leader.bundle"`
- The Arena presets are current: verify.sh's "Arena presets" step runs the kit's
  `arena_presets.py build . --check` (kit path overridable with `ARENA_PRESETS_KIT`;
  skipped loudly without the backend checkout)

## Arena presets
- Six per plugin, all Arena-only (there is no Preset control). SW Gauge
  (`presets/arena/Video Effects/SW Gauge/`): Scope Print, Contact Strip, Home Movie, Light
  Box, Newsreel, Running Reel. SW Gauge Leader (`presets/arena/Sources/SW Gauge Leader/`):
  Academy Leader, Scope Leader, Full-Screen Count, Beat Leader, Leader Strip, Super 8
  Leader. Ledger `GU01` (`arena_presets_embed(gauge_core … GU01)`: both bundles carry all
  twelve).
- **`presets/arena.json` is hand-written.** Edit it, then
  `python3 ~/Projects/infrastructure/stoatworks-backend/resolume-presets/arena_presets.py build <worktree>`
  for `presets/arena/**.xml`, compiled in by `cmake/ArenaPresets.cmake`. Commit both: the
  build only embeds the XML. Choices are by option NAME, looked up in
  `presets/arena-schema.json`.
- `keep`: Start On, Auto Flash (both), Loop, After (the Leader), Track Level, Audio, Mix,
  Opacity (the effect). Pop Frame is Number in every preset and Auto Flash is never
  switched on (it strobes): keep it that way. The buttons and the About block are never
  carried. A preset with a different Format forgets the held frames, as Format does.
- `presets/arena-schema.json` is `arena_presets.py harvest <worktree>` against a running
  Arena; redo it when a control changes. `check` and `shots` need Arena restarted on the
  new build.
- `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are vendored by the kit's
  `sync.sh`; edit the master. The constructor calls `installBundled`, which writes only
  inside Arena/Avenue, once per process, and never deletes: keep preset names stable once
  shipped. The demo links `demo/wasm/arena_presets_stub.cpp` instead.

## Browser demo (`demo/`, gauge-demo.stoatworks-labs.com)
- The plugin's own C++ compiled to WebAssembly, not a port, less the two registrations and
  `source/ArenaPresets.cpp` (`demo/wasm/arena_presets_stub.cpp` stands in; check_shaders.py
  leaves it out of the manifest). After ANY change under
  `source/`: `demo/tools/build-wasm.sh` (needs `em++`), then
  `python3 demo/tools/check_shaders.py --write` if Shaders.cpp changed; commit
  `demo/gauge-core.{js,wasm}`, `demo/shaders.js` and `demo/wasm/inputs.sha256`.
- The demo's copies: `python3 demo/tools/check_shaders.py` (verify.sh runs it).
- The page against gutest: `node demo/tools/crosscheck/crosscheck.mjs --gutest build/gutest`
  (`--negative` must report every broken model caught; `--out DIR` writes page | gutest |
  diff PNGs; `--gl swiftshader` for a second rasteriser).
- Never edit `demo/vendor/` (the backend's kit) or `demo/shaders.js` / the `.wasm` by hand.
- Deployed by `.github/workflows/deploy.yml` on a push to main (a Worker ROUTE plus the
  proxied AAAA `gauge-demo` record; see `wrangler.toml`). Verify by content:
  `curl -s 'https://gauge-demo.stoatworks-labs.com/?cb=1' | grep -o '<title>[^<]*'`.

## Notes
- **The strip is numbers in film millimetres.** `Strip.cpp` holds every format; x runs
  across from the reference (guided) edge, y along toward the tail from the top of a
  frame. Nothing in the shader is placed at a screen position.
- **The harness keeps its own table of the published standards** (`geometry.inc`),
  separate from `Strip.cpp` on purpose: a transcription error must fail, not be measured
  back faithfully.
- **Measure a box-filtered edge from its end pixels, never by a coverage-weighted mean of
  pixel centres** (`extentOf`): the mean puts a partly covered pixel's ink at its centre.
- **The camera** (`Camera.cpp`) maps an output pixel to film mm with a 64-bit base frame
  kept on the CPU; the shader only sees small film coordinates. Strip turns the Cell view,
  never reflects it.
- **Pictures across a frame line add, they don't mix in turn**: two frames never overlap.
- **The gate's frame in Cell is live**, every frame above it held. On a strip a frame is
  exposed when it first comes into view. The held ring is a texture array; a resize
  carries every held frame across by its index.
- **No absolute time in GLSL.** The film clock, phases and the transport are double on the
  CPU; the shader gets relative frame numbers and phases reduced mod 2π.
- **Repeat draws:** Resolume draws every instant 2+ times at one SetTime. In
  `stepSeconds` a step under `kRepeatSeconds` (0.0005; raw units until the unit is known)
  is a repeat for up to `kMaxRepeats` (8) in a row; more is a stopped clock. A repeat
  advances nothing and captures nothing, **but keeps the last counted draw's step
  (`exposureSeconds`) for the shutter blur**: its own step is 0 and loses the blur.
- **The hand-over steps by the wall's own delta.** On the frame the vote settles (or any
  frame moving between the wall and the host's clock) the step is the computer clock's,
  never one measured across the two clocks: their difference is two unrelated origins,
  clamped to 0.25 s, six film frames.
- **The harness's declared clock never meets the vote.** Anything about the vote, the
  hand-over or repeats needs `--millis` (or `--clock`).
- **The effect's output is premultiplied, the Leader's straight**: the composite
  un-premultiplies at its end when `IsEffect == 0`, as Resolume reads a source. The demo
  page premultiplies the Leader again for its canvas.
- **`HostGLState` (`GLState.h`)** wraps InitGL, ProcessOpenGL and DeInitGL: the host's
  state saved on entry and restored on every return (viewport, clear colour, colour mask,
  blend/depth/scissor/cull and the blend function and equation, program, VAO, array and
  unpack buffers, both framebuffers, unpack alignment, the active unit, 2D and array
  textures on units 0-6), and blend, depth, scissor and cull off, colour writes on, no
  unpack buffer, for the passes. **More than two nested `ffglex::Scoped*` texture bindings
  don't unwind**, so the composite binds its seven units by hand inside it; a new unit
  means raising `kUnits`. `--glstate` dirties all of it first.
- **Never call `diag::init` from the constructor** (it writes the build line): InitGL
  calls it, and the folder is made by mkdir(2), never a shell. Outside Resolume the
  constructor touches no disk; inside Arena/Avenue the first one runs the preset installer
  (`installBundled`), whose logger `presetLog` calls `diag::init` itself.
- `Perturb` bits are test hooks, always 0 in the plugins.
- Parameter names must be unique -- `--set` and the sweep find them by name.
- `SetParamInfo` clamps a STANDARD default into 0..1 before `SetParamRange`, so every
  slider is 0..1 and `Controls.cpp` holds the units, with inverses. Options by index.
- Override `SetTextParameter` to return FF_SUCCESS for the About block, or no host can
  instantiate the plugin.
- `gauge_core` is an OBJECT library, not STATIC; `EffectPlugin.cpp` and `SourcePlugin.cpp`
  each sit in their own MODULE target, or both plugins register into both bundles.
- `FFGLScopedFBOBinding.h` is not in the umbrella header; include `<ffglex/FFGLScopedFBOBinding.h>`.
- macOS build must be universal. Verify with `lipo`, never the build log.
- **Generated, do not edit here:** `source/StoatworksAbout.h` (stoatworks-backend's
  `sync-about.py`, from the website's `projects.json`: User guide, Project page, Source on
  GitHub, Support the work); `ATTRIBUTIONS.md`, `.github/FUNDING.yml` and the issue forms
  (the backend's sync scripts, once the repo is public); the README's downloads block
  (`gen-downloads.py`, after the tag).
- `docs/USER-GUIDE.md` is the user guide, published at
  `stoatworks-labs.com/software/gauge/guide/`. Keep it in step with the controls and the
  presets.
- Public at https://github.com/stoatworks-labs/gauge, released v0.1.0 (2026-10-14);
  v0.1.1 next (the Arena presets and the host fixes).

## Not done yet
- **In Resolume on macOS, only driven through REST**: v0.1.1's two plugins loaded in Arena
  7.29, all twelve presets listed and recalled exactly (`arena_presets.py check`) and drawn
  as stills (`shots`), never checked moving. The v0.1.1 fixes are proven by the harness,
  not watched in Arena. `oxbow` loads both bundles.
- Windows: v0.1.0 gated in Arena 7.27.1 on win-lab (llvmpipe, no sound): 15 passed, audio skipped; effect 24 live,
  leader 20 live (17 in a second run), the rest inconclusive; plugin-bench
  `arena/expect/gauge.json`. v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 14 checks, and its one failure was controls that can't act on its single still picture (1 skipped).
- Seen on a test card and Resolume's demo clips through `--pipe`, never on camera footage.
- No OpenFX port, no Preset control (the twelve presets are Arena-only). The browser demo
  has no audio and a simulated tempo (AGENTS.md, "The browser demo").
- `.github/workflows/` are adapted and hadn't run before v0.1.0. They are for a PUBLIC repo
  only, which this now is (`github.com/stoatworks-labs/gauge`).

## Diagnostics

`source/Diag.{h,cpp}` -- log file only, no crash handler (this runs inside Resolume).
From v0.1.1 the folder and file are made at the first InitGL, and the constructor no longer
calls `diag::init` (inside Resolume the preset installer's line, logged from the first
constructor, may open the log earlier). A quote in the path no longer stops it.

    ~/Library/Logs/gauge/gauge.YYYY-MM-DD.log        (macOS)
    %LOCALAPPDATA%\gauge\logs\gauge.YYYY-MM-DD.log   (Windows)

`GAUGE_LOG_DIR` overrides the folder.
