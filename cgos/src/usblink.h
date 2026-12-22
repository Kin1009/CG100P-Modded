/* CG100+ (USB1): the USB cable. Link, HOME's cell after Question: the OS's Select Connection Mode as
   a screen; and, on any screen, a cable put in opens the OS's own Select Connection Mode box, as the OS
   does (usblink.c). */
#pragma once
#include <stdbool.h>

/* Link (HOME cell N); returns at HOME or BACK */
void link_run(void);
/* keywait.c's idle: ms to the next look at the cable (-1: none); a cable just put in */
int usb_idle_next(void);
void usb_idle_step(void);
/* main.c: look for a cable every few seconds while CG100+ runs */
void usb_start(void);
