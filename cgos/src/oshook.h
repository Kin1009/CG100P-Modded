/* V1PWR: CG100+'s power-off outside CG100+ too, through the Casio Unlocked OS
   image's hook (cu-loader src/blob/hooks.S; hook/offhook.c) */
#pragma once
#include <stdint.h>
#include <stdbool.h>

/* the payload (offhook_bin.c, built by hook/build.sh) */
extern uint8_t const offhook_bin[];
extern uint32_t const offhook_len, offhook_need, offhook_entry;

/* the OS image has the hook table (layout 1, this OS version's, power-off in
   it). The simulator: SIM_OSHOOK set */
bool oshook_present(void);

/* \\fls0\CUHOOKS.BIN as Power-off Effect wants it: CG100+ or Off (with the
   extras) the payload with that mode; Casio (or the extras off) no file.
   Written or deleted only when it differs (the header and its sum), and only
   when the image has the hook. At start and when the setting changes. */
void oshook_sync(void);

/* the file's bytes for a mode (1 the picture, 0 black) into buf (oshook_size()
   bytes); for the tests too */
int oshook_size(void);
void oshook_build(uint8_t *buf, int mode);
