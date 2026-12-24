package cg50emu

// Worst-case caches for the parts of CG100+ (tests/latecodetest.py puts this into a copy of the emulator, which has no caches of its
// own). A part is unpacked at the address the heap gave it and then used at its own (docs/ARCHITECTURE.md): the same memory under two
// addresses, which the caches know as two lines where bit 12 differs. Here a line is never thrown out by itself: what was fetched or
// read at a part's address stays as it was until icbi or ocbp, and what was written is only in the data cache, under the address it was
// written at, until ocbwb or ocbp. IC_LO, IC_HI: the addresses of the parts. IC_OFF=1: the add-in's cache instructions do nothing,
// to see that the model notices. IcReport prints what happened.

import (
	"fmt"
	"os"
	"strconv"
)

func icEnv(name string, def uint64) uint32 {
	if v, err := strconv.ParseUint(os.Getenv(name), 0, 32); err == nil {
		def = v
	}
	return uint32(def)
}

var icLo, icN = icEnv("IC_LO", 0x00680000), icEnv("IC_HI", 0x00A00000) - icEnv("IC_LO", 0x00680000)

type icL [32]byte

// a line of memory under one of the two places the caches have for it
var icCode, icData [DramSize >> 4]*icL
var icDirty [DramSize >> 4]bool
var icFetches, icReads, icStale, icUnwritten, icDropped, icOldData uint64
var icOff = os.Getenv("IC_OFF") != ""
var icIn bool

func icSay(n uint64, f string, a ...any) {
	if n < 6 {
		fmt.Fprintf(os.Stderr, "ICACHE: "+f+"\n", a...)
	}
}

// the place of an address, and where in the memory it is; not ok: no RAM
func (m *Memory) icAt(va uint32) (k, off uint32, ok bool) {
	pa := va & 0x1FFFFFFF
	if m.translated(va) {
		pa = m.mmu.translate(va, false, m.priv()) & 0x1FFFFFFF
	}
	off = pa - DramBase
	return off>>5<<1 | va>>12&1, off, off < DramSize
}

func (m *Memory) icFetch(pc uint32) uint32 {
	k, off, ok := m.icAt(pc)
	if !ok {
		icIn = true
		v := m.fetch16x(pc)
		icIn = false
		return v
	}
	icFetches++
	now := m.dram[off&^31 : off&^31+32]
	if icCode[k] == nil {
		icCode[k] = new(icL)
		copy(icCode[k][:], now)
		if icDirty[k] || icDirty[k^1] {
			icUnwritten++
			icSay(icUnwritten, "%08x fetched before it was written back", pc)
		}
	}
	if o := off & 30; icCode[k][o] != now[o] || icCode[k][o+1] != now[o+1] {
		icStale++
		icSay(icStale, "%08x stale", pc)
	}
	return uint32(now[off&30])<<8 | uint32(now[off&30+1])
}

func (m *Memory) icRead(va, size uint32) {
	k, off, ok := m.icAt(va)
	if !ok || off&31+size > 32 {
		return
	}
	icReads++
	now := m.dram[off&^31 : off&^31+32]
	if icDirty[k^1] {
		icUnwritten++
		icSay(icUnwritten, "%08x read before it was written back", va)
	}
	if icData[k] == nil {
		icData[k] = new(icL)
		copy(icData[k][:], now)
	}
	for i := off & 31; i < off&31+size; i++ {
		if icData[k][i] != now[i] {
			icOldData++
			icSay(icOldData, "%08x: old constants", va)
			break
		}
	}
}

func (m *Memory) icWrite(va uint32) {
	if va-0x8C000000 < DramSize {
		k := (va-0x8C000000)>>5<<1 | va>>12&1
		icDirty[k], icData[k] = true, nil
	} else if va-icLo < icN { // (the core's own packs, unpacked where they are used)
		if k, _, ok := m.icAt(va); ok {
			icDirty[k], icData[k] = true, nil
		}
	}
}

// the CPU's cache instructions: 0x93 ocbi, 0xA3 ocbp, 0xB3 ocbwb, 0xE3 icbi
func (m *Memory) icOp(kind, va uint32) {
	if icOff || va-0xA0000000 < 0x20000000 || va >= 0xE0000000 {
		return
	}
	k, _, ok := m.icAt(va)
	if !ok {
		return
	}
	if kind == 0xE3 {
		if icCode[k] != nil {
			icDropped++
		}
		icCode[k] = nil
		return
	}
	icDirty[k] = false
	if kind != 0xB3 {
		icData[k] = nil
	}
}

func IcReport() {
	fmt.Fprintf(os.Stderr, "ICACHE: %d instructions and %d constants from the parts, %d lines dropped by icbi, %d stale, %d before write-back, %d old constants\n",
		icFetches, icReads, icDropped, icStale, icUnwritten, icOldData)
}
