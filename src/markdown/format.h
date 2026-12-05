#ifndef C_PROJECT_FORMAT_H
#define C_PROJECT_FORMAT_H

#include <iup.h>

/**
 * Surrounds the selected text of an editor with a Markdown marker.
 *
 * With the marker "**", the selection "hello" becomes "**hello**". If nothing
 * is selected, the marker is inserted twice and the cursor is placed between
 * the two. The marker must contain only ASCII characters.
 *
 * IUP does not call VALUECHANGED_CB when the program changes the text: the
 * caller must refresh the preview and the title afterwards.
 *
 * @param editor the multiline text area to edit
 * @param marker the Markdown symbols to put on each side ("**", "*", "~~", "`")
 */
void format_wrap_selection(Ihandle *editor, const char *marker);

#endif
