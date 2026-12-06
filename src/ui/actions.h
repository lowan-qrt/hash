#ifndef HASH_ACTIONS_H
#define HASH_ACTIONS_H

#include <iup.h>

/**
 * Stores the text editor widget that the actions read from and write to.
 *
 * Must be called once, before any callback can fire.
 *
 * @param text_editor the multiline text area of the main window
 */
void actions_init(Ihandle *text_editor);

/**
 * Releases the memory kept by the actions (the copy of the saved text).
 *
 * Must be called once, after IupMainLoop() returns, when no callback can fire
 * anymore.
 */
void actions_cleanup(void);

/**
 * Empties the editor and forgets the current file.
 *
 * Asks to save unsaved changes first. IUP calls it when "New" is clicked.
 *
 * @param item the menu item (unused)
 * @return IUP_DEFAULT
 */
int on_new(Ihandle *item);

/**
 * Shows the file dialog and loads the chosen Markdown file into the editor.
 *
 * Asks to save unsaved changes first. IUP calls it when "Open" is clicked.
 *
 * @param item the menu item (unused)
 * @return IUP_DEFAULT
 */
int on_open(Ihandle *item);

/**
 * Saves into the current file, or asks for a path if there is none.
 *
 * @param item the menu item (unused)
 * @return IUP_DEFAULT
 */
int on_save(Ihandle *item);

/**
 * Asks for a path and saves the editor content into it.
 *
 * @param item the menu item (unused)
 * @return IUP_DEFAULT
 */
int on_save_as(Ihandle *item);

/**
 * Shows the settings window. If the user changed the language and chose to
 * restart, closes the application (unless the user cancels the question about
 * unsaved changes); main() then starts it again.
 *
 * @param item the menu item (unused)
 * @return IUP_CLOSE to restart, IUP_DEFAULT otherwise
 */
int on_settings(Ihandle *item);

/**
 * Closes the application, unless the user cancels.
 *
 * @param item the menu item (unused)
 * @return IUP_CLOSE to quit, IUP_DEFAULT to keep running
 */
int on_quit(Ihandle *item);

/**
 * Window close button and Cmd+Q: keeps the window open if the user cancels.
 *
 * @param window the main window (unused)
 * @return IUP_DEFAULT to close the window, IUP_IGNORE to keep it open
 */
int on_close(Ihandle *window);

/**
 * Cuts the selected text of the editor into the clipboard.
 *
 * Needed because the application has no native Edit menu, so macOS does not
 * handle Cmd+X by itself.
 *
 * @param item the menu item (unused)
 * @return IUP_DEFAULT
 */
int on_cut(Ihandle *item);

/**
 * Copies the selected text of the editor into the clipboard.
 *
 * @param item the menu item (unused)
 * @return IUP_DEFAULT
 */
int on_copy(Ihandle *item);

/**
 * Inserts the clipboard text into the editor, replacing the selection.
 *
 * @param item the menu item (unused)
 * @return IUP_DEFAULT
 */
int on_paste(Ihandle *item);

/**
 * Selects all the text of the editor.
 *
 * @param item the menu item (unused)
 * @return IUP_DEFAULT
 */
int on_select_all(Ihandle *item);

/**
 * Puts the selected text in bold: surrounds it with "**".
 *
 * Refreshes the preview and the title afterwards, because IUP does not call
 * VALUECHANGED_CB for changes made by the program.
 *
 * @param item the menu item or the toolbar button (unused)
 * @return IUP_DEFAULT
 */
int on_bold(Ihandle *item);

/**
 * Puts the selected text in italic: surrounds it with "*".
 *
 * @param item the menu item or the toolbar button (unused)
 * @return IUP_DEFAULT
 */
int on_italic(Ihandle *item);

/**
 * Strikes through the selected text: surrounds it with "~~".
 *
 * @param item the menu item or the toolbar button (unused)
 * @return IUP_DEFAULT
 */
int on_strike(Ihandle *item);

/**
 * Formats the selected text as inline code: surrounds it with "`".
 *
 * @param item the menu item or the toolbar button (unused)
 * @return IUP_DEFAULT
 */
int on_code(Ihandle *item);

/**
 * Called each time the text changes: updates the modified state and the preview.
 *
 * The content counts as modified only if it differs from the last saved text,
 * so undoing a change removes the "*" from the title. Cut and paste call it
 * themselves, because IUP does not for changes made by the program.
 *
 * @param item the text area (unused)
 * @return IUP_DEFAULT
 */
int on_text_changed(Ihandle *item);

#endif
