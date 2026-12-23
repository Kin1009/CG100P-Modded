package cg50emu

// Worst-case caches for code that runs from the add-in's static RAM (tests/latecodetest.py puts this into a copy of the emulator,
// which has no caches of its own): a line of instructions stays as it was first fetched until icbi, and what is written there is
// only in the data cache until ocbwb or ocbp. IC_OFF=1 (environment): the add-in's icbi and ocbwb do nothing, to see that the model
// notices. IcReport prints what happened.

import (
	"fmt"
	"os"
)

const icLo, icHi = 0x08100000, 0x08200000

var icLine [(icHi - icLo) >> 5]*[16]uint16
var icDirty [(icHi - icLo) >> 5]bool
var icFetches, icStale, icUnwritten, icDropped uint64
var icOff = os.Getenv("IC_OFF") != ""

func (m *Memory) icFetch(pc uint32) uint32 {
	icFetches++
	k := (pc - icLo) >> 5
	if icLine[k] == nil {
		var l [16]uint16
		for i := range l {
			l[i] = uint16(m.fetch16x(pc&^31 + uint32(2*i)))
		}
		icLine[k] = &l
		if icDirty[k] {
			icUnwritten++
			if icUnwritten < 6 {
				fmt.Fprintf(os.Stderr, "ICACHE: %08x fetched before it was written back\n", pc)
			}
		}
	}
	op, now := uint32(icLine[k][pc>>1&15]), m.fetch16x(pc)
	if op != now {
		icStale++
		if icStale < 6 {
			fmt.Fprintf(os.Stderr, "ICACHE: %08x stale: %04x, memory has %04x\n", pc, op, now)
		}
	}
	return now
}

func icWrite(va uint32) {
	if va >= icLo && va < icHi {
		icDirty[(va-icLo)>>5] = true
	}
}

// the CPU's cache instructions: 0xA3 ocbp, 0xB3 ocbwb, 0xE3 icbi
func icOp(kind, va uint32) {
	if va < icLo || va >= icHi || icOff {
		return
	}
	if k := (va - icLo) >> 5; kind == 0xE3 {
		icLine[k] = nil
		icDropped++
	} else {
		icDirty[k] = false
	}
}

func IcReport() {
	fmt.Fprintf(os.Stderr, "ICACHE: %d instructions run from static RAM, %d lines dropped by icbi, %d stale, %d before write-back\n",
		icFetches, icDropped, icStale, icUnwritten)
}
