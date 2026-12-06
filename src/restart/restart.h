#ifndef HASH_RESTART_H
#define HASH_RESTART_H

/**
 * Asks main() to start the application again once it has closed.
 *
 * It only sets a flag: the caller must also close the application.
 */
void restart_request(void);

/**
 * Tells whether a restart was requested.
 *
 * @return 1 if the application must start again after closing, 0 otherwise
 */
int restart_requested(void);

#endif
