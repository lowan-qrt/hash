#ifndef HASH_SETTINGS_DIALOG_H
#define HASH_SETTINGS_DIALOG_H

#include <iup.h>

/**
 * Shows the settings window and waits until it is closed.
 *
 * If the user changes the language, it is saved and the user is asked whether
 * to restart the application now to apply it.
 *
 * @param parent the window to center the settings window on
 * @return 1 if the language changed and the user chose to restart now, 0 otherwise
 */
int settings_dialog_show(Ihandle *parent);

#endif
