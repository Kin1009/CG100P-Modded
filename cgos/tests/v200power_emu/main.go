package main

// V200POWER: the meter of tests/v200powertest.py. It runs Casio's OS and CG100+ from a PRIVATE flash dump (never in this
// repo) and counts what costs battery while a screen waits. Steps, in order:
//   load=STATE  poke=ADDR:HEX  press=KEY  down=KEY  up=KEY  wait=MS  panel=PNG  peek=ADDR:N
//   cable=0|1                  the port bit "the USB cable is in" (v200poweremu.py puts it into its copy of the emulator)
//   count=NAME:ADDR            from here on the times ADDR is reached are counted as NAME
//   meter=NAME:MS              one line: what happened in MS of calculator time
// A wake-up is a stretch of instructions after at least one slice (SLICE cycles) of sleep.
import (
	"cg50emu"
	"fmt"
	"image"
	"image/png"
	"os"
	"strconv"
	"strings"
)

const ips = 45_000_000
const slice = 450 // cycles: 10 us at the OS's clock

type counter struct {
	name string
	n    int
}

func cycles(e *cg50emu.Emulator, ms int) uint64 { return e.InstrPerSecond() / 1000 * uint64(ms) }

func run(e *cg50emu.Emulator, ms int) {
	for i := 0; i < ms && e.Fault() == ""; i += 10 {
		e.Step(int(cycles(e, min(10, ms-i))))
	}
}

func panel(e *cg50emu.Emulator, path string) {
	img := image.NewRGBA(image.Rect(0, 0, cg50emu.PanelWidth, cg50emu.PanelHeight))
	e.FramebufferRGBA(img.Pix)
	f, _ := os.Create(path)
	png.Encode(f, img)
	f.Close()
}

func meter(e *cg50emu.Emulator, name string, ms int, counts []*counter) {
	before := make([]int, len(counts))
	for i, c := range counts {
		before[i] = c.n
	}
	px, prog, er := e.FrameGen()>>1, cg50emu.FlashPrograms, cg50emu.FlashErases
	total, awake, wakes, longest, stretch := uint64(0), uint64(0), 0, uint64(0), uint64(0)
	asleep := e.Asleep()
	for total < cycles(e, ms) && e.Fault() == "" {
		c0, x0 := e.Cycles(), e.Executed()
		e.Step(slice)
		dc, dx := e.Cycles()-c0, e.Executed()-x0
		total += dc
		awake += dx
		if dx == 0 {
			asleep, stretch = true, 0
			continue
		}
		if asleep {
			wakes++
		}
		asleep = false
		if stretch += dx; stretch > longest {
			longest = stretch
		}
	}
	s := float64(total) / float64(e.InstrPerSecond())
	fmt.Printf("METER %s seconds=%.3f wakes=%d awake_us=%.0f longest_us=%.0f pixels=%d programs=%d erases=%d", name, s, wakes,
		float64(awake)*1e6/float64(e.InstrPerSecond()), float64(longest)*1e6/float64(e.InstrPerSecond()),
		e.FrameGen()>>1-px, cg50emu.FlashPrograms-prog, cg50emu.FlashErases-er)
	for i, c := range counts {
		fmt.Printf(" %s=%d", c.name, c.n-before[i])
	}
	fmt.Println()
}

func main() {
	flash, err := os.ReadFile(os.Args[1])
	if err != nil {
		panic(err)
	}
	e := cg50emu.NewEmulator(flash)
	counts := []*counter{}
	num := func(s string) uint32 { a, _ := strconv.ParseUint(s, 16, 32); return uint32(a) }
	for _, s := range os.Args[2:] {
		k, v, _ := strings.Cut(s, "=")
		a, b, _ := strings.Cut(v, ":")
		n, _ := strconv.Atoi(b)
		row, col, isKey := cg50emu.CG100Key(v)
		if !isKey && (k == "press" || k == "down" || k == "up") {
			panic("no key " + v)
		}
		switch k {
		case "load":
			st, err := os.ReadFile(v)
			if err == nil {
				err = e.Resume(st)
			}
			if err != nil {
				panic(err)
			}
			e.SetInstrPerSecond(ips)
		case "count":
			c := &counter{name: a}
			counts = append(counts, c)
			e.SetBreakpointCondition(e.AddBreakpoint(num(b)), func(*cg50emu.Regs) bool { c.n++; return false })
		case "press":
			e.InjectKey(row, col)
		case "down":
			e.KeyDown(row, col)
		case "up":
			e.KeyUp(row, col)
		case "wait":
			n, _ = strconv.Atoi(v)
			run(e, n)
		case "meter":
			meter(e, a, n, counts)
		case "panel":
			panel(e, v)
		case "peek":
			buf := make([]byte, n)
			_, err := e.ReadMemory(num(a), buf, false)
			fmt.Printf("peek %s % x %v\n", a, buf, err)
		case "cable":
			cg50emu.Cable = num(v) * 2
		case "poke":
			buf := []byte{}
			for i := 0; i+1 < len(b); i += 2 {
				buf = append(buf, byte(num(b[i:i+2])))
			}
			if _, err := e.WriteMemory(num(a), buf, false); err != nil {
				fmt.Println("poke", a, err)
			}
		default:
			panic("step " + s)
		}
		if f := e.Fault(); f != "" {
			fmt.Println("FAULT", f)
			return
		}
	}
}
