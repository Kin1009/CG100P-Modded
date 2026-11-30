# P1: menu and key-press speed

## Before (commit 1): cost per key press

Measured with the simulator's counter (`SIM_COST=1`, cgos/sim/sim.c) and `cgos/tests/costtest.py`.
The whole table as it was before any change is in `cgos/tests/costtest_before.txt`.
cost = PC instructions between taking the key and asking for the next one.
