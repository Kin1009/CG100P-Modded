package main

// V103POWER: the trace driver of tests/v103powertest.py (v101boot_emu with slice, t0, trace, bpt added).
// V101FIX: the emulator driver for tests/v101boottest.py (from v1osapp's). It runs Casio's boot code and OS from a PRIVATE
// flash dump (never in this repo; the test builds this into ~/dev/cg100/v1osapp and points it at the dump),
// so the real OS's HOME, the Casio Unlocked loader and CG100+ run as on the calculator. Steps, in order:
//   boot                       a cold start of the OS from the flash (Casio's start-up, the start hook)
//   load=STATE / save=STATE    a save-state
//   put=FILE:NAME              FILE into the storage as NAME (the OS idle at HOME)
//   launch=NAME                from Casio's HOME: TOOLS, the arrows to NAME in the loader's grid, EXE
//   KEY / press=KEY            a key tap, then on until the screen is still / no settling
//   wait=MS  settle  shot=PNG  panel=PNG  peek=ADDR:N  poke=ADDR:HEX  home  bp=ADDR  bpr=ADDR:REG
//   long=SEC                   SEC seconds of calculator time, in 1 s slices (a long off)
//   seqname=P  seq=MS:N        a shot every MS for N slices, written as P-<ms>.png when the frame changed
//   down=KEY / up=KEY          a key held / let go with nothing run (hold=KEY:MS does both)
//   watch=ADDR:LEN             CPU writes to ADDR..+LEN logged with the writer and a call stack (debugging)
//   until=ADDR  dump=ADDR:LEN:FILE   run to an address; memory into a file (V200DIRECT)
//   saveflash=FILE             the flash with what put wrote (for a cold boot from it)
import (
	"cg50emu"
	"fmt"
	"image"
	"image/png"
	"os"
	"strconv"
	"strings"
	"hash/fnv"
	"time"
)

const ips = 45_000_000

var seqName = "seq"

var watchLog = 0

// V103POWER: calculator time run so far (the sum of run()'s slices), the trace's zero, the slice
var clock, t0 time.Duration
var slice = 10 * time.Millisecond

func ms() float64 { return float64(clock-t0) / float64(time.Millisecond) }

func run(e *cg50emu.Emulator, d time.Duration) {
	for ; d > 0; d -= slice {
		e.Step(int(float64(e.InstrPerSecond()) * min(d, slice).Seconds()))
		clock += min(d, slice)
		watched(e)
		if e.Fault() != "" {
			return
		}
	}
}

// the writes a watch stopped at, logged
func watched(e *cg50emu.Emulator) {
	for {
		s, ok := e.Stopped()
		if !ok || s.Reason != cg50emu.StopWatchpoint {
			return
		}
		if watchLog < 200 {
			watchLog++
			fmt.Printf("watch %s pr=%08x cyc=%d\n", s, e.Registers().PR, e.Cycles())
			if watchLog <= 4 {
				for _, f := range e.CallStack(40) {
					fmt.Printf("    %08x\n", f.PC)
				}
			}
		}
		e.Continue()
		e.Step(1000)
	}
}

