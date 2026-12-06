#ifndef HASH_SETTINGS_H
#define HASH_SETTINGS_H

/**
 * Loads the settings file of the user, if it exists.
 *
 * Must be called once, after IupOpen(). At the first launch the file does not
 * exist yet: the settings are then simply empty.
 */
void settings_load(void);

/**
 * Releases the memory kept by the settings.
 *
 * Must be called once, after IupMainLoop() returns and before IupClose().
 */
void settings_cleanup(void);

/**
 * Returns the language chosen by the user.
 *
 * @return "en" or "fr", or NULL if the user never chose one. The text belongs
 *         to IUP and is valid until the next call to settings_set_language().
 */
const char *settings_get_language(void);

/**
 * Remembers the language chosen by the user and writes the settings file.
 *
 * @param language "en" or "fr"
 * @return 0 if the file was written, a negative number otherwise
 */
int settings_set_language(const char *language);

#endif
