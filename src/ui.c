// Builds the main window and its widgets.
#include <stddef.h>

#include "actions.h"
#include "preview.h"
#include "theme.h"
#include "ui.h"

// Shortcut modifier: Cmd on macOS, Ctrl elsewhere
#ifdef __APPLE__
#define SHORTCUT(key) iup_XkeySys(key)
#define MOD_NAME      "Cmd"
#else
#define SHORTCUT(key) iup_XkeyCtrl(key)
#define MOD_NAME      "Ctrl"
#endif

/**
 * Runs the file shortcuts (new, open, save, save as) and the edit shortcuts
 * (cut, copy, paste) when their keys are pressed.
 *
 * There is no select all shortcut: IUP reports the physical position of a key
 * (as on a QWERTY keyboard), so Cmd+A would not work on AZERTY keyboards and
 * would take over Cmd+Q there.
 *
 * @param window the main window (unused)
 * @param key the key code, with its modifier bits
 * @return IUP_IGNORE if the key was a shortcut, IUP_DEFAULT otherwise
 */
static int on_shortcut(Ihandle *window, int key);

static int on_shortcut(Ihandle *window, int key)
{
    (void)window;          // unused parameter

    const unsigned int code = (unsigned int)key;

    if (code == SHORTCUT(K_S)) on_save(NULL);
    else if (code == iup_XkeyShift(SHORTCUT(K_S))) on_save_as(NULL);
    else if (code == SHORTCUT(K_O)) on_open(NULL);
    else if (code == SHORTCUT(K_N)) on_new(NULL);
    else if (code == SHORTCUT(K_X)) on_cut(NULL);
    else if (code == SHORTCUT(K_C)) on_copy(NULL);
    else if (code == SHORTCUT(K_V)) on_paste(NULL);
    else return IUP_DEFAULT;
    return IUP_IGNORE;
}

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
    IupSetCallback(window, "K_ANY", (Icallback)(void (*)(void))on_shortcut);
    IupSetCallback(window, "CLOSE_CB", on_close);

    // File menu: built from the inside out (items, list, submenu, bar)
    Ihandle *separator = IupMenuSeparator();
    Ihandle *item_new = IupMenuItem("New\t" MOD_NAME "+N");
    Ihandle *item_open = IupMenuItem("Open\t" MOD_NAME "+O");
    Ihandle *item_save = IupMenuItem("Save\t" MOD_NAME "+S");
    Ihandle *item_save_as = IupMenuItem("Save as...\t" MOD_NAME "+Shift+S");
    Ihandle *item_quit = IupMenuItem("Quit");
    Ihandle *file_list = IupMenu(item_new, item_open, item_save, item_save_as, separator, item_quit, NULL);
    Ihandle *file_menu = IupSubmenu("File", file_list);

    // Edit menu: macOS only handles Cut/Copy/Paste shortcuts through a menu
    Ihandle *edit_separator = IupMenuSeparator();
    Ihandle *item_cut = IupMenuItem("Cut\t" MOD_NAME "+X");
    Ihandle *item_copy = IupMenuItem("Copy\t" MOD_NAME "+C");
    Ihandle *item_paste = IupMenuItem("Paste\t" MOD_NAME "+V");
    Ihandle *item_select_all = IupMenuItem("Select All");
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
