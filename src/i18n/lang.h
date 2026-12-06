#ifndef HASH_LANG_H
#define HASH_LANG_H

// One text of the interface: its key and its translation
typedef struct
{
    const char *key;
    const char *text;
} Translation;

/**
 * Texts of the interface in English, ended by an entry with a NULL key.
 */
extern const Translation lang_en[];

/**
 * Texts of the interface in French, ended by an entry with a NULL key.
 */
extern const Translation lang_fr[];

#endif
