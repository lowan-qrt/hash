// Loads the texts of the interface in the chosen language and gives them back.
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include <iup.h>

#include "i18n.h"
#include "lang.h"

/**
 * Gives every text of a table to IUP, which keeps them in its dictionary.
 *
 * The texts are static, so IUP can keep pointers to them without copying.
 *
 * @param translations the table to load, ended by an entry with a NULL key
 */
static void load_translations(const Translation *translations);

// Language loaded by i18n_init()
static const char *current_language = "en";

void i18n_init(const char *language)
{
    if (language != NULL && strcmp(language, "fr") == 0)
    {
        current_language = "fr";
        load_translations(lang_fr);
    }
    else
    {
        current_language = "en";
        load_translations(lang_en);
    }
}

int i18n_is_supported(const char *language)
{
    if (language == NULL) return 0;

    return strcmp(language, "en") == 0 || strcmp(language, "fr") == 0;
}

const char *i18n_current_language(void)
{
    return current_language;
}

const char *i18n_system_language(void)
{
    const char *system_language = getenv("LANG");

    if (system_language != NULL && strncmp(system_language, "fr", 2) == 0) return "fr";
    return "en";
}

const char *translate(const char *key)
{
    return IupGetLanguageString(key);
}

static void load_translations(const Translation *translations)
{
    for (size_t i = 0; translations[i].key != NULL; i++)
    {
        IupSetLanguageString(translations[i].key, translations[i].text);
    }
}
