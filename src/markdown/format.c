// Adds Markdown formatting around the text selected in the editor.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "format.h"

void format_wrap_selection(Ihandle *editor, const char *marker)
{
    const char *selected = IupGetAttribute(editor, "SELECTEDTEXT");
    if (selected == NULL) selected = "";

    // Decided now: IUP may reuse the memory of "selected" once the text changes
    const int nothing_selected = selected[0] == '\0';

    const size_t marker_size = strlen(marker);

    const size_t size = strlen(selected) + 2 * marker_size + 1;

    char *wrapped = malloc(size);
    if (wrapped == NULL) return;
    snprintf(wrapped, size, "%s%s%s", marker, selected, marker);

    const int caret = IupGetInt(editor, "CARETPOS");
    IupSetStrAttribute(editor, "SELECTEDTEXT", wrapped);

    if (nothing_selected) IupSetInt(editor, "CARETPOS", caret + (int)marker_size);

    free(wrapped);
}
