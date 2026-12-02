// What happens when the user clicks a menu item or edits the text.
#include <stdio.h>
#include <stdlib.h>

#include "actions.h"
#include "file.h"

static Ihandle *editor;
static char current_path[4096];      // current opened file
static int is_modified = 0;          // 1 if there are unsaved changes
static int confirm_discard(void);    // defined further down

int on_open(Ihandle *item)
{
    (void)item;          // unused parameter
    if (!confirm_discard()) return IUP_DEFAULT;

    Ihandle *file_dialog = IupFileDlg();
    IupSetAttribute(file_dialog, "DIALOGTYPE", "OPEN");
    IupSetAttribute(file_dialog, "EXTFILTER", "Markdown|*.md|");
    IupPopup(file_dialog, IUP_CENTER, IUP_CENTER);

    // STATUS is -1 when the user cancels
    if (IupGetInt(file_dialog, "STATUS") != -1)
    {
        char *path = IupGetAttribute(file_dialog, "VALUE");
        char *content = file_read(path);

        if (content == NULL) IupMessage("Error", "Could not read the file");
        else
        {
            snprintf(current_path, sizeof(current_path), "%s", path);
            is_modified = 0;
            IupSetStrAttribute(editor, "VALUE", content);
            free(content);
        }
    }

    // path belongs to the dialog: destroy it only after use
    IupDestroy(file_dialog);

    return IUP_DEFAULT;
}

int on_save_as(Ihandle *item)
{
    (void)item;           // unused parameter

    Ihandle *file_dialog = IupFileDlg();
    IupSetAttribute(file_dialog, "DIALOGTYPE", "SAVE");
    IupSetAttribute(file_dialog, "EXTFILTER", "Markdown|*.md|");
    IupPopup(file_dialog, IUP_CENTER, IUP_CENTER);

    if (IupGetInt(file_dialog, "STATUS") != -1)
    {
        char *path = IupGetAttribute(file_dialog, "VALUE");
        char *content = IupGetAttribute(editor, "VALUE");

        if (file_write(path, content) == -1)
        {
            IupMessage("Error", "Could not save the file");
        } else
        {
            snprintf(current_path, sizeof(current_path), "%s", path);
            is_modified = 0;
        }
    }

    IupDestroy(file_dialog);

    return IUP_DEFAULT;
}

int on_save(Ihandle *item)
{
    // No current file yet: behave like "Save as..."
    if (current_path[0] == '\0')
    {
        return on_save_as(item);
    }

    char *content = IupGetAttribute(editor, "VALUE");

    if (file_write(current_path, content) == -1)
    {
        IupMessage("Error", "Could not save the file");
    } else is_modified = 0;

    return IUP_DEFAULT;
}

int on_text_changed(Ihandle *item)
{
    (void)item;
    is_modified = 1;
    return IUP_DEFAULT;
}

/** Returns 1 if it is safe to drop the editor content, 0 to cancel. */
static int confirm_discard(void)
{
    if (!is_modified) return 1;

    const int choice = IupAlarm("Unsaved changes", "Save your changes?",
                                "Save", "Don't save", "Cancel");

    if (choice == 1)
    {
        on_save(NULL);
        return !is_modified;   // still 1 if saving failed or was cancelled
    }

    return choice == 2;
}

int on_close(Ihandle *window)
{
    (void)window;

    if (confirm_discard()) return IUP_DEFAULT;
    else return IUP_IGNORE;
}

int on_quit(Ihandle *item)
{
    (void)item;          // unused parameter
    if (confirm_discard()) return IUP_CLOSE;
    return IUP_DEFAULT;
}

void actions_init(Ihandle *text_editor)
{
    editor = text_editor;
}