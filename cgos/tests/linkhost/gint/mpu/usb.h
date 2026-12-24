#pragma once
#include <stdint.h>
/* SYSCFG as on the calculator: SCKE 0x400, HSE 0x80, DPRPU (the pull-up: a computer sees a device) 0x10, USBE 0x01 */
typedef union { uint16_t word; struct { uint16_t USBE: 1, : 3, DPRPU: 1, DRPD: 1, DCFM: 1, HSE: 1, : 2, SCKE: 1; }; } fake_syscfg_t;
typedef struct { fake_syscfg_t SYSCFG; struct { uint16_t word; } INTENB0; uint16_t BRDYENB, BEMPENB; struct { int VBSTS; } INTSTS0; } fake_usb_t;
extern fake_usb_t SH7305_USB;
