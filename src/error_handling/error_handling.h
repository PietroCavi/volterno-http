#ifndef __ERROR_HANDLING_CAVI__
#define __ERROR_HANDLING_CAVI__

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>

void send_error(int sock, const char *status_line);
void throw_error(char* error_msg);
void log_error(char* error_msg);

#endif
