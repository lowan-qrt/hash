// Saves and reads the choices of the user in a settings file.
#include <stddef.h>

#include <iup.h>
#include <iup_config.h>

#include "settings.h"

// The name of the file, the group and the key of the language in the file
#define SETTINGS_APP_NAME "hash"
#define SETTINGS_GROUP "Settings"
#define SETTINGS_LANGUAGE_KEY "Language"

// IUP object that holds the settings, in memory and in the file
static Ihandle *config = NULL;

void settings_load(void)
{
    config = IupConfig();
    IupSetAttribute(config, "APP_NAME", SETTINGS_APP_NAME);

    // Fails when the file does not exist (first launch): the settings stay empty
    IupConfigLoad(config);
}

void settings_cleanup(void)
{
    if (config != NULL) IupDestroy(config);
    config = NULL;
}

const char *settings_get_language(void)
{
    if (config == NULL) return NULL;
    return IupConfigGetVariableStr(config, SETTINGS_GROUP, SETTINGS_LANGUAGE_KEY);
}

int settings_set_language(const char *language)
{
    if (config == NULL) return -1;

    IupConfigSetVariableStr(config, SETTINGS_GROUP, SETTINGS_LANGUAGE_KEY, language);
    return IupConfigSave(config);
}
