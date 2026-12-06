// Remembers that the application must start again after closing.
#include "restart.h"

// Set to 1 by restart_request()
static int requested = 0;

void restart_request(void)
{
    requested = 1;
}

int restart_requested(void)
{
    return requested;
}
