#ifndef PL_ENTRY_H_3A10BF20
#define PL_ENTRY_H_3A10BF20

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "marker-2026-1faaf67d"
#define PL_VER "2.2.1"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
