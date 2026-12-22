package main

// V110COLOUR: the emulator driver for tests/v110colourtest.py, on cgemu's branch v110colour, whose fx-CG100 panel knows
// its pixel format (0x3A). Built into the test's private work folder; the flash and the states are Casio's bytes and stay
// there. Steps, in order:
//   boot  load=STATE  save=STATE  put=FILE:NAME  launch=NAME  KEY  wait=MS
//   down=KEY / up=KEY   held / let go
//   panelid=N           the panel answers N at 0xDA
//   poke=ADDR:HEX  peek=ADDR:N:FILE
//   formats             what the panel's format was set to since the last formats: value/interrupt mask/cycles, the
//                       format now, OS writes in the wrong format
//   panel=FILE          the panel, 396 x 224 big-endian words R<<12 | G<<6 | B (6 bits a part)
import (
	"cg50emu"
	"encoding/binary"
	"fmt"
	"os"
	"strconv"
	"strings"
	"time"
)

const ips = 45_000_000

func run(e *cg50emu.Emulator, d time.Duration) {
	const slice = 10 * time.Millisecond
	for ; d > 0 && e.Fault() == ""; d -= slice {
		e.Step(int(float64(e.InstrPerSecond()) * min(d, slice).Seconds()))
	}
}

func settle(e *cg50emu.Emulator, max, quiet time.Duration) bool {
	gen, still := e.FrameGen(), time.Duration(0)
	slice := min(100*time.Millisecond, quiet)
	for t := time.Duration(0); t < max && e.Fault() == ""; t += slice {
		run(e, slice)
		if g := e.FrameGen(); g != gen {
			gen, still = g, 0
		} else if still += slice; still >= quiet && e.Asleep() {
			return true
		}
	}
	return false
}

func tap(e *cg50emu.Emulator, name string) {
	r, c, ok := cg50emu.CG100Key(name)
	if !ok {
		panic("key " + name)
	}
	e.InjectKey(r, c)
	run(e, 300*time.Millisecond)
	settle(e, 3*time.Second, 300*time.Millisecond)
}

func must(err error) {
	if err != nil {
		panic(err)
	}
}

func main() {
	flash, err := os.ReadFile(os.Args[1])
	must(err)
	var e *cg50emu.Emulator
	seen := 0
	for _, s := range os.Args[2:] {
		k, v, _ := strings.Cut(s, "=")
		a, b, _ := strings.Cut(v, ":")
		switch k {
		case "boot":
			e = cg50emu.NewEmulator(flash)
			e.SetInstrPerSecond(ips)
			e.SetWarmBoot()
			fmt.Println("boot", settle(e, 30*time.Second, 1500*time.Millisecond), e.AtMainMenu())
		case "load":
			st, err := os.ReadFile(v)
			must(err)
			e = cg50emu.NewEmulator(flash)
			must(e.Resume(st))
			e.SetInstrPerSecond(ips)
		case "save":
			st, err := e.Snapshot()
			must(err)
			must(os.WriteFile(v, st, 0o600))
		case "put":
			f, err := os.ReadFile(a)
			must(err)
			must(e.InstallFile(b, f))
		case "launch":
			i, err := e.LoaderIndex(v)
			must(err)
			for _, k := range cg50emu.LoaderKeys(i) {
				tap(e, k)
			}
			fmt.Println("launch", i, settle(e, 8*time.Second, time.Second))
		case "wait":
			ms, _ := strconv.Atoi(v)
			run(e, time.Duration(ms)*time.Millisecond)
		case "down", "up":
			r, c, _ := cg50emu.CG100Key(v)
			if k == "down" {
				e.KeyDown(r, c)
			} else {
				e.KeyUp(r, c)
			}
		case "panelid":
			n, _ := strconv.Atoi(v)
			e.SetPanelID(uint16(n))
		case "poke":
			at, _ := strconv.ParseUint(a, 16, 32)
			var buf []byte
			for i := 0; i+1 < len(b); i += 2 {
				x, _ := strconv.ParseUint(b[i:i+2], 16, 8)
				buf = append(buf, byte(x))
			}
			_, err := e.WriteMemory(uint32(at), buf, false)
			fmt.Println("poke", a, err)
		case "peek":
			ns, out, _ := strings.Cut(b, ":")
			at, _ := strconv.ParseUint(a, 16, 32)
			n, _ := strconv.Atoi(ns)
			buf := make([]byte, n)
			_, err := e.ReadMemory(uint32(at), buf, false)
			must(err)
			must(os.WriteFile(out, buf, 0o600))
		case "formats":
			all, now, os18 := e.PanelFormats()
			var l []string
			for _, c := range all[seen:] {
				l = append(l, fmt.Sprintf("%d/%d/%d", c.Value, c.IMask, c.Cycles))
			}
			seen = len(all)
			fmt.Println("formats", now, os18, strings.Join(l, " "))
		case "panel":
			px := make([]uint32, cg50emu.PanelWidth*cg50emu.PanelHeight)
			e.Panel18(px)
			out := make([]byte, 0, len(px)*4)
			for _, p := range px {
				out = binary.BigEndian.AppendUint32(out, p)
			}
			must(os.WriteFile(v, out, 0o600))
		default:
			tap(e, s)
		}
		if f := e.Fault(); f != "" {
			fmt.Println("FAULT", f)
			return
		}
	}
}
