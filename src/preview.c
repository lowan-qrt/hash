// Converts Markdown text into the content of the preview panel.
#include "preview.h"
#include "theme.h"

static Ihandle *preview;             // preview panel, set by preview_init()

void preview_update(const char *markdown)
{
    // IUP converts the Markdown itself (titles, bold, italic, lists, code)
    IupSetStrAttribute(preview, "MARKDOWNVALUE", markdown);
    // The conversion resets the text color: put it back
    IupSetAttribute(preview, "FGCOLOR", THEME_FG);
}

void preview_init(Ihandle *text_preview)
{
    preview = text_preview;
}