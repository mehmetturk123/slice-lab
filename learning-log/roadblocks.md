# Roadblock log
 
One line every time you leave L0. Gate G-A needs at least 5 entries with a filled re-test.
 
| Date | Week | What blocked me | Rung reached (L0-L5) | Concept learned | Re-test (date + result) |
|---|---|---|---|---|---|

| 2026-12-10 | W01 | Expected a compile error for out-of-bounds | L3 | Compiling doesn't check array bounds here; ASan catches it at run time | 2026-12-17: |

| 2026-12-10 | W1 | GDB showed arr[5]=32767 stable, plain runs varied ~29.5k. Same source, different observation. | L1 (read the ASan report + GDB x/6dw) | GDB disables address randomization by default. Heisenbug. | 2026-12-17: re-explain why GDB and plain run disagree, from a blank page, no notes. |
