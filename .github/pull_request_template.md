What changed and why:

Checked:
- [ ] `./build.sh cgos` and `cgos/sim/build.sh` build, no new warnings
- [ ] The check `result` below is green, or what it says is explained here. GitHub runs it by itself: the builds, and the suites as far as they go
      without CASIO's OS image (the same on your PC: `cgos/tests/run.sh --public`)
- [ ] `cgos/tests/run.sh --touched` passes (needs your own OS image and frames), or: not run. GitHub can't: pixels against the real OS, the
      emulator, giac and speed are only checked by the maintainer, before a release at the latest
- [ ] Vanilla screens unchanged with the + off
- [ ] Run on a real fx-CG100 (model, OS version):
- [ ] Not run on a calculator

Not verified / known gaps:
