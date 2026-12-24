#pragma once
/* (V200REAL: what link_close() takes off the bus) */
typedef struct {
    struct { int VBSTS; } INTSTS0;
    struct { int word; } INTENB0;
    int BRDYENB, BEMPENB;
    struct { int DPRPU, USBE; } SYSCFG;
} fake_usb_t;
extern fake_usb_t SH7305_USB;
