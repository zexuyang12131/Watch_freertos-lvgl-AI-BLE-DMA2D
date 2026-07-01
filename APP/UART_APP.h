#ifndef uart_app_h
#define uart_app_h

#include "FRAME.h"
#include "Mytypedef.h"

void Uart1_printf(const char *format,...);
void Uart3_sendhex();
void Spp_progress(Message_t *msg);

#endif