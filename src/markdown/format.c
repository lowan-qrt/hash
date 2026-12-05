// Adds Markdown formatting around the text selected in the editor.
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "format.h"

/**
 * Counts the characters of the word that ends at the cursor.
 *
 * The word starts after the previous space, tab or line break, or at the
 * start of the text. Positions are counted in characters, not in bytes, as
 * IUP does: an accented letter counts for one even if it uses two bytes.
 *
 * @param text the whole content of the editor (UTF-8, null-terminated)
 * @param caret the cursor position, in characters from the start of the text
 * @return the number of characters between the word start and the cursor,
 *         0 if the cursor follows a space or starts the text
 */
static int word_length_before_cursor(const char *text, int caret);

void format_wrap_selection(Ihandle *editor, const char *marker)
{
    // Read the cursor first: with a selection, IUP returns the selection start
    const int caret = IupGetInt(editor, "CARETPOS");

    const char *selected = IupGetAttribute(editor, "SELECTEDTEXT");
    if (selected == NULL) selected = "";

    // Decided now: IUP may reuse the memory of "selected" once the text changes
    const int nothing_selected = selected[0] == '\0';

    if (nothing_selected)
    {
        // Select the word before the cursor, if there is one
        selected = "";
        const char *text = IupGetAttribute(editor, "VALUE");
        if (text == NULL) text = "";

        const int word_length = word_length_before_cursor(text, caret);
        if (word_length > 0)
        {
            IupSetStrf(editor, "SELECTIONPOS", "%d:%d", caret - word_length, caret);
            selected = IupGetAttribute(editor, "SELECTEDTEXT");
            if (selected == NULL) selected = "";
        }
    }

    const size_t marker_size = strlen(marker);

    const size_t size = strlen(selected) + 2 * marker_size + 1;

    char *wrapped = malloc(size);
    if (wrapped == NULL) return;
    snprintf(wrapped, size, "%s%s%s", marker, selected, marker);

    // INSERT replaces the selection, and also works when there is none
    // (SELECTEDTEXT does nothing without a selection)
    IupSetStrAttribute(editor, "INSERT", wrapped);

    if (nothing_selected) IupSetInt(editor, "CARETPOS", caret + (int)marker_size);

    free(wrapped);
}

static int word_length_before_cursor(const char *text, int caret)
{
    // Move to the cursor: a byte starts a character unless it is 10xxxxxx
    size_t caret_byte = 0;
    int char_count = 0;
    while (text[caret_byte] != '\0' && char_count < caret)
    {
        caret_byte++;
        while (((unsigned char)text[caret_byte] & 0xC0) == 0x80) caret_byte++;
        char_count++;
    }

    // Go back to the previous space, tab or line break
    size_t word_start = caret_byte;
    while (word_start > 0 && !isspace((unsigned char)text[word_start - 1])) word_start--;

    // Count the characters of the word
    int length = 0;
    for (size_t i = word_start; i < caret_byte; i++)
    {
        if (((unsigned char)text[i] & 0xC0) != 0x80) length++;
    }

    return length;
}
