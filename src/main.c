// Entry point: starts IUP, opens the main window and waits until it is closed.
//
#include <stdlib.h>
#include <iup.h>

#include "i18n/i18n.h"
#include "settings/settings.h"
#include "ui/actions.h"
#include "ui/ui.h"

int main(int argc, char **argv)
{
    if (IupOpen(&argc, &argv) == IUP_ERROR) return EXIT_FAILURE;

    // The saved choice wins; at the first launch, the language of the system
    settings_load();
    const char *saved_language = settings_get_language();
    i18n_init(saved_language != NULL ? saved_language : i18n_system_language());

    Ihandle *window = ui_create_main_window();
    IupShowXY(window, IUP_CENTER, IUP_CENTER);

    // Blocks here until the window is closed
    IupMainLoop();

    actions_cleanup();
    settings_cleanup();

    IupClose();

    return EXIT_SUCCESS;
}
