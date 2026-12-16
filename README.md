# Level Up: driver, semi-auto and autonomous code — Team 86000A

Driver-control, semi-autonomous and autonomous code for a **VEX IQ (2nd gen)** robot, team **86000A**, for the VEX IQ *Level Up* season.

The original competition code was written by Shen Qiang ("Mr. No-Rush"). It has been reorganized so students can read it and add automation one piece at a time.

## Code layout

The code is built in **layers**. Each layer only uses the layers below it:

```
MODES      which button does what           src/modes/, src/legacy/
ROUTINES   automation pieces                 src/routines/
ACTIONS    one mechanism, one job            src/subsystems/, src/screen.cpp
TUNING     numbers to adjust                 include/tuning.h
HARDWARE   motors, sensors, ports            src/config.cpp
```

- **Actions** do one thing with one mechanism: `drive::move()`, `arm::raiseToL4()`, `catapult::fire()`, `intake::start()`.
- **Routines** are jobs the robot does by itself, built from actions: `barShot()`, `returnToLoadZone()`. Small routines chain into bigger ones: `barTrip()` is those two in a row. See [How to add a routine](#how-to-add-a-routine).
- **Modes** connect buttons to actions and routines. Semi-Auto runs routines from buttons; later, Full Auto will run routines one after another.

Two sets of tools keep this simple:

- **Routine tools** ([include/automation.h](include/automation.h)): every routine returns a `Result` (`Done`, `Cancelled` or `TimedOut`), waits with `waitUntil(condition, timeoutMs)` or `waitFor(ms)` (both notice the driver cancelling; `waitUntil` also has a time limit), and takes over the wheels with a `DriveTakeover` (which gives them back automatically when the routine ends).
- **Button maps** ([include/controls.h](include/controls.h)): `onPress`, `whileHeld`, `onHold` and `tapOrHold` connect a button to an action in one line, so each mode's controls read like a table. See [src/modes/driver_modes.cpp](src/modes/driver_modes.cpp).

| Path | What it holds |
|---|---|
| [src/main.cpp](src/main.cpp) | Where the program starts: setup, mode menu, homing, then runs the mode |
| [include/tuning.h](include/tuning.h) | **Every number you might want to adjust**, with units and how to tune it |
| [src/config.cpp](src/config.cpp) / [include/config.h](include/config.h) | Motor and sensor names and ports |
| [src/subsystems/drive.cpp](src/subsystems/drive.cpp) | Driving: `move`, drive at a heading, for a distance or time, `turnTo`, joystick driving |
| [src/subsystems/catapult.cpp](src/subsystems/catapult.cpp) | Firing and cocking the catapult |
| [src/subsystems/arm.cpp](src/subsystems/arm.cpp) | Raising and lowering the arm |
| [src/subsystems/intake.cpp](src/subsystems/intake.cpp) | The intake / conveyor |
| [src/screen.cpp](src/screen.cpp) | The status screen on the brain |
| [src/routines/](src/routines/) | Automation pieces (listed in [include/routines.h](include/routines.h)): `bar_shot.cpp`, `momentum_shot.cpp`, `load_zone.cpp`, the L4 sequence in `l4_placement.cpp` (its recordings in `l4_paths.cpp`), and the shot readout in `shot_readout.cpp` |
| [src/modes/mode_menu.cpp](src/modes/mode_menu.cpp) | The startup menu where you pick a mode |
| [src/automation.cpp](src/automation.cpp) | Routine tools: `Result`, `waitUntil`, `DriveTakeover`, `cancelRequested` |
| [src/modes/driver_modes.cpp](src/modes/driver_modes.cpp) | Starter, Semi-Auto and Teach button maps |
| [src/modes/teach.cpp](src/modes/teach.cpp) | Teach Mode's recorder: records the driver's driving in segments and prints them |
| [src/routines/replay.cpp](src/routines/replay.cpp) / [include/recording.h](include/recording.h) | `replay()`: drives a recorded path again |
| [src/modes/controls.cpp](src/modes/controls.cpp) | Button helpers: `onPress`, `whileHeld`, `onHold`, `tapOrHold` |
| [src/legacy/legacy_automation.cpp](src/legacy/legacy_automation.cpp) | The original Automation Mode, kept working until Full Auto is rebuilt from routines |
| [include/vex.h](include/vex.h) | Include this at the top of every `.cpp` file: it includes everything else |
| `vex/`, `makefile` | VEXcode build system (normally left alone) |

Every `.cpp` and `.h` file starts with a comment saying what it is for, and every function says what it does.

## How to add a routine

A routine is one job the robot does by itself. [src/routines/bar_shot.cpp](src/routines/bar_shot.cpp) is the example to copy. Five steps:

**1. Write it** in a new file, `src/routines/my_routine.cpp`:

```cpp
// my_routine.cpp: what this routine does, step by step
#include "vex.h"

Result myRoutine() {
  // Safety checks first: if it can't start, say so
  if (!catapult::armIsClear()) {
    return Result::NotReady;
  }

  DriveTakeover takeover; // only if it drives: the joysticks pause until it ends

  // Step 1: start moving, then wait for a sensor (with a time limit)
  drive::move(50, 50);
  Result r = waitUntil([] { return frontDistance.objectDistance(mm) <= 200; },
                       3000);
  if (r != Result::Done) {
    return r; // cancelled or timed out: stop here
  }

  // Step 2: use actions
  arm::raiseToL4();

  return Result::Done;
}
```

The rules every routine follows:
- **Return a `Result`**: `Done`, `Cancelled`, `TimedOut` or `NotReady`.
- **Never wait without a time limit.** Use `waitUntil(condition, timeoutMs)` to wait for a sensor, or `waitFor(ms)` to wait a set time, not a bare `while` loop. Both notice the driver cancelling (left joystick pushed hard).
- **If it drives, start with `DriveTakeover takeover;`**. The wheels stop and the joysticks get control back when the routine ends, however it ends.
- **Use actions** (`drive::`, `arm::`, `catapult::`, `intake::`), not motors directly.

**2. List it** in [include/routines.h](include/routines.h): `Result myRoutine();` with a one-line comment.

**3. Put its numbers in** [include/tuning.h](include/tuning.h) (the `200` and `3000` above), with units and how to tune them.

**4. Give it a Semi-Auto button** in `semiAutoButtons()` in [src/modes/driver_modes.cpp](src/modes/driver_modes.cpp): `onPress(Controller.ButtonL3, myRoutine);`. `onPress` only accepts routines with no inputs; a routine that takes settings needs a small no-input routine that calls it (see `momentumTrip()`). Free inputs in Semi-Auto: the right joystick (Axis B / Axis D) and the Touch LED (L3 runs the L4 sequence).

**5. Build, test on the robot, commit.** Test cancelling it too.

### What's next: L4 automation

The plan is to build these as routines, each tested on its own Semi-Auto button first, then chained into Full Auto:

| Routine | Job |
|---|---|
| `placeOnL4()` | From a lined-up position, raise the arm and place the Bean Bag |
| `goToL4()` | Drive to the L4 placing position (distance sensors first; vision later) |
| `scoreInitialBag()` | `goToL4()` + `placeOnL4()` for the preloaded Bean Bag |
| `goToYellow()`, `pickUp()` | Find and collect a yellow Bean Bag |
| `collectAndScoreYellow()` | Chain the routines above for each yellow |

`goToL4()` hides *how* the robot finds the position, so the distance-sensor version can be swapped for a vision version later without changing the routines that use it.

### L4 placement, step by step (Semi-Auto L3)

The first version follows [notebook/l4-placement-plan-2026-12-15.md](notebook/l4-placement-plan-2026-12-15.md): place Y0, Y1 and Y2 on L4, one step per press of **L3** (click the left joystick). The drives are Teach Mode recordings, so the sequence grows as each one is taught. **Not yet tested on the robot.**

| Step | What it does | Recording it plays |
|---|---|---|
| 1 | Start box → Y0 drop spot. Replays the recording (`l4Y0ByMoves = true` in `tuning.h` drives it as moves instead, once their numbers match this route) | `startToY0Drop` (taught 15 Dec, second try) |
| 2 | Drop Y0: conveyor off, arm to the top, pause, arm down | |
| 3 | To the Y1 approach point, conveyor on, in to Y1 | `y0DropToY1Approach`, `y1ApproachToY1` |
| 4 | Y1 → Y1 drop spot | `y1ToY1Drop` |
| 5 | Drop Y1 | |
| 6 | To the Y2 approach point, conveyor on, in to Y2 | `y1DropToY2Approach`, `y2ApproachToY2` |
| 7 | Y2 → Y2 drop spot | `y2ToY2Drop` |
| 8 | Drop Y2, arm to the firing height | |
| 9 | Y2 drop spot → Load Zone | `y2DropToLoadZone` |

- **L3 tap** runs the next step. If it finishes, the brain beeps high and moves on; if it's cancelled, blocked or not taught yet, it stays on that step. **L3 hold 1 s** goes back to step 1.
- The status screen's bottom row shows the next step (`L4 next | 3 of 9`). The terminal prints `l4,step,3,done` (or `cancelled`, `blocked`, `not ready`) after each one, and `l4: y1ToY1Drop is not taught yet` for a missing recording.
- Each step starts where the one before it really ended, so run them in order without moving the robot in between.

**Adding a recording:** teach it in Teach Mode, print it with the Touch LED, and paste it into [src/routines/l4_paths.cpp](src/routines/l4_paths.cpp) in place of that path's empty line. Then rename `segment1` to the path's name (instructions at the top of that file), download, and try the step. The code for the steps is in [src/routines/l4_placement.cpp](src/routines/l4_placement.cpp); the pause at the top of the arm is `l4DropPauseMs` in `tuning.h`.

## Building and downloading

1. Install VS Code with the **VEX Robotics** extension.
2. Open this folder. The extension reads [.vscode/vex_project_settings.json](.vscode/vex_project_settings.json): platform **IQ2**, language C++, project name `86000A-v3`.
3. Connect the **brain** over USB (more reliable than going through the controller), then use **Build** / **Download** in the VEX extension. The program goes to **slot 1**.

Build output goes to `build/`, which git ignores. If the robot seems to run old code, run **Clean**, then Build and Download again.

**Known-good versions** are marked with git tags. `competition-1` is the code used at the first competition (it downloads to slot 2 as `simple-86000A`, so it can sit on the brain next to this version).

## Hardware configuration

Defined in [src/config.cpp](src/config.cpp):

| Device | Name in code | Port | Reversed |
|---|---|---|---|
| Touch LED | `touchLED` | 2 | — |
| Arm | `armMotor` | 3 | no |
| Back distance sensor (faces the bar) | `backDistance` | 4 | — |
| Front distance sensor (faces the Load Zone) | `frontDistance` | 5 | — |
| Intake / conveyor | `intakeMotor` | 6 | no |
| Left drive motor | `leftDrive` | 7 | yes |
| Catapult motor (left) | `catapultLeft` | 8 | no |
| Right drive motor | `rightDrive` | 10 | no |
| Catapult motor (right) | `catapultRight` | 12 | yes |
| Catapult group | `catapultMotors` | `catapultLeft` + `catapultRight` | — |
| Inertial sensor | `BrainInertial` | built into the brain | — |

Ports 1, 9 and 11 are free.

Drivetrain: 2.5 in wheels, 1:2 motor-to-wheel gearing. Distances in the drive functions are in inches (`tuning::motorDegreesPerInch = 22.5`, tuned by hand).

## Starting up

When the program starts, the brain:

1. Sets the heading to 0. Inertial calibration is off, so keep the robot still and square at startup.
2. Shows a **mode menu**: pick **Starter**, **Semi-Auto**, **Automation** or **Teach** with the brain's arrow buttons (Left moves up, Right moves down) and confirm with Check. With no input for 3 seconds it starts in the highlighted mode (**Semi-Auto** unless you moved it).
3. Homes the mechanisms. The arm and catapult run until they stall (or for at most 2 seconds each, so a disconnected motor can't freeze startup), then the arm position is set to 0°.
4. Runs the chosen mode.

The brain screen shows the team number, the heading, both distance sensor readings (`Frontdis`, `Backdis`) and the mode. In Semi-Auto the last row shows `Mode | Semi`; in Automation Mode it shows the run-and-shoot distance. Teach Mode has its own page (see [Teach Mode](#teach-mode-record-a-drive-and-replay-it)).

## Controls

### Starter Mode

Simple driver controls with no automation.

| Input | Action |
|---|---|
| Joysticks | Arcade drive (Axis A forward/back, Axis C turn) |
| L Up | Conveyor on, forward |
| L Down (hold) | Conveyor in reverse; stops on release |
| R Up | Arm up to L4 (the top) and stay there |
| R Down (tap) | Arm all the way down |
| R Down (hold 0.5 s) | Arm to 270°, the safe height for firing (from above or below) |
| F Up | Fire, then re-cock. Only works when the arm is above 200°; otherwise the brain beeps |
| F Down or R3 (click the right joystick) | Cock the catapult |
| E Up or E Down (hold 0.5 s) | Stop all motors and end the program |

### Semi-Auto Mode

The same controls as Starter Mode, except:

- **E Up fires the catapult in place** (no driving), then re-cocks it. The arm must be above 200° or the brain beeps.
- **Only E Down** (hold 0.5 s) stops everything; E Up no longer does.
- **L3 (click the left joystick) runs the L4 placement sequence, one step per tap** (hold 1 s = back to step 1). See [L4 placement, step by step](#l4-placement-step-by-step-semi-auto-l3).
- **F Up runs one bar trip** ([src/routines/bar_shot.cpp](src/routines/bar_shot.cpp)): a bar shot, then the drive back to the Load Zone.

   1. **Fast:** reverses toward the bar until the back distance sensor reads `barSlowDownDis` (200 mm).
   2. **Slow:** creeps the last stretch until it is at the bar: the back sensor reads `barContactDis` (65 mm) or less, or the bar has stopped both wheels.
   3. **Press:** pushes lightly against the bar for `barSettleMs` (200 ms), so the robot is still and square.
   4. **Fires**, parked against the bar. The catapult starts re-cocking by itself.
   5. Drives forward until the front distance sensor reads `loadZoneDis` (back in the **Load Zone**), stops, and hands control back to the driver. The conveyor restarts and the catapult finishes cocking after that.

   Each step gives up after 3 s, and nothing fires unless the robot reached the bar.

**Why park at the bar?** A shot fired while the robot is moving lands in a different place when the robot's speed, position or angle is a little different. Against the bar, all three are the same every time. The bar shot's numbers are starting values and have **not been tested on the robot yet**.

Line the robot up along the wall before pressing F Up: the drive uses slightly uneven left/right speeds to stay pressed against the wall. The arm must be above 200°, or the brain beeps. The arm buttons pause during a trip, so the arm can't be lowered into the catapult's path mid-shot. Push the left joystick hard forward or back during a trip to cancel it and take back control.

**The momentum shot** (the earlier F Up: reverse and fire while still moving, at 470 mm from the bar) is still in the code as `momentumShot()` / `momentumTrip()` in [src/routines/momentum_shot.cpp](src/routines/momentum_shot.cpp), and was on **L3** in Semi-Auto so the two could be compared. L3 now runs the L4 sequence; to put the momentum trip back, see the comment in `semiAutoButtons()`. The shot readout says which kind each shot was. Its settings are a named preset in `tuning.h` (`momentumL3`); the old `fireDistances` list is commented out there.

### Shot readout (finding out why shots land differently)

Every bar shot and momentum shot records what the robot measured at the moment it fired:

| Shown | Meaning | If misses follow this number… |
|---|---|---|
| `#3 bar` | Shot number and which kind of shot it was (`bar` or `momentum`) | |
| `Trig 62 Fire 55` | Back sensor (mm). `Trig`: the reading that started the shot (bar shot: when it found the bar, before pressing on it; momentum shot: when it fired). `Fire`: the reading at the moment it fired. The terminal line also has `readingBefore`, the reading just before `Trig` | the robot fires from different spots. For a bar shot, `Fire` should be nearly the same every time; if not, make `barSettleMs` bigger |
| `L-2 R0` | Left and right wheel speeds (rpm). About 0 for a bar shot | the robot was still moving when it fired: make `barSettleMs` bigger |
| `Batt 86% 7.9V` | Battery charge | the battery is the cause: always practice and compete on a full battery |
| `Ck 1250 2.8s stre` | The cock this shot was **fired from**: how far the catapult pulled back (degrees), how long it took, and the first letters of why it stopped: `stil` = at the end stop (full), `stre` = reached `cockStretchPercent`, `part` = reached `cockPercent`, `shor` = couldn't reach its target (weak shot), `time` = timeout | the catapult or its rubber bands aren't behaving the same each time |
| `Head -84.5` | Heading (degrees) | the robot's angle against the wall varies (left/right misses) |

**Where to see it:**
- **Brain screen:** press the brain's **Right arrow** for the "Last shot" page, **Left arrow** to go back to the status page (Starter and Semi-Auto).
- **VEX terminal in VS Code:** one comma-separated line per shot (with a header line before the first shot), ready to paste into a spreadsheet. The brain must be connected to the computer; see [Building and downloading](#building-and-downloading).

**How to use it:** with a full battery, take 15–20 shots. After each one, write down the readout and where the bag landed (stayed on L3 / slid off the back / fell to L2 / short / long). Then look for the number that changes when the shot misses, and fix that first.

### Teach Mode (record a drive and replay it)

Teach Mode lets the robot copy the driver. You drive a path once; the robot remembers it and can drive it again. It is for practice and for building automation, **not for matches**. Nothing in it has been tested on the robot yet.

It drives exactly like Semi-Auto, except for two buttons:

| Input | Teach Mode | (Semi-Auto) |
|---|---|---|
| E Up tap | Start / stop recording | Fire |
| E Up hold 1 s | Delete the last segment (undo a bad take) | |
| F Down tap | Replay the last segment | Cock the catapult |
| F Down hold 1 s | Replay all segments in order | |
| Touch LED tap | Print the segments to the VEX terminal | |
| F Up | Bar trip, same as Semi-Auto | Bar trip |
| L Up / L Down, R Up / R Down, E Down hold, R3 | Same as Semi-Auto | |

There is no fire button in Teach Mode. R3 (click the right joystick) still cocks the catapult.

**Recording a segment**

1. Put the robot where the path starts and tap **E Up**. The Touch LED turns orange and the screen says `Drive to rec`.
2. Drive. Recording starts by itself when the wheels first move (`REC 3.2s`).
3. Stop, then tap **E Up** again. The LED turns green. The still part at the end is cut off, and what is left is a **segment**.

A recording saves, 50 times a second, where each wheel is and which way the robot points. It records **the wheels only**: not the arm, the conveyor or the catapult.

Memory holds up to 10 segments and 30 seconds in total. They are lost when the program stops.

**Segments join up.** When a segment ends, the robot is standing where the next one should start. Tap E Up again from there and drive the next piece. As long as the robot isn't moved in between, the segments make one path, and **F Down hold** replays them all from the first start.

**Replaying**

Put the robot back where the segment started, stand clear, and tap **F Down**. The LED turns blue while it drives. Push the left joystick hard forward or back to cancel. If the robot falls more than about 8 in behind the recording (something is in the way), it stops by itself and the screen says `BLOCKED`.

Replay does not copy the joystick. At every step it compares where the robot **is** with where the recording says it **should be**, and corrects: wheel positions say how far along it is, and the inertial sensor says which way it points (see [src/routines/replay.cpp](src/routines/replay.cpp)).

**The Teach page** on the brain screen (Right arrow shows the status table, Left arrow comes back):

| Line | Meaning |
|---|---|
| `TEACH Ready` / `Drive to rec` / `REC 3.2s` / `Replaying` / `Printing` | What the recorder is doing |
| `Segments 2 of 10` | How many segments are in memory |
| `Used 12s last 3.2s` | Total recorded, and the length of the last segment |
| `Replay 3 done` | Replay number and how it ended (`done`, `cancelled`, `BLOCKED`) |
| `Dist max12 end3` | Biggest distance error on the way and at the end, in degrees of wheel turn (22.5 = 1 in) |
| `Head max2 end0.4` | Biggest heading error on the way and at the end, in degrees |

Each replay also prints one line to the VEX terminal.

**How repeatable is it? (the first test to run)**

1. Mark a start box with tape, with the robot square against a wall.
2. Record an L-shaped drive of about 5 seconds: forward about 2 ft, turn 90°, forward about 1 ft. Mark where two wheels end up.
3. Put the robot back in the start box and replay. Do it five times. Measure how far off it ends each time and note the `Dist` and `Head` lines.

| Result | Meaning |
|---|---|
| Within about 1 in and 3° every time | Repeats well: worth building on |
| Off by the same amount every time | Still useful: a sensor check at the end of a segment can fix it |
| Different every time | Wheels slipping, or the corrections need tuning: drive the path slower, or adjust `replayDistanceKp` / `replayHeadingKp` |
| Veers further off the path the longer it runs | A correction is pushing the wrong way: tell Claude, it is a one-line fix |

**Checking the VEX terminal**

Printing from the brain shows up in VS Code's **Interactive Terminal** (not the Log Terminal, which shows builds and downloads). To check it works before you rely on it:

1. Connect the brain to the computer with USB (or the controller, linked to the brain).
2. In VS Code settings, under VEX, **Enable User Terminal** must be set to Enable.
3. Open the Interactive Terminal, then start the program. One line appears as soon as a mode is picked: `86000A v3 started: Teach mode`.
4. In Teach Mode with nothing recorded, each tap of the Touch LED prints a numbered line: `// terminal test 1: ...`. Tap it a few times; every tap should add a line.

If nothing appears: close VEXcode IQ and any other program that might be holding the brain's connection, unplug and replug the cable, and try again with the terminal already open.

**Keeping a recording**

1. Without stopping the program, connect the computer (see [Building and downloading](#building-and-downloading)) and open the VEX terminal in VS Code.
2. Tap the **Touch LED**. The LED turns purple and the segments print as code between `// ---- copy from here ----` and `// ---- to here ----`.
3. Check the last line: it says how many segments and snapshots there should be. Each data line ends with `// 0`, `// 5`, `// 10`...; a skipped number means a line was lost, so print again.
4. Copy the block and keep it (paste it into a chat with Claude, or a text file). To play a recording from Semi-Auto, paste it into the L4 sequence: see [L4 placement, step by step](#l4-placement-step-by-step-semi-auto-l3).

**The conveyor and the arm are recorded too.** Each snapshot is `{left, right, heading, conveyor, arm}`.

- **Conveyor** (fourth number): `1` = on (L Up), `-1` = reverse (L Down), `0` = off. When a replay reaches a point where the conveyor was switched, it switches it the same way. Only the switches are repeated: whatever the conveyor is doing when a replay starts carries on until the recording switches it.
- **Arm** (fifth number): `0` most of the time; `1` where R Up was pressed (raise to L4), `2` for R Down tap (lower), `3` for R Down hold (firing height). Replay gives the same command at that point, and the arm does its usual move in the background while the robot keeps driving. Commands run one after another, like button presses.

Recordings printed before these were added have three or four numbers; the missing ones count as 0.

**The distance sensors are recorded too.** Next to every snapshot the robot saves what `Frontdis` and `Backdis` read at that moment. After each segment's code the printout adds comment lines:

```
// segment 1 ended with: heading -36.5, front 212 mm, back 9999 mm
// segment 1 sensors: front/back (mm) at each snapshot, 9999 = nothing in view
//    0: 9999/31, 9999/33, 9999/38, ...
//    8: 9999/74, 640/81, 612/90, ...
```

Each data line of the recording ends with `// 0`, `// 5`, `// 10`...: the number of its first snapshot. If a number is skipped or a line looks broken, a line was lost on the way to the computer: print again before pasting. In the sensor lines, the number at the start of each line is the snapshot it begins at (8 to a line, 20 ms apart). The "ended with" line is what the sensors read where the drive stopped: useful for checking later that the robot is in the same place. They are comments, so the code above them can still be pasted into the project as it is. Replay does not use them.

### Automation Mode (the original competition code)

**Driving**

| Input | Action |
|---|---|
| Axis A | Forward / back. When the robot faces about −90° (−105° to −75°) and the stick is pushed hard, a ±13 offset is added to keep it driving straight along the wall |
| Axis C | Turn |
| L Up (press and release) | Intake on, forward |
| L Down (hold) | Intake in reverse; stops on release |
| R Up | Next arm level (`L4++`): raise to place, then lower. From level 3 on, the arm goes to 270° instead |
| R Down | Set level to 2 and lower the arm |
| F Up | Shoot and drive forward. Only works when `L4 > 1` and arm > 200° |
| F Down | Shoot and drive back to collect. The path depends on how many times F Down has been pressed (`fdcount` = 1, 2, 3+). Same conditions as F Up |
| R3 (click the right joystick) | Cock the catapult |
| E Up (hold > 2 s, arm > 200°) | Retract the catapult and **stop the program** |

F Up and F Down both use the back distance sensor to pick the shot. If the robot is already closer than `runShootDis + 10` mm, it backs up against the bar and shoots. Otherwise it reverses to `runShootDis` and shoots while moving.

**Autonomous**

1. **Press the Touch LED** (it turns green). This resets the heading to 0, homes the arm, and resets `L4` and `fdcount`.
2. **Keep holding it for more than 1 s, then let go.** The LED turns blue and auto is armed.
3. Start a routine:
   - **F Up** runs the qualification (teamwork) routine.
   - **Touch LED** or **E Down** runs the skills routine. It runs the qualification routine first, then keeps scoring.
4. **To abort**, push Axis A forward past 50, or either way past 90. The LED turns red and control goes back to the driver.

## Tuning

All the numbers you are likely to adjust are in [include/tuning.h](include/tuning.h), each with its units and what happens when you make it bigger. Change a number, then Build and Download again.

The most common ones:

| Value | Default | What it does | How to find a good value |
|---|---|---|---|
| `lowBatteryPercent` | 75 | Below this battery charge the brain plays three low beeps (once per run) and prints `battery low` to the terminal. The charge comes in steps of 5, so 75 beeps at 70. 0 = off | Set it to 80 to be warned at 75 |
| `cockFromStretch`, `cockStretchPercent` | true, 90 | How far the catapult cocks. `true` = STRETCH: counts from where the rubber bands start stretching (the motors slow down), so the slack before it doesn't matter. `cockStretchPercent` is a percent of a full stretch (`fullStretchDegrees`, about 600°); 100 = all the way to the end stop. `false` = TRAVEL, the earlier way, set by `cockPercent` (97) | Change `cockStretchPercent` in steps of 2–5 and take several shots at each step. The cock log says `stretch` when it stopped at the target, `short` (with a beep) if it couldn't get there |
| `barSlowDownDis` | 200 mm | Where the bar shot slows down before the bar. Bigger = slows earlier (gentler, but a slower trip) | Make it bigger if the robot hits the bar hard |
| `barContactDis` | 65 mm | The back sensor reading that means "at the bar" | Push the robot against the bar and read `Backdis` |
| `barSettleMs` | 200 ms | How long the robot presses on the bar before firing. Bigger = steadier shot, slower trip | Make it bigger if the readout shows the wheels still moving when it fired |
| `barReleaseMs` | 300 ms | How long the catapult release runs for a bar shot. The same as the E Up fire button (`fireReleaseMs`), so a shot tuned by hand at the bar carries over | |
| `armL4SlowFrom`, `armL4SlowSpeed` | 220°, 40% | Slowing the arm before it drops a bag on L4: past `armL4SlowFrom` it carries on at `armL4SlowSpeed`. 100 = no slow-down | If bags still get pushed, slow down earlier (smaller `armL4SlowFrom`) |
| `barReverseLeft/Right`, `barSlowLeft/Right`, `barPressLeft/Right` | −86/−100, −35/−40, −20/−20 | Bar shot speeds: fast, slow, and the light press. The left/right difference holds the robot against the wall | Change the difference if the robot drifts off the wall |
| `loadZoneDis` | 182 mm | Where `returnToLoadZone()` stops in the Load Zone | Park the robot where it should stop and read `Frontdis` |
| `shuttleForwardLeft/Right` | 84/100 | Speeds on the way back to the Load Zone | Change the difference if the robot drifts off the wall |
| `momentumL3` | 470 mm, −86/−100 | Momentum shot preset (no longer on a button): fire distance and reverse speeds | |
| `shotBrakeLeft/Right`, `shuttleReleaseMs`, `shotPivotLeft/Right`, `shotPivotMs` | −40/−100, 180 ms, −10/100, 330 ms | The momentum shot's move at the moment of firing (copied from the original long-range shot) | Change one at a time and watch where the bag lands |
| `turnScale` | 0.6 | How sharply the joystick turns the robot | |
| `replayDistanceKp`, `replayHeadingKp` | 1.0, 2.0 | Teach Mode replay: how hard it corrects distance and heading errors | Bigger if the robot drifts off the recorded path; smaller if it wobbles |
| `replayMaxBehind` | 180° of wheel turn | Replay stops if the robot is this far behind the recording | |
| `teachPrintLineDelayMs` | 20 ms | Pause after each printed line of a recording | Bigger if lines go missing from the printout |
| `runShootDis` | 470 mm | Automation Mode run-and-shoot distance | |
| `l4PostSeenDis` | 260 mm | Automation qualification routine: the front sensor "sees" the L4 post when it reads less than this | Point the robot at the post from where the routine looks for it, read `Frontdis`, and use a little more |

The paths of the original Automation routines keep their numbers in [src/legacy/legacy_automation.cpp](src/legacy/legacy_automation.cpp), next to the code that uses them.

### Drive functions cheat sheet

```cpp
drive::move(left, right);                              // set wheel speeds, percent
drive::headingStep(heading, speed);                    // one step of heading-corrected driving; call it in your own loop
drive::forDistance(heading, speed, inches, stopAtEnd); // drive a distance, slowing over the last 15%
drive::forTime(heading, speed, seconds, stopAtEnd);
drive::turnTo(heading);                                // turn in place to an absolute heading
```

Headings are absolute inertial `rotation()` degrees. Negative speeds drive backwards. With `stopAtEnd = false` the robot keeps moving at the last speed, which lets you chain moves smoothly.

## Notes

- A joystick-triggered shot (Axis A < −80 with the back sensor < 25 mm) is in the Automation code but disabled, inside the F Up / F Down `if` conditions. Remove the comment markers to turn it on.
- The Automation routines often reset the heading with `BrainInertial.setRotation(-83 or -87, degrees)` after squaring up against the bar. If you change those, re-check every heading that comes after.
- In Automation Mode the catapult fires asynchronously: the routines set `autoinjstate = true` and the main loop runs `catapult::fire()`.
