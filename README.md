<h1 align="center">🎷 In The Pocket 🎹</h1>
<div align="center">
  A jazz-themed rhythm game with mechanics inspired by <em>Guitar Hero</em>.<br />
  Written in M68K Assembly and C for the Atari ST in high-resolution monochrome mode.<br />
  A semester-long project for <strong>Computing Machinery II (COMP 2659)</strong> at Mount Royal University.<br /><br />
  <strong>Authors:</strong> Peter Ursem, Logan Campbell &nbsp;|&nbsp; <strong>Instructor:</strong> Steve Kalmar &nbsp;|&nbsp; <strong>Term:</strong> Winter 2026<br /><br />
  Available online at <a href="https://pocket.ursem.ca/">pocket.ursem.ca</a> for desktop and mobile (Experimental)
</div>

---

![Game Screenshot](https://github.com/peterursem/InThePocket/blob/media/screenshots/Cover.png)

## Overview

**In the Pocket** follows Doug, a struggling jazz musician trying to make a name for himself in 1940s underground clubs. The player performs Doug’s songs by pressing the `A`, `S`, `D`, or `F` keys as scrolling musical notes reach the circular targets on the left side of the staff, depending on each note's pitch.

Every keypress triggers a percussion hit sound so the player actively plays along with the rhythm, while missing a note or pressing the wrong key triggers an out-of-key tone. Hitting notes on time increases the crowd's enjoyment meter and adds `10 × multiplier` points to the score, with every 10 consecutive hits increasing the score multiplier up to `x4`. Any mistimed or wrong note resets the multiplier to `x1` and lowers crowd enjoyment—if enjoyment drops to `0`, Doug is booed off stage and the level ends.

---

## Screenshots

<table>
  <tr>
    <td align="center"><img src="https://github.com/peterursem/InThePocket/blob/media/screenshots/Menu.png" alt="Main Menu"><sub>Main Menu</sub></td>
    <td align="center"><img src="https://github.com/peterursem/InThePocket/blob/media/screenshots/Credits.png" alt="Credits Screen"><sub>Credits Screen</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="https://github.com/peterursem/InThePocket/blob/media/screenshots/Game1.png" alt="Gameplay with x2 Multiplier"><sub>Gameplay (x2 Multiplier)</sub></td>
    <td align="center"><img src="https://github.com/peterursem/InThePocket/blob/media/screenshots/Game3.png" alt="Gameplay with x4 Max Multiplier"><sub>Gameplay (x4 Max Multiplier)</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="https://github.com/peterursem/InThePocket/blob/media/screenshots/Win.png" alt="Winning Screen"><sub>Win Screen</sub></td>
    <td align="center"><img src="https://github.com/peterursem/InThePocket/blob/media/screenshots/Loss.png" alt="Game Over Screen"><sub>Game Over Screen</sub></td>
  </tr>
</table>

---

## Gameplay & Rules

### Controls
* **Play Notes:** `A` (top track, pitch `3`), `S` (pitch `2`), `D` (pitch `1`), `F` (bottom track, pitch `0`)
* **Menu Navigation:** `A` / `Left Arrow` (`1 Player`), `D` / `Right Arrow` (`Exit`), or Mouse hover
* **Confirm / Start:** `Enter`, `Return`, `Space`, or Mouse click
* **Quit Song / Exit Game:** `Esc`

### Core Rules & Scoring
* **Note Timing:** Notes spawn at the right edge of the screen (`column 640`) and scroll left at `1 px/tick` (`70 px/s` tied to the Atari ST's `70 Hz` VBL clock), reaching the target column (`column 64`) after `568 ticks` (~8 seconds).
* **Hit Window:** A note registers as hit if the matching track key is pressed within `32 ticks` (~0.5 seconds) of the target.
* **Scoring & Multipliers:** Each hit awards `10 × multiplier` points. Hitting `10` consecutive notes increases the multiplier by `+1` up to a maximum of `x4`. Any missed note or wrong keypress resets the multiplier to `x1` and clears streak progress.
* **Crowd Enjoyment:** Starts at `32` (out of `64`). Each hit adds `+2` (capped at `64`), while each missed or wrong note subtracts `-5`.
* **Win / Loss Conditions:** Surviving to the end of the song displays the **You Win** screen (*"This cat can jam!"*); dropping to `0` enjoyment triggers **Game Over** (*"Doug was booed off stage"*). Both end screens display the final score for `3 seconds` (`210 VBLs`) before returning to the main menu.

### Typical Session Flow
1. Launch the game to view the main menu, select **1 Player**, and view the 3-second credits screen.
2. As the background track plays, notes scroll from right to left along the four-track staff toward the targets.
3. Press `A`, `S`, `D`, or `F` as each note reaches its target circle to build score, streak multiplier, and crowd enjoyment.
4. Reach the final note with enjoyment above `0` to win the stage, or lose early if the crowd boos Doug off stage.

---

## Game Objects & Architecture

| Object | C Struct / Data | Physical Properties & Rendering | Behaviour | Visuals |
|---|---|---|---|:---:|
| **Note** | `UINT32 time`<br />`UINT8 pitch`<br />`UINT8 duration`<br />`Note *neighbour`<br />`bool hit` | • `time`: VBL tick when note spawns at `col 640`<br />• `pitch` (`0–3`): Track bottom-to-top (`F, D, S, A`)<br />• `duration`: Whole, half, or quarter note head<br />• `neighbour`: Concurrent note at same `time`<br />• Position: `col = 640 - (game_clock - time)`<br />• Graphics: 32-bit BMP heads (`16 px` tall), `48 px` stems (`3 × head`) | Moves left at `1 px/tick` (`70 px/s`), reaching targets `568 ticks` (~8 s) after spawn. Marked hit and stops rendering if matched within a `32-tick` (~0.5 s) window. | ![Whole Note](https://github.com/peterursem/InThePocket/blob/media/assets/note_head_whole.bmp)<br />![Half Note](https://github.com/peterursem/InThePocket/blob/media/assets/note_head_half.bmp)<br />![Quarter Note](https://github.com/peterursem/InThePocket/blob/media/assets/note_head_black.bmp) |
| **Chart** | Static background (`N/A`) | • 5 horizontal lines forming 4 tracks across screen width<br />• Line thickness: `2 px`; track spacing: `16 px`<br />• Position: `rows 299–372` below stage artwork<br />• Never redrawn; only pixels between lines are cleared | Serves as the musical staff playfield, separating notes visually by pitch track. | ![Chart](https://github.com/peterursem/InThePocket/blob/media/screenshots/Chart.png) |
| **Targets** | `UINT8 Targets[TARGET_COUNT]` | • 4 circular targets at left end of each track (`col 64`)<br />• Size: `16 × 16 px` (matches note head size)<br />• State: Active (`1`) or inactive (`0`); renders filled for 1 frame on keypress | Lights up when `A`, `S`, `D`, or `F` is pressed and marks the hit zone for incoming notes. | ![Targets](https://github.com/peterursem/InThePocket/blob/media/screenshots/Targets.png) |
| **Enjoyment Meter**<br />*(Meter Object)* | `INT8 enjoyment`<br />`INT8 dirty` | • Integer `0–64` (starts at `32`)<br />• Size: `64 × 64 px` at top-right (`row 8, col 568`)<br />• Updates: `+2` per hit (max `64`), `-5` per miss/wrong note<br />• Uses `dirty` flag to redraw across both screen buffers | Fills the saxophone graphic from the bottom upward to represent crowd enjoyment. | ![Full Sax Meter](https://github.com/peterursem/InThePocket/blob/media/assets/sax_filled.bmp) ![Empty Sax Meter](https://github.com/peterursem/InThePocket/blob/media/assets/sax_empty.bmp) |
| **Score**<br />*(Meter Object)* | `UINT32 score`<br />`INT8 dirty_sco` | • Starts at `0`; up to 6 digits (`16 px` tall)<br />• Position: top-left (`row 8, col 8`)<br />• Updated to `+10 × multiplier` per hit. <br />• Uses `dirty_sco` flag to redraw across both screen buffers | Displays the player's current cumulative score. | ![Score and Multiplier](https://github.com/peterursem/InThePocket/blob/media/screenshots/Score.png) |
| **Multiplier Bar**<br />*(Meter Object)* | `INT8 multiplier`<br />`INT8 multi_progress`<br />`INT8 dirty` | • Multiplier `x1` to `x4` (starts at `x1`) at `row 8, col 104`<br />• 10 streak progress dots (`0–10`) at `row 24, col 8`<br />• `+1` dot per hit; at `10`, increments multiplier (up to `x4`) and resets dots; resets to `x1` on mistake <br />• Uses `dirty` flag to redraw across both screen buffers| Displays active score multiplier and fills one dot per consecutive hit toward the next tier. | *(Shown above)* |
| **Song**<br />*(Model Object)* | Note array (up to `512` notes)<br />`note_count`, `head`, `game_clock` | • Notes ordered chronologically by `time`<br />• `head`: First note not yet hit or missed<br />• `game_clock`: Increments `+1` per tick (`70 Hz`) | Feeds notes onto the staff as `game_clock` reaches each note's spawn `time`; triggers win screen once `head` passes the final note. | *Rendered via Note objects* |

---

## Event Architecture

### Asynchronous (Input) Events
| Event Name | Triggering Input | Description |
|---|---|---|
| **Key to pitch** | `A`, `S`, `D`, or `F` pressed during a song | Maps keyboard scancode to track pitch: `F = 0`, `D = 1`, `S = 2`, `A = 3` (bottom-to-top). Other keys are ignored. |
| **Key hit** | `A`, `S`, `D`, or `F` pressed during a song | Sets the corresponding slot in the 4-track input buffer (e.g., `[0\|0\|0\|0]` becomes `[1\|0\|0\|0]` when `F` is pressed) for the next clock tick and triggers the percussion sound effect. |
| **Quit song** | `Esc` pressed during a song | Sets the quit flag so the song terminates on the next tick and returns to the main menu. |
| **Menu select** | `A` / `Left`, `D` / `Right`, or mouse hover on main menu | Highlights either **1 Player** (`A`, `Left`) or **Exit** (`D`, `Right`) and flashes the active button. |
| **1 Player Game Start** | `Enter`, `Return`, `Space`, or click with **1 Player** selected | Displays the credits screen for 3 seconds, then renders the stage background and starts music and note scrolling. |
| **Exit** | `Enter`, `Return`, `Space`, or click with **Exit** selected (or `Esc` on menu) | Exits the application. |

### Synchronous (Timed) Events
| Event Name | Trigger Timing | Description |
|---|---|---|
| **`clock_tick`** | Every VBL (`70 Hz`) during a song | Advances `game_clock`. Used for note positions in render. |
| **Music step** | Every VBL (`70 Hz`) during a song | Advances the background music sequencer once the current note delay expires. |
| **Sound effect update** | Every VBL (`70 Hz`) during a song | Counts down active SFX duration, silences finished effects, and steps through the multiplier-up arpeggio notes. |
| **Render request** | Every VBL (`70 Hz`) on menu and in-game | Renders the next frame into the back buffer and swaps screen buffers (double buffering). |
| **Menu flash** | Every `18 VBLs` (~0.25 s) on main menu | Toggles the flash state of the currently selected menu button. |
| **Credits screen** | `210 VBLs` (`3 s`) after **1 Player** is selected | Displays game credits before transitioning into gameplay. |
| **End screen** | `210 VBLs` (`3 s`) after song ends | Displays the Win or Game Over screen with the final score before returning to the main menu. |
| **`Synch_init`** | Application startup | Binds the game model to synchronous VBL timer events. |

### Condition-Based (Cascaded) Events
| Event Name | Triggering Condition | Description |
|---|---|---|
| **Note played** | Input buffer matches a note's track within its `32-tick` hit window | Target lights up, note is flagged hit and hidden, score increases by `10 × multiplier`, enjoyment increases by `+2` (up to `64`), and multiplier progress increases by `+1`. |
| **Note played wrong** | Input buffer key has no note within the hit window on that track | Target lights up, miss SFX plays, enjoyment drops by `-5`, and multiplier resets to `x1`. |
| **Note missed** | A note exits the `32-tick` hit window without being hit | Miss SFX plays, enjoyment drops by `-5`, and multiplier resets to `x1`. |
| **Multiplier up** | `10` consecutive notes hit while multiplier is `< x4` | Increments multiplier by `+1` (up to `x4`), resets streak progress dots, and plays the multiplier arpeggio. |
| **Game over** | Crowd enjoyment meter reaches `0` | Stops music and displays the **Game Over** screen (*"Doug was booed off stage"*) for 3 seconds before returning to the main menu. |
| **Song won** | Final note in the song is hit or missed | Stops music and displays the **You Win** screen (*"This cat can jam!"*) for 3 seconds before returning to the main menu. |
| **Quit** | Quit flag is set (`Esc` pressed in-game) | Stops the song and returns to the main menu after 3 seconds. |

---

## Audio & Sound Effects

| Sound Effect | Description | Triggering Event |
|---|---|---|
| **Percussion** | Short noise burst emulating a drum hit | **Key hit** (`A`, `S`, `D`, or `F` pressed during a song) |
| **Miss** | Short off-key tone (cycles through 12 off-key notes) | **Note played wrong**, **Note missed** |
| **Multiplier up** | Rising `C–E–G–C` arpeggio | **Multiplier up** |
| **Background music** | *"Beware of Doug"* by the Cool Cats Combo | **1 Player Game Start** |

---

## Development Progress

- [x] **Checkpoint 1** — Game Specification *(October 9th)*
- [x] **Checkpoint 2** — Raster, Render, Model, and Event functions *(October 19th)*
- [x] **Checkpoint 3** — Animations, Clock, and Non-blocking input *(November 9th)*
- [x] **Checkpoint 4** — Sound *(November 25th)*
- [x] **Checkpoint 5** — Custom VBL and IKBD ISRs. Mouse input on menu screen. *(December 9th)*
- [x] **Bonus Checkpoint (Custom ROM)** - Custom ROM. Removing all TOS and C library dependencies including long multiplication and division. *(December 9th)*

### Additional & Stretch Features
* **External Song Loading:** Support for loading custom song charts from files.
* **Note Ligatures:** Connecting beams/flags on eighth notes and shorter subdivisions.
* **Animated Backgrounds:** Explored during development and removed to maintain steady 70 Hz frame pacing on Atari ST hardware.
