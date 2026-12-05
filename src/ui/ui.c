// Builds the main window and its widgets.
#include <stddef.h>

#include "actions.h"
#include "markdown/preview.h"
#include "theme/theme.h"
#include "ui.h"

/**
 * Creates the text area where the user types the Markdown.
 *
 * It is given to the actions, which read from and write to it.
 *
 * @return the editor (multiline text area)
 */
static Ihandle *create_editor(void);

/**
 * Creates the read-only panel that displays the rendered Markdown.
 *
 * It is given to the preview, which updates it.
 *
 * @return the preview panel (multiline text area)
 */
static Ihandle *create_preview(void);

/**
 * Creates the menu bar (File, Edit and Format menus) and connects each item to
 * its action.
 *
 * @return the menu bar
 */
static Ihandle *create_menu_bar(void);

/**
 * Creates the toolbar of formatting buttons (bold, italic, strikethrough,
 * code) and connects each button to its action.
 *
 * The buttons never take the keyboard focus: the editor keeps its focus and
 * its selection when a button is clicked.
 *
 * @return the toolbar (horizontal box of buttons)
 */
static Ihandle *create_toolbar(void);

Ihandle *ui_create_main_window(void)
{
    Ihandle *editor = create_editor();
    Ihandle *preview = create_preview();

    Ihandle *split = IupSplit(editor, preview);
    IupSetAttribute(split, "VALUE", "500");

    // A dialog holds a single child: the toolbar above, the split below
    Ihandle *layout = IupVbox(create_toolbar(), split, NULL);

    Ihandle *window = IupDialog(layout);
    IupSetAttribute(window, "TITLE", "Hash");
    IupSetAttribute(window, "SIZE", "HALFxHALF");
    IupSetCallback(window, "CLOSE_CB", on_close);
    IupSetAttributeHandle(window, "MENU", create_menu_bar());

    return window;
}

static Ihandle *create_editor(void)
{
    Ihandle *editor = IupText();
    actions_init(editor);
    // MULTILINE must be set before the window is shown
    IupSetAttribute(editor, "MULTILINE", "YES");
    IupSetAttribute(editor, "EXPAND", "YES");
    IupSetAttribute(editor, "BGCOLOR", THEME_BG);
    IupSetAttribute(editor, "FGCOLOR", THEME_FG);
    IupSetCallback(editor, "VALUECHANGED_CB", on_text_changed);

    return editor;
}

static Ihandle *create_preview(void)
{
    Ihandle *preview = IupText();
    preview_init(preview);
    IupSetAttribute(preview, "MULTILINE", "YES");
    IupSetAttribute(preview, "READONLY", "YES");
    IupSetAttribute(preview, "FORMATTING", "YES");
    IupSetAttribute(preview, "EXPAND", "YES");
    IupSetAttribute(preview, "BGCOLOR", THEME_BG);
    IupSetAttribute(preview, "FGCOLOR", THEME_FG);

    return preview;
}

static Ihandle *create_menu_bar(void)
{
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

    // Format menu
    Ihandle *item_bold = IupMenuItem("Bold\tCtrl+B");
    Ihandle *item_italic = IupMenuItem("Italic\tCtrl+I");
    Ihandle *item_strike = IupMenuItem("Strikethrough");
    Ihandle *item_code = IupMenuItem("Code");
    Ihandle *format_list = IupMenu(item_bold, item_italic, item_strike, item_code, NULL);
    Ihandle *format_menu = IupSubmenu("Format", format_list);

    Ihandle *menu_bar = IupMenu(file_menu, edit_menu, format_menu, NULL);
    IupSetCallback(item_new, "ACTION", on_new);
    IupSetCallback(item_open, "ACTION", on_open);
    IupSetCallback(item_save, "ACTION", on_save);
    IupSetCallback(item_save_as, "ACTION", on_save_as);
    IupSetCallback(item_quit, "ACTION", on_quit);
    IupSetCallback(item_cut, "ACTION", on_cut);
    IupSetCallback(item_copy, "ACTION", on_copy);
    IupSetCallback(item_paste, "ACTION", on_paste);
    IupSetCallback(item_select_all, "ACTION", on_select_all);
    IupSetCallback(item_bold, "ACTION", on_bold);
    IupSetCallback(item_italic, "ACTION", on_italic);
    IupSetCallback(item_strike, "ACTION", on_strike);
    IupSetCallback(item_code, "ACTION", on_code);

    return menu_bar;
}

static Ihandle *create_toolbar(void)
{
    Ihandle *button_bold = IupButton("B");
    Ihandle *button_italic = IupButton("I");
    Ihandle *button_strike = IupButton("S");
    Ihandle *button_code = IupButton("<>");

    IupSetCallback(button_bold, "ACTION", on_bold);
    IupSetCallback(button_italic, "ACTION", on_italic);
    IupSetCallback(button_strike, "ACTION", on_strike);
    IupSetCallback(button_code, "ACTION", on_code);

    // A click must not take the focus (and the selection) away from the editor
    IupSetAttribute(button_bold, "CANFOCUS", "NO");
    IupSetAttribute(button_italic, "CANFOCUS", "NO");
    IupSetAttribute(button_strike, "CANFOCUS", "NO");
    IupSetAttribute(button_code, "CANFOCUS", "NO");

    Ihandle *toolbar = IupHbox(button_bold, button_italic, button_strike, button_code, NULL);
    IupSetAttribute(toolbar, "MARGIN", "5x5");
    IupSetAttribute(toolbar, "GAP", "5");

    return toolbar;
}