func settle(e *cg50emu.Emulator, max, quiet time.Duration) bool {
	slice := min(100*time.Millisecond, quiet)
	gen, still := e.FrameGen(), time.Duration(0)
	for t := time.Duration(0); t < max; t += slice {
		run(e, slice)
		if e.Fault() != "" {
			return false
		}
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
	settle(e, 2*time.Second, 200*time.Millisecond)
}

func shot(e *cg50emu.Emulator, path string, full bool) {
	var img *image.RGBA
	if full {
		buf := make([]byte, cg50emu.PanelWidth*cg50emu.PanelHeight*4)
		e.FramebufferRGBA(buf)
		img = image.NewRGBA(image.Rect(0, 0, cg50emu.PanelWidth, cg50emu.PanelHeight))
		copy(img.Pix, buf)
	} else {
		buf := make([]byte, cg50emu.FbWidth*cg50emu.FbHeight*2)
		e.FramebufferRGB565(buf)
		img = image.NewRGBA(image.Rect(0, 0, cg50emu.FbWidth, cg50emu.FbHeight))
		for i := 0; i < cg50emu.FbWidth*cg50emu.FbHeight; i++ {
			p := uint16(buf[2*i])<<8 | uint16(buf[2*i+1])
			img.Pix[4*i+0] = uint8(p>>11) << 3
			img.Pix[4*i+1] = uint8(p>>5&63) << 2
			img.Pix[4*i+2] = uint8(p&31) << 3
			img.Pix[4*i+3] = 255
		}
	}
	f, _ := os.Create(path)
	png.Encode(f, img)
	f.Close()
	fmt.Println("shot", path)
}

func main() {
	flash, err := os.ReadFile(os.Args[1])
	if err != nil {
		panic(err)
	}
	var e *cg50emu.Emulator
	counts := map[uint32]*int{}
	order := []uint32{}
	pend := []func(*cg50emu.Emulator){}
	for _, s := range os.Args[2:] {
		k, v, _ := strings.Cut(s, "=")
		switch k {
		case "boot":
			e = cg50emu.NewEmulator(flash)
			e.SetInstrPerSecond(ips)
			e.SetWarmBoot()
			for _, a := range order {
				addBP(e, a, counts[a])
			}
			for _, f := range pend {
				f(e)
			}
			ok := settle(e, 30*time.Second, 1500*time.Millisecond)
			fmt.Println("boot settled", ok, "home", e.AtMainMenu())
		case "cold":
			// V103POWER: power applied (a cold start), nothing run yet; t0 is this moment
			e = cg50emu.NewEmulator(flash)
			e.SetInstrPerSecond(ips)
			e.SetWarmBoot()
			for _, a := range order {
				addBP(e, a, counts[a])
			}
			for _, f := range pend {
				f(e)
			}
			t0 = clock
		case "bootseq":
			// a cold start, a panel every N ms for M frames
			ns, ms, _ := strings.Cut(v, ":")
			n, _ := strconv.Atoi(ns)
			m, _ := strconv.Atoi(ms)
			e = cg50emu.NewEmulator(flash)
			e.SetInstrPerSecond(ips)
			e.SetWarmBoot()
			for _, a := range order {
				addBP(e, a, counts[a])
			}
			for _, f := range pend {
				f(e)
			}
			last := uint64(0)
			for i := 0; i < m; i++ {
				run(e, time.Duration(n)*time.Millisecond)
				if g := e.FrameGen(); g != last {
					last = g
					shot(e, fmt.Sprintf("seq-%05d.png", (i+1)*n), true)
				}
			}
		case "load":
			b, _ := os.ReadFile(v)
			e = cg50emu.NewEmulator(flash)
			if err := e.Resume(b); err != nil {
				panic(err)
			}
			e.SetInstrPerSecond(ips)
			for _, a := range order {
				addBP(e, a, counts[a])
			}
			for _, f := range pend {
				f(e)
			}
		case "saveflash":
			os.WriteFile(v, e.FlashImage(), 0o600)
			fmt.Println("flash saved", v)
		case "save":
			b, _ := e.Snapshot()
			os.WriteFile(v, b, 0o600)
		case "bp":
			a, _ := strconv.ParseUint(v, 16, 32)
			n := new(int)
			counts[uint32(a)] = n
			order = append(order, uint32(a))
			if e != nil {
				addBP(e, uint32(a), n)
			}
		case "bpr":
			as, rs, _ := strings.Cut(v, ":")
			a, _ := strconv.ParseUint(as, 16, 32)
			ri, _ := strconv.Atoi(rs)
			f := func(e *cg50emu.Emulator) {
				id := e.AddBreakpoint(uint32(a))
				e.SetBreakpointCondition(id, func(r *cg50emu.Regs) bool {
					fmt.Printf("bpr %s r%d=%08x pr=%08x\n", as, ri, r.R[ri], r.PR)
					return false
				})
			}
			pend = append(pend, f)
			if e != nil {
				f(e)
			}
		case "wait":
			ms, _ := strconv.Atoi(v)
			run(e, time.Duration(ms)*time.Millisecond)
		case "long":
			// SEC seconds of calculator time in 1 s slices (an off long enough for the OS's deep branch)
			sec, _ := strconv.Atoi(v)
			for i := 0; i < sec && e.Fault() == ""; i++ {
				e.Step(int(e.InstrPerSecond()))
				clock += time.Second
			}
			fmt.Println("long", sec, "asleep", e.Asleep())
		case "settle":
			fmt.Println("settled", settle(e, 10*time.Second, 1000*time.Millisecond))
		case "shot":
			shot(e, v, false)
		case "panel":
			shot(e, v, true)
		case "put":
			src, name, _ := strings.Cut(v, ":")
			b, err := os.ReadFile(src)
			if err != nil {
				panic(err)
			}
			if err := e.InstallFile(name, b); err != nil {
				fmt.Println("put", name, err)
			} else {
				fmt.Println("put", name, len(b))
			}
		case "ls":
			l, err := e.ListStorage(v)
			fmt.Println("ls", v, err)
			for _, f := range l {
				fmt.Printf("  %s %d %d\n", f.Name, f.Type, f.Size)
			}
		case "peek":
			as, ns, _ := strings.Cut(v, ":")
			a, _ := strconv.ParseUint(as, 16, 32)
			n, _ := strconv.Atoi(ns)
			buf := make([]byte, n)
			_, err := e.ReadMemory(uint32(a), buf, false)
			fmt.Printf("peek %s % x %v\n", as, buf, err)
		case "poke":
			as, hs, _ := strings.Cut(v, ":")
			a, _ := strconv.ParseUint(as, 16, 32)
			buf := []byte{}
			for i := 0; i+1 < len(hs); i += 2 {
				b, _ := strconv.ParseUint(hs[i:i+2], 16, 8)
				buf = append(buf, byte(b))
			}
			_, err := e.WriteMemory(uint32(a), buf, false)
			fmt.Println("poke", as, len(buf), err)
		case "seq":
			// a panel every N ms for M slices, written when the frame changes
			ns, ms, _ := strings.Cut(v, ":")
			n, _ := strconv.Atoi(ns)
			m, _ := strconv.Atoi(ms)
			last := e.FrameGen()
			for i := 0; i < m; i++ {
				run(e, time.Duration(n)*time.Millisecond)
				if g := e.FrameGen(); g != last {
					last = g
					shot(e, fmt.Sprintf("%s-%05d.png", seqName, (i+1)*n), false)
				}
			}
		case "slice":
			// V103POWER: run()'s slice in ms (the trace's resolution)
			n, _ := strconv.ParseFloat(v, 64)
			slice = time.Duration(n * float64(time.Millisecond))
		case "t0":
			t0 = clock
			fmt.Println("t0")
		case "trace":
			// V103POWER: run N slices of MS ms from t0's moment; every change of what the panel shows
			// (GRAM or lit) is logged "T <ms> lit <0/1> fnv <hash>" and written as <seqname>-<ms*100>.png
			// (the whole 396x224 panel); stops early after Q ms with no change (third field, 0: never)
			parts := strings.Split(v, ":")
			n, _ := strconv.ParseFloat(parts[0], 64)
			m, _ := strconv.Atoi(parts[1])
			quiet := 0.0
			if len(parts) > 2 {
				quiet, _ = strconv.ParseFloat(parts[2], 64)
			}
			last := ^uint64(0)
			lastAt := ms()
			buf := make([]byte, cg50emu.PanelWidth*cg50emu.PanelHeight*4)
			var lastH uint32
			lastDuty := uint32(0xFFFFFFFF)
			for i := 0; i <= m; i++ {
				if i > 0 {
					run(e, time.Duration(n*float64(time.Millisecond)))
				}
				// the backlight duty the OS (and CG100+'s backlight.c) last sent the new panel (0x51),
				// from the OS's shadow word: the emulator does not model the duty, a frame sent while it
				// is 0 is not seen
				if d, err := e.Peek32(0x8C04D7CC, false); err == nil && d != lastDuty {
					lastDuty = d
					fmt.Printf("D %.2f duty %d\n", ms(), d)
				}
				if g := e.FrameGen(); g != last {
					last = g
					e.FramebufferRGBA(buf)
					h := fnv.New32a()
					h.Write(buf)
					if h.Sum32() != lastH || i == 0 {
						lastH = h.Sum32()
						lastAt = ms()
						p := fmt.Sprintf("%s-%07d.png", seqName, int(ms()*100+0.5))
						img := image.NewRGBA(image.Rect(0, 0, cg50emu.PanelWidth, cg50emu.PanelHeight))
						copy(img.Pix, buf)
						f, _ := os.Create(p)
						png.Encode(f, img)
						f.Close()
						fmt.Printf("T %.2f lit %d fnv %08x %s\n", ms(), g&1, lastH, p)
					}
				}
				if e.Fault() != "" {
					break
				}
				if quiet > 0 && ms()-lastAt >= quiet {
					break
				}
			}
			fmt.Printf("TEND %.2f asleep %v\n", ms(), e.Asleep())
		case "bpt":
			// V103POWER: a breakpoint that logs the trace time of its first 20 hits
			// (ADDR:N logs the first N hits)
			lim := 20
			if i := strings.IndexByte(v, ':'); i > 0 {
				lim, _ = strconv.Atoi(v[i+1:])
				v = v[:i]
			}
			a, _ := strconv.ParseUint(v, 16, 32)
			f := func(e *cg50emu.Emulator) {
				id := e.AddBreakpoint(uint32(a))
				hits := 0
				e.SetBreakpointCondition(id, func(r *cg50emu.Regs) bool {
					if hits++; hits <= lim {
						fmt.Printf("BP %s %.2f r4=%08x pr=%08x\n", v, ms(), r.R[4], r.PR)
					}
					return false
				})
			}
			pend = append(pend, f)
			if e != nil {
				f(e)
			}
		case "until":
			// V200DIRECT: run until ADDR is about to be run (at most 30 s), and stop there for dump/peek
			a, _ := strconv.ParseUint(v, 16, 32)
			id := e.AddBreakpoint(uint32(a))
			hit := false
			for i := 0; i < 30000 && !hit && e.Fault() == ""; i++ {
				c0 := e.Cycles()
				e.Step(int(e.InstrPerSecond() / 1000))
				clock += time.Duration(float64(e.Cycles()-c0) / float64(e.InstrPerSecond()) * float64(time.Second))
				watched(e)
				s, ok := e.Stopped()
				hit = ok && s.Reason == cg50emu.StopBreakpoint
			}
			r := e.Registers()
			e.RemoveBreakpoint(id)
			fmt.Printf("until %s %v at %.2f pc=%08x r15=%08x sr=%08x vbr=%08x pr=%08x\n", v, hit, ms(), r.PC, r.R[15], r.SR, r.VBR, r.PR)
			e.Continue()
		case "dump":
			// V200DIRECT: ADDR:LEN:FILE, that much memory as it is (LEN in hex too)
			p := strings.SplitN(v, ":", 3)
			a, _ := strconv.ParseUint(p[0], 16, 32)
			n, _ := strconv.ParseUint(p[1], 16, 32)
			buf := make([]byte, n)
			got, err := e.ReadMemory(uint32(a), buf, false)
			if err != nil {
				fmt.Println("dump", p[0], got, err)
			}
			os.WriteFile(p[2], buf[:got], 0o600)
		case "seqname":
			seqName = v
		case "press":
			// a key tap with no settling (for seq)
			r, c, _ := cg50emu.CG100Key(v)
			e.InjectKey(r, c)
		case "launch":
			i, err := e.LoaderIndex(v)
			if err != nil || i < 0 {
				fmt.Println("launch", v, "not in the loader's list", err)
				break
			}
			for _, k := range cg50emu.LoaderKeys(i) {
				tap(e, k)
			}
			fmt.Println("launch", v, "settled", settle(e, 8*time.Second, 1500*time.Millisecond))
		case "home":
			fmt.Println("at HOME", e.AtMainMenu(), "pc", strconv.FormatUint(uint64(e.PC()), 16))
		case "watch":
			// writes to ADDR..ADDR+LEN logged with the writer (debugging)
			as, ns, _ := strings.Cut(v, ":")
			a, _ := strconv.ParseUint(as, 16, 32)
			n, _ := strconv.Atoi(ns)
			e.AddWatchpoint(cg50emu.Watchpoint{Addr: uint32(a), Len: uint32(n), Kind: cg50emu.WatchWrite, Enabled: true})
		case "down", "up":
			// a key held down / let go, nothing run (for wait/shot between)
			r, c, _ := cg50emu.CG100Key(v)
			fmt.Println(k, v, "cyc", e.Cycles())
			if k == "down" {
				e.KeyDown(r, c)
			} else {
				e.KeyUp(r, c)
			}
		case "hold":
			key, msS, _ := strings.Cut(v, ":")
			ms, _ := strconv.Atoi(msS)
			r, c, _ := cg50emu.CG100Key(key)
			e.KeyDown(r, c)
			run(e, time.Duration(ms)*time.Millisecond)
			e.KeyUp(r, c)
			run(e, 300*time.Millisecond)
		default:
			tap(e, s)
		}
		if e == nil {
			continue
		}
		if f := e.Fault(); f != "" {
			fmt.Println("FAULT", f)
			break
		}
	}
	for _, a := range order {
		fmt.Printf("hits %08x %d\n", a, *counts[a])
	}
}

func addBP(e *cg50emu.Emulator, a uint32, n *int) {
	id := e.AddBreakpoint(a)
	e.SetBreakpointCondition(id, func(r *cg50emu.Regs) bool { *n++; return false })
}
