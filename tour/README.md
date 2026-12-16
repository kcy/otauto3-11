# Code tour

Interactive pages that explain how the robot's code works, one part at a time.
They start from the mechanisms and work up to the real C++.

Drafted with Claude as a learning aid. The notes a student writes in the boxes
are their own; the pages themselves are not engineering notebook entries.

## How to open it

Open `index.html` in a web browser (double-click it). No internet is needed.
Everything a page needs is in this folder.

## Pages

| # | File | What it covers |
|---|---|---|
| | `index.html` | The list of pages |
| 1 | `machines.html` | The four machines (wheels, arm, catapult, conveyor), how the code names them, where they meet |
| 2 | `catapult.html` | How the code knows when to stop pulling the catapult back |
| 3 | `arm.html` | Raising to Level 4, slowing near the top, hold or brake, staying clear of the catapult |
| 4 | `bar-shot.html` | The bar shot routine step by step, and what it does when a step goes wrong |

## Shared files

| File | What it is |
|---|---|
| `tour.css` | The look of every page |
| `pages.js` | The list of pages, in order, with their online addresses |
| `tour.js` | What every page shares: speed buttons, the boxes and notes, the coach, the saved copy |

## Offline and online

The same files work both ways.

| | Offline (opened from this folder) | Online (the pages listed in `pages.js`) |
|---|---|---|
| Notes | Kept in the browser; "Download my notes" saves a file | Kept in the browser and with the page; "Copy my notes" copies them |
| Coach ("Talk it over") | Not available | Available |
| Reset this page | Empties the page | Puts the old answers away first, then empties the page |

## Things to know

- The simulations are JavaScript models. They follow the same steps as the
  robot's code, but some numbers are made up, and each page says which.
- The code shown on the pages was copied from branch `v3` on 15 December 2026.
  If the robot's code changes, the pages do not change with it.

## Adding a page

1. Copy an existing page and change its content and its `window.TOUR` block.
2. Add a line for it in `pages.js`.
3. Add it to the table above.
