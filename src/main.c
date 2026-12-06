// Entry point: starts IUP, opens the main window and waits until it is closed.
//
#include <stdlib.h>
#include <unistd.h>
#include <iup.h>

#include "i18n/i18n.h"
#include "restart/restart.h"
#include "settings/settings.h"
#include "ui/actions.h"
#include "ui/ui.h"

int main(int argc, char **argv)
{
    // IupOpen may change argv: keep the program name to start again
    char *program = argv[0];

    if (IupOpen(&argc, &argv) == IUP_ERROR) return EXIT_FAILURE;

    // The saved choice wins; at the first launch, or if the saved language is
    // unknown, the language of the system
    settings_load();
    const char *saved_language = settings_get_language();
    i18n_init(i18n_is_supported(saved_language) ? saved_language : i18n_system_language());

    Ihandle *window = ui_create_main_window();
    IupShowXY(window, IUP_CENTER, IUP_CENTER);

    // Blocks here until the window is closed
    IupMainLoop();

    actions_cleanup();
    settings_cleanup();
    const int restart = restart_requested();

    IupClose();

    if (restart)
    {
        char *new_arguments[] = {program, NULL};
        execvp(program, new_arguments);   // replaces this process by a new Hash
        return EXIT_FAILURE;              // only reached if the new one could not start
    }

    return EXIT_SUCCESS;
}
