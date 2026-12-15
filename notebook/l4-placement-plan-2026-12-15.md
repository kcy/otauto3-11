# L4 placement plan, 15 December 2026

Team 86000A. A working plan for a practice session: the steps for placing three yellow Bean Bags on L4, and how to teach each one in Teach Mode.

> **Where this came from:** this plan was drafted with Claude (an AI assistant) from a conversation about the session. It is planning material, not an engineering notebook entry. Nothing in it has been tested on the robot yet.

## Names

| Name | What it is |
|---|---|
| Y0 | The yellow preload |
| Y1, Y2 | The two yellows in the row nearest our starting position |
| P1 | The colored bag between Y1 and Y2. It is not ours to score, so we leave it alone |

## The sequence

| Step | Move | Bag | Arm and conveyor |
|---|---|---|---|
| 1 | Start box to the Y0 drop spot at L4 | Y0 | Arm rises during the drive |
| 2 | Drop | Y0 | Arm to the top, slowing to 40% at the end, then down |
| 3 | L4 to the Y1 approach point, then in to Y1 | | Conveyor on |
| 4 | Y1 to the Y1 drop spot at L4 | Y1 | Arm rises |
| 5 | Drop | Y1 | Arm up, then down |
| 6 | L4 to the Y2 approach point, then in to Y2 | | Conveyor on |
| 7 | Y2 to the Y2 drop spot at L4 | Y2 | Arm rises |
| 8 | Drop | Y2 | Arm up, then to the height that clears the catapult |
| 9 | To the Load Zone; shuttle trips begin | | |

## The marks to teach

| Mark | Approach point needed? |
|---|---|
| Y0 drop | Probably not |
| Y1 pickup | Yes, on the side away from P1 |
| Y1 drop | Maybe |
| Y2 pickup | Yes, on the side away from P1 |
| Y2 drop | Maybe |

An approach point is a spot about 6 inches back from the destination, on the line we want to arrive along. The three drop spots may differ slightly so each bag lands beside the last one.

## How to teach one mark

| # | Do |
|---|---|
| 1 | Put the robot where the move begins. For Y0 that is the start box, squared against the wall |
| 2 | Tap E Up, drive to the spot, tap E Up again |
| 3 | Check the spot is right: for a drop, raise the arm with R Up and see where the bag lands |
| 4 | Tap the Touch LED and copy the printout from the VEX terminal |
| 5 | Do it a second time and check the two "ended with" lines agree |
| 6 | Put the robot back and tap F Down to replay; repeat five times and note where it ends |

Each new mark starts from where the previous move really ended, so replay the earlier move first, then record the next.

## What to record for each mark

| Item | Example |
|---|---|
| The printout | Both recordings |
| Arm timing | "Arm starts rising as the drive begins" |
| What the front sensor was pointing at | "The L4 post" |
| Replay results | "Tray centered four times, an inch left once" |

## Teach Mode controls

| Control | Action |
|---|---|
| E Up tap | Start or stop recording (recording begins when the wheels first move) |
| E Up hold 1 s | Delete the last recording |
| F Down tap | Replay the last recording |
| F Down hold 1 s | Replay all recordings in order |
| Touch LED tap | Print the recordings to the VEX terminal |
| E Down hold 0.5 s | Stop everything |
| R Up, R Down | Arm up, arm down |
| L Up, L Down | Conveyor on, conveyor reverse |

## Field facts this plan relies on

| Fact | Source |
|---|---|
| The starting position is a fixed box against the wall, about the size of the robot, lined up with P1 | Game manual v2.2, rule SG1 and Figure SG-1 |
| Bags in the row are 6 in apart, center to center, so the gap between a yellow and P1 is about 2 to 3 in | Appendix A, Bean Bag Locations |
| The field is a half-turn copy of itself, so the same marks work from either starting wall | Appendix A, Bean Bag Locations |
| Only one bag may be held at a time | Game manual v2.2 |

## Order for the session

Y0 drop first, and get it repeating before moving on. Then Y1 pickup, Y1 drop, Y2 pickup, Y2 drop, as far as time allows.
