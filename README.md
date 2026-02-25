# C-RIS

This projects implements a minimal version of Tetris.

(Checkout the tinytapeout branch to see a more hardware-near implementation)

## Modules

The code is split in three modules:

- main
- logic
- graphics

## Main

All functions in Logic and Graphics except `check_collision` and
`rotate_clockwise` are called exclusively from Main.

## Logic

Generally functions in this module are not called by other functions.
`check_collision` is only called once by functions starting with `try_`.
`rotate_clockwise` is called a maximum of four times by `try_rotating`.

## Graphics

SDL Library functions are only called from withing functions defined here. No
function calls another in this Module.

`render_frame` is the most complicated function because it has three nested
loops.
