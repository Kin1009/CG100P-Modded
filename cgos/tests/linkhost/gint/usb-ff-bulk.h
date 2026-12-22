#pragma once
#include <gint/usb.h>
extern usb_interface_t const usb_ff_bulk;
int usb_ff_bulk_output(void);
int usb_ff_bulk_input(void);
