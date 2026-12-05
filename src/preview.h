#ifndef C_PROJECT_PREVIEW_H
#define C_PROJECT_PREVIEW_H

#include <iup.h>

/**
 * Stores the text widget that displays the rendered Markdown.
 *
 * Must be called once, before preview_update().
 *
 * @param text_preview the read-only multiline text area of the preview panel
 */
void preview_init(Ihandle *text_preview);

/**
 * Parses a Markdown text and shows the result in the preview panel.
 *
 * An empty or NULL text clears the panel: IUP ignores an empty Markdown text
 * and would leave the previous preview displayed.
 *
 * @param markdown the null-terminated Markdown text (the editor content)
 */
void preview_update(const char *markdown);

#endif
