#ifndef SWO_H
#define SWO_H
#include <stdint.h>

void swo_init(void);

void swo_sendchar(char c);

void swo_dwt(void);

#endif