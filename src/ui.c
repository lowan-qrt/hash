// Builds the main window and its widgets.
#include <stddef.h>

#include "actions.h"
#include "preview.h"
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

    Ihandle *preview = IupText();
    preview_init(preview);
    IupSetAttribute(preview, "MULTILINE", "YES");
    IupSetAttribute(preview, "READONLY", "YES");
    IupSetAttribute(preview, "FORMATTING", "YES");
    IupSetAttribute(preview, "EXPAND", "YES");
    IupSetAttribute(preview, "BGCOLOR", THEME_BG);
    IupSetAttribute(preview, "FGCOLOR", THEME_FG);

    Ihandle *split = IupSplit(editor, preview);
    IupSetAttribute(split, "VALUE", "500");

    // A dialog holds a single child
    Ihandle *window = IupDialog(split);
    IupSetAttribute(window, "TITLE", "Hash");
    IupSetAttribute(window, "SIZE", "HALFxHALF");
    IupSetCallback(window, "CLOSE_CB", on_close);

    // File menu: built from the inside out (items, list, submenu, bar)
    Ihandle *separator = IupMenuSeparator();
    Ihandle *item_new = IupMenuItem("New\tCtrl+N");
    Ihandle *item_open = IupMenuItem("Open\tCtrl+O");
    Ihandle *item_save = IupMenuItem("Save\tCtrl+S");
    Ihandle *item_save_as = IupMenuItem("Save as...\tCtrl+Shift+S");
    Ihandle *item_quit = IupMenuItem("Quit");
    Ihandle *file_list = IupMenu(item_new, item_open, item_save, item_save_as, separator, item_quit, NULL);
    Ihandle *file_menu = IupSubmenu("File", file_list);

    // Edit menu: macOS only handles Cut/Copy/Paste shortcuts through a menu
    Ihandle *edit_separator = IupMenuSeparator();
    Ihandle *item_cut = IupMenuItem("Cut\tCtrl+X");
    Ihandle *item_copy = IupMenuItem("Copy\tCtrl+C");
    Ihandle *item_paste = IupMenuItem("Paste\tCtrl+V");
    Ihandle *item_select_all = IupMenuItem("Select All\tCtrl+A");
    Ihandle *edit_list = IupMenu(item_cut, item_copy, item_paste, edit_separator, item_select_all, NULL);
    Ihandle *edit_menu = IupSubmenu("Edit", edit_list);

    Ihandle *menu_bar  = IupMenu(file_menu, edit_menu, NULL);
    IupSetAttributeHandle(window, "MENU", menu_bar);
    IupSetCallback(item_new, "ACTION", on_new);
    IupSetCallback(item_open, "ACTION", on_open);
    IupSetCallback(item_save, "ACTION", on_save);
    IupSetCallback(item_save_as, "ACTION", on_save_as);
    IupSetCallback(item_quit, "ACTION", on_quit);
    IupSetCallback(item_cut, "ACTION", on_cut);
    IupSetCallback(item_copy, "ACTION", on_copy);
    IupSetCallback(item_paste, "ACTION", on_paste);
    IupSetCallback(item_select_all, "ACTION", on_select_all);

    return window;
}
