#ifndef HASH_I18N_H
#define HASH_I18N_H

/**
 * Loads the texts of the interface in a given language.
 *
 * Must be called once, after IupOpen() and before any widget is created,
 * because IUP reads the texts at the moment they are set.
 *
 * @param language "en" or "fr"; any other value (or NULL) falls back to English
 */
void i18n_init(const char *language);

/**
 * Returns the language loaded by i18n_init().
 *
 * @return "en" or "fr"
 */
const char *i18n_current_language(void);

/**
 * Returns the language of the system, read from the LANG environment variable.
 *
 * Meant as the default for the first launch, before the user has chosen.
 *
 * @return "fr" if LANG starts with "fr" (e.g. "fr_FR.UTF-8"), "en" otherwise
 */
const char *i18n_system_language(void);

/**
 * Returns the text of the interface for a key, in the loaded language.
 *
 * If the key is unknown, the key itself is returned, so a typo is visible on
 * screen. The returned text must not be modified or freed.
 *
 * @param key the name of the text (e.g. "menu.file")
 * @return the translated text
 */
const char *translate(const char *key);

#endif
