// The settings window: choice of the language of the interface.
#include <stddef.h>
#include <string.h>

#include "i18n/i18n.h"
#include "settings/settings.h"
#include "settings_dialog.h"

// Language codes, in the same order as the items of the list
static const char *const language_codes[] = {"en", "fr"};

// Set to 1 when the user clicks OK
static int accepted = 0;

/**
 * Remembers that the user clicked OK and closes the settings window.
 *
 * @param button the OK button (unused)
 * @return IUP_CLOSE
 */
static int on_ok(Ihandle *button);

/**
 * Closes the settings window without remembering anything.
 *
 * @param button the Cancel button (unused)
 * @return IUP_CLOSE
 */
static int on_cancel(Ihandle *button);

int settings_dialog_show(Ihandle *parent)
{
    accepted = 0;

    Ihandle *language_label = IupLabel(translate("settings.language"));
    Ihandle *language_list = IupList();
    IupSetAttribute(language_list, "DROPDOWN", "YES");
    IupSetAttribute(language_list, "1", "English");
    IupSetAttribute(language_list, "2", "Français");
    const int current_index = strcmp(i18n_current_language(), "fr") == 0 ? 2 : 1;
    IupSetInt(language_list, "VALUE", current_index);

    Ihandle *button_ok = IupButton(translate("dialog.ok"));
    Ihandle *button_cancel = IupButton(translate("dialog.cancel"));
    IupSetCallback(button_ok, "ACTION", on_ok);
    IupSetCallback(button_cancel, "ACTION", on_cancel);

    Ihandle *language_row = IupHbox(language_label, language_list, NULL);
    IupSetAttribute(language_row, "ALIGNMENT", "ACENTER");
    IupSetAttribute(language_row, "GAP", "10");

    Ihandle *button_row = IupHbox(IupFill(), button_ok, button_cancel, NULL);
    IupSetAttribute(button_row, "GAP", "5");

    Ihandle *content = IupVbox(language_row, button_row, NULL);
    IupSetAttribute(content, "MARGIN", "15x15");
    IupSetAttribute(content, "GAP", "15");

    Ihandle *dialog = IupDialog(content);
    IupSetStrAttribute(dialog, "TITLE", translate("settings.title"));
    IupSetAttributeHandle(dialog, "PARENTDIALOG", parent);
    IupSetAttribute(dialog, "RESIZE", "NO");
    IupSetAttributeHandle(dialog, "DEFAULTENTER", button_ok);
    IupSetAttributeHandle(dialog, "DEFAULTESC", button_cancel);

    IupPopup(dialog, IUP_CENTERPARENT, IUP_CENTERPARENT);

    // The list item chosen, read before the window is destroyed (1 = first item)
    const int chosen_index = IupGetInt(language_list, "VALUE");
    IupDestroy(dialog);

    if (!accepted) return 0;

    const char *chosen_language = language_codes[chosen_index - 1];
    if (strcmp(chosen_language, i18n_current_language()) == 0) return 0;

    if (settings_set_language(chosen_language) < 0)
    {
        IupMessage(translate("error.title"), translate("error.settings_failed"));
        return 0;
    }

    const int choice = IupAlarm(translate("settings.restart_title"),
                                translate("settings.restart_question"),
                                translate("settings.restart_now"),
                                translate("settings.later"), NULL);
    return choice == 1;
}

static int on_ok(Ihandle *button)
{
    (void)button;
    accepted = 1;
    return IUP_CLOSE;
}

static int on_cancel(Ihandle *button)
{
    (void)button;
    return IUP_CLOSE;
}
