#pragma once
#include <stdbool.h>
typedef struct { bool (*hpowered)(void); void (*hpoweron)(void); void (*hpoweroff)(void); } gint_driver_t;
