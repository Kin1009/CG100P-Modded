#pragma once
typedef struct { int ms; } timeout_t;
static inline timeout_t timeout_make_ms(int ms) { return (timeout_t){ ms }; }
