#include "http.h"

void log_exit(const char *message)
{
    write(2, message, strlen(message));
    write(2, "\n", 1);
    exit(1);
}