// Builds the main window and its widgets.
#include <stddef.h>

#include "actions.h"
#include "theme.h"
#include "ui.h"

Ihandle *ui_create_main_window(void)
{
    Ihandle *editor = IupText();
    actions_init(editor);
    // MULTILINE must be set before the window is shown
    IupSetAttribute(editor, "MULTILINE", "YES");
    IupSetAttribute(editor, "EXPAND", "YES");
    IupSetAttribute(editor, "BGCOLOR", THEME_BG);
    IupSetAttribute(editor, "FGCOLOR", THEME_FG);
    IupSetCallback(editor, "VALUECHANGED_CB", on_text_changed);

    // A dialog holds a single child
    Ihandle *window = IupDialog(editor);
    IupSetAttribute(window, "TITLE", "Hash");
    IupSetAttribute(window, "SIZE", "HALFxHALF");
    IupSetCallback(window, "CLOSE_CB", on_close);

    // File menu: built from the inside out (items, list, submenu, bar)
    Ihandle *separator = IupMenuSeparator();
    Ihandle *item_new = IupMenuItem("New");
    Ihandle *item_open = IupMenuItem("Open");
    Ihandle *item_save = IupMenuItem("Save");
    Ihandle *item_save_as = IupMenuItem("Save as...");
    Ihandle *item_quit = IupMenuItem("Quit");
    Ihandle *file_list = IupMenu(item_new, item_open, item_save, item_save_as, separator, item_quit, NULL);
    Ihandle *file_menu = IupSubmenu("File", file_list);
    Ihandle *menu_bar  = IupMenu(file_menu, NULL);
    IupSetAttributeHandle(window, "MENU", menu_bar);
    IupSetCallback(item_new, "ACTION", on_new);
    IupSetCallback(item_open, "ACTION", on_open);
    IupSetCallback(item_save, "ACTION", on_save);
    IupSetCallback(item_save_as, "ACTION", on_save_as);
    IupSetCallback(item_quit, "ACTION", on_quit);

    return window;
}
