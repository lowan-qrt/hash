// What happens when the user clicks a menu item or edits the text.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "actions.h"
#include "file/file.h"
#include "i18n/i18n.h"
#include "markdown/format.h"
#include "markdown/preview.h"
#include "restart/restart.h"
#include "settings_dialog.h"

static Ihandle *editor;
static char current_path[4096];      // current opened file
static int is_modified = 0;          // 1 if the text differs from the saved one
static char *saved_content = NULL;   // text of the last open/save, NULL = empty

/**
 * Asks to save unsaved changes before the editor content is dropped.
 *
 * @return 1 if it is safe to continue, 0 if the user cancelled
 */
static int confirm_discard(void);

/**
 * Keeps a copy of the text that matches the file on disk.
 *
 * on_text_changed compares the editor with this copy to know whether there
 * are unsaved changes. The previous copy is freed. If the memory cannot be
 * allocated, the saved text is considered empty.
 *
 * @param content the text just opened or saved (NULL is treated as empty)
 */
static void remember_saved_content(const char *content);

/**
 * Shows the opened file name in the window title, prefixed by "*" if modified.
 */
static void update_title(void);

int on_new(Ihandle *item)
{
    (void)item;          // unused parameter
    if (!confirm_discard()) return IUP_DEFAULT;

    IupSetAttribute(editor, "VALUE", "");
    remember_saved_content("");
    preview_update("");
    current_path[0] = '\0';
    is_modified = 0;
    update_title();
    return IUP_DEFAULT;
}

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

        if (content == NULL) IupMessage(translate("error.title"), translate("error.read_failed"));
        else
        {
            snprintf(current_path, sizeof(current_path), "%s", path);
            is_modified = 0;
            update_title();
            preview_update(content);
            IupSetStrAttribute(editor, "VALUE", content);
            remember_saved_content(content);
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
            IupMessage(translate("error.title"), translate("error.save_failed"));
        } else
        {
            snprintf(current_path, sizeof(current_path), "%s", path);
            is_modified = 0;
            remember_saved_content(content);
            update_title();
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
        IupMessage(translate("error.title"), translate("error.save_failed"));
    } else
    {
        is_modified = 0;
        remember_saved_content(content);
        update_title();
    }

    return IUP_DEFAULT;
}

int on_cut(Ihandle *item)
{
    (void)item;
    IupSetAttribute(editor, "CLIPBOARD", "CUT");
    on_text_changed(item);
    return IUP_DEFAULT;
}

int on_copy(Ihandle *item)
{
    (void)item;
    IupSetAttribute(editor, "CLIPBOARD", "COPY");
    return IUP_DEFAULT;
}

int on_paste(Ihandle *item)
{
    (void)item;
    IupSetAttribute(editor, "CLIPBOARD", "PASTE");
    on_text_changed(item);
    return IUP_DEFAULT;
}

int on_select_all(Ihandle *item)
{
    (void)item;
    IupSetAttribute(editor, "SELECTION", "ALL");
    return IUP_DEFAULT;
}

int on_bold(Ihandle *item)
{
    format_wrap_selection(editor, "**");
    on_text_changed(item);
    return IUP_DEFAULT;
}

int on_italic(Ihandle *item)
{
    format_wrap_selection(editor, "*");
    on_text_changed(item);
    return IUP_DEFAULT;
}

int on_strike(Ihandle *item)
{
    format_wrap_selection(editor, "~~");
    on_text_changed(item);
    return IUP_DEFAULT;
}

int on_code(Ihandle *item)
{
    format_wrap_selection(editor, "`");
    on_text_changed(item);
    return IUP_DEFAULT;
}

int on_text_changed(Ihandle *item)
{
    (void)item;          // unused parameter

    const char *current_content = IupGetAttribute(editor, "VALUE");
    if (current_content == NULL) current_content = "";

    const char *saved_text = saved_content;
    if (saved_text == NULL) saved_text = "";

    const int was_modified = is_modified;
    is_modified = strcmp(current_content, saved_text) != 0;

    if (is_modified != was_modified) update_title();

    preview_update(current_content);
    return IUP_DEFAULT;
}

static int confirm_discard(void)
{
    if (!is_modified) return 1;

    const int choice = IupAlarm(translate("dialog.unsaved_title"), translate("dialog.unsaved_question"),
                                translate("dialog.save"), translate("dialog.discard"), translate("dialog.cancel"));

    if (choice == 1)
    {
        on_save(NULL);
        return !is_modified;   // still 1 if saving failed or was cancelled
    }

    return choice == 2;
}

static void remember_saved_content(const char *content)
{
    free(saved_content);

    if (content == NULL) content = "";

    const size_t size = strlen(content) + 1;
    saved_content = malloc(size);

    if (saved_content != NULL) memcpy(saved_content, content, size);
}

static void update_title(void)
{
    Ihandle *window = IupGetDialog(editor);

    const char *name = translate("title.untitled");
    if (current_path[0] != '\0')
    {
        const char *slash = strrchr(current_path, '/');
        name = slash ? slash + 1 : current_path;
    }

    const char *prefix = is_modified ? "* " : "";
    IupSetfAttribute(window, "TITLE", "%s%s - Hash", prefix, name);
}

int on_close(Ihandle *window)
{
    (void)window;

    if (confirm_discard()) return IUP_DEFAULT;
    else return IUP_IGNORE;
}

int on_settings(Ihandle *item)
{
    (void)item;

    const int restart = settings_dialog_show(IupGetDialog(editor));
    if (restart && confirm_discard())
    {
        restart_request();
        return IUP_CLOSE;
    }

    return IUP_DEFAULT;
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

void actions_cleanup(void)
{
    free(saved_content);
    saved_content = NULL;
}
