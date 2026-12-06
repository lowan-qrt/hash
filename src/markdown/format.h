#ifndef C_PROJECT_FORMAT_H
#define C_PROJECT_FORMAT_H

#include <iup.h>

/**
 * Surrounds the selected text of an editor with a Markdown marker.
 *
 * With the marker "**", the selection "hello" becomes "**hello**".
 *
 * If nothing is selected, the word before the cursor (up to the previous space
 * or line break) is surrounded instead: "one text.|" becomes "one **text.|**".
 * If there is no such word (the cursor follows a space or starts the text),
 * the marker is inserted twice: "|" becomes "**|**". In both cases the cursor
 * ends just before the closing marker, ready to keep typing.
 *
 * The marker must contain only ASCII characters.
 *
 * IUP does not call VALUECHANGED_CB when the program changes the text: the
 * caller must refresh the preview and the title afterwards.
 *
 * @param editor the multiline text area to edit
 * @param marker the Markdown symbols to put on each side ("**", "*", "~~", "`")
 */
void format_wrap_selection(Ihandle *editor, const char *marker);

#endif
