# gauge

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. Every claim below is measured:
> an offline harness drives the real plugin classes in a headless GL context and reads
> each one back out of the picture. Every format's holes, pictures and frame
> lines come back at the published dimensions to within float, a round disc through a 2×
> squeeze comes back half as wide as it is tall, every frame of a moving strip keeps the
> picture it was exposed with, the countdown runs frame for frame to the picture at
> exactly eight seconds (or eight beats, on the bar), and the optical track is the sound at
> the film's speed. Ten negative controls prove the checks can fail. In Resolume on macOS
> it's only been driven through Arena's REST API: v0.1.1's two plugins load in Arena 7.29, and
> their twelve presets are listed, recalled exactly and drawn there as stills, never watched
> moving. [oxbow](https://github.com/stoatworks-labs/oxbow), a real FFGL host that isn't
> Resolume, loads both bundles on macOS too.
> On Windows, v0.1.0's two plugins load, register and render in Resolume Arena 7.27.1 on a
> machine with software rendering and no GPU or sound device, every control is as declared,
> and every control that can act without sound changed the picture there but two of the
> leader's, which were too close to call. v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 14 checks, and its one failure was controls that can't act on its single still picture (1 skipped).
> The full rundown is under [Status](#status), and every control is in the
> [user guide](docs/USER-GUIDE.md).

The film strip itself, as two FFGL plugins for [Resolume](https://resolume.com) Arena and
Avenue: **SW Gauge**, an effect that prints your clip onto 35 mm, 16 mm or Super 8, and
**SW Gauge Leader**, a source that runs the countdown.

![A strip of 35 mm film running diagonally across a kaleidoscopic clip, each frame of the strip holding a moment of the same clip a little further in the past, two of them flashing orange where the clip did a second ago](docs/hero.png)

<sub>Strip mode over Resolume's bundled `IntoTheGlow_02`, Surround set to Clip: the clip
full screen, and a strip of its own recent past running across it. Rendered by `gutest
--pipe`, the offline harness, not captured from Resolume.</sub>

<!-- downloads:start -->

## Download

**[v0.1.1](https://github.com/stoatworks-labs/gauge/releases/tag/v0.1.1)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`gauge-0.1.1-macos-universal.dmg`](https://github.com/stoatworks-labs/gauge/releases/download/v0.1.1/gauge-0.1.1-macos-universal.dmg) | 645 KB |
| Universal (Apple Silicon + Intel) · .zip archive | [`gauge-macos-universal.zip`](https://github.com/stoatworks-labs/gauge/releases/latest/download/gauge-macos-universal.zip) | 567 KB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`gauge-0.1.1-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/gauge/releases/download/v0.1.1/gauge-0.1.1-windows-x86_64-setup.exe) | 300 KB |
| x64 · .zip archive | [`gauge-windows-x86_64.zip`](https://github.com/stoatworks-labs/gauge/releases/latest/download/gauge-windows-x86_64.zip) | 335 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/gauge/releases](https://github.com/stoatworks-labs/gauge/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## The one idea

A film strip is a standard.

Every gauge's perforations, pitch, apertures and soundtrack areas are published, in
inches mostly, by people who cared a great deal about thousandths of them. So the strip
here is built in film millimetres from those numbers, a camera looks at it, and each frame
on it is exposed once and keeps that picture as it travels. There's no grain, no gate
weave and no faded dye; [rebate](https://github.com/stoatworks-labs/rebate) does the
emulsion and [gate](https://github.com/stoatworks-labs/gate) does the projector, and gauge
sits happily in front of either.

## What falls out

None of these is drawn at a place on the screen. Each is the strip doing what it does:

- **Perforations, frame lines and borders where the standards put them.** 35 mm's KS holes
  are 2.794 mm across and 1.981 along, four to a frame on a 4.75 mm pitch, with the frame
  line midway between two of them. 16 mm's frame line runs through its hole. Super 8's
  one small hole, 0.914 mm across and 1.143 along, sits beside the middle of its frame.
- **The frame line is what the aperture leaves.** Academy's thick black bar (3 mm) and
  Scope's hairline (0.4 mm) are the same subtraction, the camera aperture's height from the
  frame pitch. Super 8's comes to 0.014 mm, which is to say the frames very nearly touch.
- **The anamorphic squeeze.** The picture is exposed through a 2× lens on Scope (or 1.33×,
  1.5× or 2× on anything else), so a round face is a tall thin one on the print. The
  leader on a Scope print is squeezed too.
- **A moving strip is a contact strip of the clip's past.** A frame is exposed when it
  comes into view and keeps that picture all the way across, so whatever the clip did half
  a second ago is still going past.
- **The frame above the gate is the one before.** In Cell mode the gate's frame shows the
  clip as it is now; the sliver of the frame above it is the last picture before the
  pull-down.
- **The optical track is the sound.** The variable-area track wiggles with the music
  coming in on the Audio input, drawn at the film's speed, so a high note is a finer
  ripple than a low one. Scope prints carry the lot: the stereo analogue track, DTS time
  code beside it, Dolby Digital blocks between the holes and SDDS down both edges, all as
  data without a logo in sight.
- **The countdown is film too.** PICTURE START, then 8 to 3 a second apart with the sweep
  going round, the C C F F control frames on the four, the 2 for a single frame with its
  pop on the soundtrack, black, and the picture at exactly eight seconds. At Rate Beat a
  count is a beat, and Start On Bar puts the picture on a downbeat two bars later. On a
  moving strip the leader goes past as a row of numbered frames.
- **A sync flash is one fully exposed frame.** One film frame long, wherever it lands, on a
  press, a beat or a bar.

![The SMPTE-style countdown on a 35 mm print: a grey frame with two white rings, a crosshair, a large black 4, the sweep a sixth of the way round, and the letters C C F F in the corners; holes and the soundtrack either side](docs/leader.png)

<sub>`SW Gauge Leader` on the 4, the control frames' C C F F in the corners.</sub>

![A 35 mm Scope print with two dancing figures squeezed tall and thin by the 2× anamorphic squeeze, the stereo optical track wiggling down the left beside the DTS dashes, Dolby Digital blocks between the left-hand holes and the SDDS pattern down both edges](docs/scope.png)

<sub>35 mm Scope over Resolume's `Galactucity_21`, a few tones on the Audio input: the
squeeze, and all four soundtracks.</sub>

### The honest limit

The geometry is published (I've checked it against a second table of the standards'
own figures, see Status) except where I couldn't find a drawing: the DTS, Dolby Digital
and SDDS placements and the 16 mm optical track are put by eye in the space the standards
leave for them. The countdown is after the SMPTE Universal Leader, but the greys, the line
weights and the typeface are mine, and the numerals are a stroked face rather than the
original's Futura. A real 35 mm print carries its sound about 21 frames ahead of the
picture; this one prints it level, because the clip's next second hasn't happened yet.
And the FFT input's 64 bins are assumed to run evenly from 0 to 22 kHz, which nobody has
measured; it only sets how finely the track wiggles.

## Controls

**SW Gauge** (effect)

| Group | |
| --- | --- |
| **Film** | Format (35 mm Academy, 35 mm Scope, 35 mm Full, 35 mm Still, 16 mm, 16 mm Sound, Super 16, Super 8), Stock (Colour Print, B&W Print, Clear Base), Squeeze (Format, None, 1.33x, 1.5x, 2x), Fit (Crop, Letterbox, Stretch), Edge Print, Soundtracks, Track Level, Audio. |
| **View** | Mode (Cell, Strip). Cell: Framing, Rack, Drift. Strip: Size, Angle, Position, Travel. Shutter (motion blur). |
| **Frames** | Rate (24, 25, 18 or 16 fps, or Beat), Frames (Held, Live). |
| **Leader** | Roll Leader, Start On (Press, Beat, Bar), Pop Frame (Number, Flash), Flash, Auto Flash (Off, Beat, Bar). |
| **Surround** | Holes (Light, Clear, Black), Surround (Clear, Black, Light, Clip), Mix. |

**SW Gauge Leader** (source) has the same Film, View, Rate and Surround controls, less
Fit, Audio, Track Level, Frames, Mix and the Clip surround (a leader has no clip, and no
programme sound to put on the track, just its pop). Its Leader group adds **Loop**, on by
default, and **After** (Black or Clear) for what follows a leader that doesn't loop.

The defaults are a 35 mm Academy release print, one frame filling the output with its
holes and track either side, at 24 fps, the clip held frame by frame. Mode Strip gives a
strip 30% of the output high running at two frames a second. Clear holes and a Clear
surround let whatever's on the layers below show through the film. The
[user guide](docs/USER-GUIDE.md) has every control with its range and default.

> **Photosensitivity.** Auto Flash on Beat flashes a whole frame white once a beat:
> 2 Hz at 120 bpm, and 3 Hz from 180 bpm up, where it enters the 3–30 Hz band broadcast
> flash guidelines restrict. Use it with care. No preset switches it on.

## Presets in Resolume's preset menu

From v0.1.1, Resolume's own preset menu (the dropdown at the top of the panel) has six
presets for SW Gauge and six for SW Gauge Leader. Gauge has no Preset control, so all twelve
are Arena-only. Each sets Format, Stock, Squeeze, Fit, Edge Print and Soundtracks, every
View control, Rate and Frames, Pop Frame, Holes and Surround (the Leader has no Fit or
Frames).

**SW Gauge** (under Video Effects):

- **Scope Print**: 35 mm Scope on Colour Print, in Cell framed a little wider than the
  default (Framing 0.85), 24 fps, Light holes on a Black surround: the 2× squeeze and all
  four soundtracks.
- **Contact Strip**: 35 mm Academy on Colour Print, a Strip 30% of the output high tilted
  15° anticlockwise and running at two frames a second, 24 fps, Clear holes over the Clip
  surround: the clip full screen with a strip of its own recent past across it.
- **Home Movie**: Super 8 on Colour Print, no edge print or soundtrack, in Cell at the
  film's whole width (Framing 1) with the frame line rolling through at a quarter of a frame
  a second, 18 fps, Light holes on Black.
- **Light Box**: the 35 mm still roll on Clear Base, a Strip half the output high, level,
  creeping at half a frame a second with a 90° shutter, 24 fps, Light holes on a Light
  surround: a roll of stills on a light box.
- **Newsreel**: 16 mm Sound on B&W Print, in Cell at the default framing, 24 fps, Light
  holes on Black, with its optical track down the far edge.
- **Running Reel**: Super 16 on Colour Print, a Strip 35% high stood upright (+90°) and
  running at six frames a second with the shutter wide open (360°), 24 fps, Clear holes on a
  Clear surround: running film over the layers below.

**SW Gauge Leader** (under Sources):

- **Academy Leader**: the defaults, 35 mm Academy on Colour Print in Cell at 24 fps with
  Light holes, on a Black surround rather than Clear.
- **Scope Leader**: 35 mm Scope on Colour Print, in Cell at Framing 0.85, 24 fps, Light
  holes on Black: the countdown squeezed 2×.
- **Full-Screen Count**: 35 mm Full on B&W Print, no edge print or soundtrack, in Cell with
  the picture filling the output (Framing 0), 24 fps, Light holes on Black: the countdown
  alone, in black and white.
- **Beat Leader**: Academy Leader at Rate Beat, Light holes on Black: a count a beat of
  Resolume's tempo, and (looping) PICTURE START every other bar.
- **Leader Strip**: 16 mm on Colour Print, a Strip 35% high, level, running at three frames
  a second, 24 fps, Clear holes on a Clear surround: the countdown going past as a row of
  numbered frames over the layers below.
- **Super 8 Leader**: Super 8 on Colour Print, no edge print or soundtrack, in Cell at the
  film's whole width with the frame line rolling at a quarter of a frame a second, 18 fps,
  Light holes on Black: Home Movie's look, and a countdown of about 10.7 seconds.

`presets/arena.json` has the exact names and values; the [user guide](docs/USER-GUIDE.md)
says what each control does.

They leave the cue and show logic alone: Start On, Auto Flash, and on the Leader Loop and
After. On the effect they also leave Track Level, the Audio routing, Mix and Arena's own
Opacity. Pop Frame stays on Number in every preset, and no preset switches Auto Flash on:
Auto Flash strobes a whole frame white on the beat or the bar, a photosensitivity risk,
which is why no preset touches it. Roll Leader and Flash are buttons, which a preset never
presses. Changing Format forgets every held frame, so picking a preset with a different
Format from the one you're on starts the held frames again.

There's nothing to install: the first time Arena or Avenue loads Gauge, it writes them into
`Documents/Resolume Arena/Presets/Video Effects/SW Gauge/` and
`Documents/Resolume Arena/Presets/Sources/SW Gauge Leader/` (Avenue's own folders in
Avenue) before Resolume reads those folders. Loaded anywhere but Resolume, it writes
nothing. Gauge only replaces a preset it wrote and you haven't changed: edit one and yours
stays, delete one and it stays gone. Delete the `SW Gauge` or `SW Gauge Leader` folder to
get its presets back, or set `STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

## Status

**v0.1.1, and still early days.** v0.1.0 came out on 14 October 2026. User guide:
[stoatworks-labs.com/software/gauge/guide](https://stoatworks-labs.com/software/gauge/guide/).
v0.1.1 adds the presets above, and:

- When Resolume draws the same moment more than once (for its preview, its output and its
  thumbnails), the film, the leader's countdown and the held frames no longer creep ahead,
  and the second and later draws keep their motion blur.
- When the plugin moves from the computer's clock onto Resolume's, a few frames after it
  starts, the film no longer jumps about six frames, and the leader's first count is no
  longer a quarter of a second short.
- SW Gauge Leader hands Resolume straight alpha, which is what Resolume expects from a
  source, so clear holes, a Clear surround and After Clear are no longer darkened at their
  edges.
- Gauge puts all of Resolume's OpenGL state back after it draws, so it can't disturb other
  effects, and a host that leaves blending or clipping switched on can't change its
  picture.
- Both plugins load almost instantly (the effect took about 3 ms) and no longer run a shell
  command. The log folder is made the first time the plugin starts up its graphics, and a
  log path with an apostrophe in it works.

**macOS, v0.1.1 in Resolume Arena 7.29**: Resolume has only driven it through its REST API.
Both plugins load, and every one of the twelve presets is listed under SW Gauge or SW Gauge
Leader and recalls exactly the values `presets/arena.json` asks for, read back through the
API. Each was drawn there as a still, the effect's over a test picture; none was watched
moving, so the strip's travel, the countdown and the fixes above are proven by the harness,
not in Resolume.

### Measured offline, on macOS

`tools/verify.sh` passes on this machine (M4 Max, macOS 26.4.1) against a fresh universal
Release build, with every check run at 320×180 and 1280×720 (and the geometry at 640×480
and 333×187 by hand). From v0.1.1 it also runs the checks of what a host does to a plugin
(Resolume's clock, its GL state, the constructor) at both sizes, draws four settings three
times an instant on Resolume's clock, and checks the Arena presets. What it establishes:

| check | result |
| --- | --- |
| `--perfs` | all eight formats: 35 mm holes 2.7940 × 1.9812 mm, 2.0100 from the edge, 4.7500 apart, four (eight on the still roll) to a 19.0000 (38.0000) mm frame; 16 mm 1.8290 × 1.2700, 0.9000, 7.6200, one to a frame; Super 8 0.9140 × 1.1430, 0.5100, 4.2340, one to a frame. Each against the model to a thousandth of a pixel, and against a separate table of the published figures to within 0.005 mm (the furthest is the edge distance, where the model rounds 0.079 in, 2.0066 mm, to 2.01). Every hole sits within 1.4e-7 of a pitch of where the frame line puts it |
| `--aperture` | every picture's width, height and centre exact to the same tolerance; frame lines 2.998 mm (Academy), 0.407 (Scope), 0.331 (Full), 2.000 (Still), 0.127 (16 mm), 0.210 (Super 16), 0.014 (Super 8) |
| `--squeeze` | a disc that's round as seen reads back on the film at 0.50002 wide against tall through Scope's 2×, and at 1/1.33, 1/1.5 and 1/2 on Academy, Super 16, Super 8 and the still roll, each inside a band derived from the blur |
| `--held` | every frame on a strip moving at 6 fps holds the input of the host frame on which it came into view; a picture moves 97.7842 px in a sixth of a second against 97.7841; in Cell the frame above the gate holds the last picture before its pull-down |
| `--leader` | 209 host frames at 24 Hz, none wrong: PICTURE START, each count's number read by template against the face's own digits, the sweep within 0.004 of k/24 of the circle, the 2 for one frame, black to frame 191, the clip at frame 192. At Rate Beat (125 bpm, Start On Bar) PICTURE START lands on the third bar and the clip on the fifth, to the frame |
| `--flash` | a press flashes exactly one film frame; at 60 Hz it is white on exactly the two host frames that film frame spans; Auto Flash Beat over four seconds whitens the same 21 host frames the beats predict |
| `--track` | one FFT bin at 0.25 is a sine of 0.25000 at 1.1333 cycles a millimetre (its frequency at 24 fps), residual 1.5e-6; silence is a band of constant width; the leader's 2 carries 1 kHz at 0.80001 and the frames either side are silent |
| `--alpha` | exactly 0 off the film and in a clear hole, exactly 1 on the rebate and in a picture of a half-transparent clip; the source's After Clear frames are cut out of the film. From v0.1.1, the part-covered pixels of a moving, blurred strip with clear holes, composited over black and over white, match the same strip drawn with Black and Light holes and surround to within 2.4e-7: the effect's alpha is premultiplied and the source's straight, as Resolume reads each (v0.1.0's source was up to 0.215 out) |
| `--resize` | a moving strip's held frames survive the raster doubling (the ring reallocated from 112×96 to 224×176 cells) with every frame unchanged |
| `--clock` | from v0.1.1, on Resolume's clock (SetTime in milliseconds from about 499 million, the unit left to the plugin's vote, a simulated wall clock): the vote settles on milliseconds at host frame 4, and every step of the film, the hand-over's included, is 0.4 frames (24 fps at 60 Hz) within 1.5e-9 (v0.1.0: 5.6 frames out); the leader shows the right countdown frame on all 60 host frames (v0.1.0: 4 of 60); each instant drawn three times, the wall moving 0.3 ms between draws, leaves the film, the strip and the last picture exactly as drawn once (v0.1.0: all 40 instants and 34,756 values differed); a host clock that never moves holds the strip through eight repeats and then runs it on the wall (v0.1.0: it crept 0.8 frames) |
| `--glstate` | from v0.1.1, both plugins through InitGL, five draws (a new raster at the fourth) and DeInitGL, on a default host and on a dirty one (other textures on units 0 to 7, its own program, vertex array and buffers, blend, scissor, depth test and culling on, alpha writes off): nothing left changed, and the dirty host's picture is the default host's (v0.1.0 left 27–28 bindings changed on the default host and 66–68 on the dirty one, whose picture differed) |
| `--construct` | from v0.1.1, each plugin's first constructor in the process takes microseconds (19 µs the effect, 7 the source; bound 1 ms; v0.1.0's effect 3,193 µs) and leaves a log folder with a quote in its path untouched; the first InitGL makes it, and the log is there (v0.1.0: no log at all) |
| repeats | from v0.1.1, on Resolume's clock at 320×180: a moving strip and a drifting cell with the shutter open on the effect, and the leader on a strip and in Cell, each drawn three times an instant for 40 frames, are the picture drawn once, byte for byte (v0.1.0: 3 of the 4 differed) |
| Arena presets | from v0.1.1, the preset XML compiled in is what `presets/arena.json` says (the preset kit's `build . --check`) |
| `--negative` | ten broken models (a hole turned through 90°, the 35 mm frame line through a hole, the picture centred on a sound print, the squeeze ignored, held frames re-exposed every frame, 25 frames to a count, a two-frame flash, the track at the wrong speed, opaque clear holes, a resize that forgets) each **fail** their check |
| mutation | one character of the shipped GLSL (the holes' repeat, `+ jh` to `- jh`) caught by `--perfs`, `--aperture` and `--alpha`, then reverted |
| `tools/sweep.py` | every control of both plugins but the Audio input (the host's FFT, which Track Level sweeps) measurably changes the picture: **50** of the 51 declared |
| shaders | all four compile through `glslc` as the plugin assembles them |
| the bundles | both universal, export `plugMain` and ad-hoc sign; `oxbow` sees `SW Gauge` / `GU01` / effect and `SW Gauge Leader` / `GU02` / source, and renders 120 frames through each |

Render cost, `gutest --bench`, best of three runs of 60 frames, `glFinish` both sides, on
a GPU shared with other work (v0.1.1's verify run):

| | defaults (Cell) | Strip at 24 fps, 360° shutter |
| --- | --- | --- |
| 1280×720 | 0.07 ms | 0.13 ms |
| 1920×1080 | 0.18 ms | 0.28 ms |
| 3840×2160 | 0.38 ms | 0.44 ms |

The GPU is shared, so read these as an order of magnitude: across v0.1.1's runs the 720p
defaults came out between 0.07 and 0.10 ms. Under a thirtieth of a 60 fps frame either way.
The held frames cost memory instead: up to 40 megapixels of RGBA8 for a strip full of large
frames.

### Not established

**In Resolume on macOS it's only been driven through Arena's REST API** (above): both
plugins load, and their presets list, recall and draw as stills. Nobody has watched it
moving in Arena's window. How the effect's 27 controls and the source's 24 present in
Arena's inspector, whether Resolume feeds the Audio input the way the harness does, and
what the host's beat info really does to Start On are untested, and the v0.1.1 fixes are
proven by the harness against what Arena is known to do, not watched in Arena. The other
host it's run in on a Mac is `oxbow`, for 120 frames through each bundle.

On Windows, v0.1.0's x64 build loads, registers and renders in Resolume Arena 7.27.1 on the
fleet's Windows machine, which has software rendering (Mesa llvmpipe), no GPU and no sound
device. It passed all 15 of the fleet's Arena checks that can run there (the audio one
is skipped): every control as declared,
by name, order, type, range and default; all 24 of the effect's controls that can act
without sound changed the picture there (seven of them with another control set first),
and so did 20 of the leader's 22 in one run and 17 in a second, the rest
too close to call against a countdown that never sits still (Edge Print and Shutter in
both runs); and Arena's log had nothing to complain about. The Audio
input and Track Level couldn't be tried without a sound card, and nobody has looked at its
panel there. v0.1.1 on Windows: Arena 7.27.1 on win-lab (Mesa llvmpipe) loaded both plugins with every control as declared and listed and recalled all 12 presets exactly; the gate passed 14 checks, and its one failure was controls that can't act on its single still picture (1 skipped).

The look has been seen on a test card and Resolume's bundled demo clips through `gutest
--pipe`, never on camera footage or a real film scan. There's a
[user guide](docs/USER-GUIDE.md) and a [browser demo](#browser-demo), but no OpenFX port
and no Preset control (the twelve presets live only in Resolume's own menu); neither was
needed for 0.1.0 or 0.1.1.

## Browser demo

**<https://gauge-demo.stoatworks-labs.com/>** runs the plugin itself, not a port of it:
`source/Gauge.cpp` and everything it calls (the strip, the camera, the held frames, the
leader's stroked face and the atlas it builds from it), with the FFGL SDK classes it uses,
compiled unmodified to WebAssembly by `demo/tools/build-wasm.sh` (emscripten) and drawing
with its own GLSL in WebGL2. Both plugins are on the one page, and its panel is read back
from their own declarations. The page is the host, and a thin one: its tempo is a BPM clock
it keeps itself (a Host BPM field, 120 to start with), handed over as Resolume hands over
its transport; there's no audio, so the optical track doesn't wiggle and Track Level has
nothing to do; the clock is the browser's; the clip is generated in the page (or your own
file, which stays in the page); one GL entry point, `glShaderSource`, is the page's, to
check the shader text is this repository's and port its version line; the preset installer,
which has no Resolume preset folder to write to there, is a stub; and since SW Gauge Leader
hands its host straight alpha, the page multiplies it out for its premultiplied canvas, as
Resolume does.

`demo/tools/crosscheck/` renders the same input frames through the page in headless
Chrome and through `gutest --pipe`, on the same clock, at eleven settings across both
plugins: 521 frames, every pixel within one 8-bit level on this Mac's GPU (ANGLE over
Metal), and within four on SwiftShader. A broken model switched on in the page's copy alone
is caught in every one. `tools/verify.sh` runs both, and fails if `demo/shaders.js` or any
input of the `.wasm` has drifted from `source/`. It's a demo, not the plugin: the
disclosure at the foot of the page lists what it leaves out.

## Build

Needs CMake 3.15+, a C++17 compiler and the FFGL SDK submodule.

```sh
git clone --recurse-submodules https://github.com/stoatworks-labs/gauge
cd gauge
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

The macOS bundles (`Gauge.bundle` and `Gauge Leader.bundle`) are universal. `cmake
--install build` copies both into `~/Documents/Resolume Arena/Extra Effects`; for
Avenue, pass `--prefix "$HOME/Documents/Resolume Avenue/Extra Effects"`. Windows needs
GLEW through vcpkg.

## Building and testing

```sh
tools/verify.sh                                   # everything, a few minutes with the demo's crosscheck
./build/gutest --list                             # the effect's parameters
./build/gutest --plugin source --list             # the source's
./build/gutest --perfs --size 320x180             # one check
./build/gutest --negative                         # every check can fail
./build/gutest --clock --glstate                  # Resolume's clock and repeats; the host's GL state
./build/gutest --construct                        # on its own: the first constructor in the process
python3 tools/sweep.py                            # no dead controls
./build/gutest --out frame.png --set "Format=35 mm Scope" --set "Mode=Strip"
./build/gutest --out frame.png --millis --repeat 3 --frames 40   # as Resolume clocks and draws it
ffmpeg -i clip.mov -vf fps=60 -f rawvideo -pix_fmt rgba - | ./build/gutest --pipe --size 1280x720 | ffplay -f rawvideo -pixel_format rgba -video_size 1280x720 -framerate 60 -
```

The presets in Resolume's menu are written by hand in `presets/arena.json`.
`arena_presets.py build .`, from the fleet's preset kit
(stoatworks-backend/resolume-presets), turns that into the XML under `presets/arena/`,
which is committed and compiled into the plugin, and `tools/verify.sh` checks it is
current.

`CLAUDE.md` is the command reference and `AGENTS.md` the reasoning: the strip, the traps,
and where every tolerance comes from.

## Licence

MIT, see [LICENSE](LICENSE). What it builds on is in [ATTRIBUTIONS.md](ATTRIBUTIONS.md).

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->
