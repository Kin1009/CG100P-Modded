#pragma once
#include <stdint.h>
typedef struct {
    struct { int VBSTS; } INTSTS0;
    struct { uint16_t DPRPU, USBE; } SYSCFG;            /* on the bus; the module's own power */
    struct { uint16_t word; } INTENB0;
    uint16_t BRDYENB, BEMPENB;
} fake_usb_t;
extern fake_usb_t SH7305_USB;
