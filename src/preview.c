// Converts Markdown text into the content of the preview panel.
#include <stdlib.h>
#include <string.h>

#include "md4c/md4c.h"
#include "preview.h"

static Ihandle *preview;             // preview panel, set by preview_init()

/**
 * A text buffer that grows while md4c walks through the Markdown document.
 *
 * It starts empty (text is NULL) and is enlarged by text_buffer_append().
 * The owner must release text with free().
 */
typedef struct
{
    char *text;        // null-terminated content, NULL while nothing was added
    size_t length;     // number of characters in text, without the final '\0'
    size_t capacity;   // number of bytes allocated for text
} TextBuffer;

/**
 * Appends text at the end of a text buffer, growing it when needed.
 *
 * @param buffer the buffer to extend
 * @param text the text to append (not necessarily null-terminated)
 * @param size the number of characters of text to append
 */
static void text_buffer_append(TextBuffer *buffer, const char *text, size_t size);

/**
 * Called by md4c when a block (paragraph, heading, list item...) starts.
 *
 * @param type the kind of block
 * @param detail extra information about the block (unused for now)
 * @param userdata the TextBuffer being built
 * @return 0 to continue parsing
 */
static int render_enter_block(MD_BLOCKTYPE type, void *detail, void *userdata);

/**
 * Called by md4c when a block (paragraph, heading, list item...) ends.
 *
 * @param type the kind of block
 * @param detail extra information about the block (unused for now)
 * @param userdata the TextBuffer being built
 * @return 0 to continue parsing
 */
static int render_leave_block(MD_BLOCKTYPE type, void *detail, void *userdata);

/**
 * Called by md4c when a span (bold, italic, inline code...) starts.
 *
 * @param type the kind of span
 * @param detail extra information about the span (unused for now)
 * @param userdata the TextBuffer being built
 * @return 0 to continue parsing
 */
static int render_enter_span(MD_SPANTYPE type, void *detail, void *userdata);

/**
 * Called by md4c when a span (bold, italic, inline code...) ends.
 *
 * @param type the kind of span
 * @param detail extra information about the span (unused for now)
 * @param userdata the TextBuffer being built
 * @return 0 to continue parsing
 */
static int render_leave_span(MD_SPANTYPE type, void *detail, void *userdata);

/**
 * Called by md4c for each piece of text found inside a block or a span.
 *
 * @param type the kind of text (normal, code, line break...)
 * @param text the text, not null-terminated
 * @param size the number of characters of text
 * @param userdata the TextBuffer being built
 * @return 0 to continue parsing
 */
static int render_text(MD_TEXTTYPE type, const MD_CHAR *text, MD_SIZE size, void *userdata);

static void text_buffer_append(TextBuffer *buffer, const char *text, size_t size)
{
    size_t needed = buffer->length + size + 1;
    size_t new_capacity = buffer->capacity;
    if (needed > buffer->capacity)
    {
        if (buffer->capacity == 0)
        {
            new_capacity = 64;
        }
        while (new_capacity < needed) new_capacity *= 2;
        char *grown = realloc(buffer->text, new_capacity);
        if (grown == NULL) return;
        buffer->text = grown;
        buffer->capacity = new_capacity;
    }
    memcpy(buffer->text + buffer->length, text, size);
    buffer->length += size;
    buffer->text[buffer->length] = '\0';
}

static int render_enter_block(MD_BLOCKTYPE type, void *detail, void *userdata)
{
    (void)detail;

    TextBuffer *buffer = userdata;

    if (type == MD_BLOCK_LI) text_buffer_append(buffer, "- ", 2);

    return 0;
}

static int render_leave_block(MD_BLOCKTYPE type, void *detail, void *userdata)
{
    (void)detail;

    TextBuffer *buffer = userdata;

    if (type == MD_BLOCK_P || type == MD_BLOCK_H || type == MD_BLOCK_LI) text_buffer_append(buffer, "\n", 1);

    return 0;
}

static int render_enter_span(MD_SPANTYPE type, void *detail, void *userdata)
{
    (void)type;
    (void)detail;
    (void)userdata;

    return 0;
}

static int render_leave_span(MD_SPANTYPE type, void *detail, void *userdata)
{
    (void)type;
    (void)detail;
    (void)userdata;

    return 0;
}

static int render_text(MD_TEXTTYPE type, const MD_CHAR *text, MD_SIZE size, void *userdata)
{
    TextBuffer *buffer = userdata;

    if (type == MD_TEXT_BR || type == MD_TEXT_SOFTBR) text_buffer_append(buffer, "\n", 1);
    else text_buffer_append(buffer, text, size);

    return 0;
}

void preview_update(const char *markdown)
{
    // Empty buffer: md4c will fill it through our callbacks
    TextBuffer buffer = {0};
    MD_PARSER parser = {0};

    // Tell md4c which Markdown dialect to read and which function to call for each element
    parser.abi_version = 0;
    parser.flags       = MD_DIALECT_GITHUB;
    parser.enter_block = render_enter_block;
    parser.leave_block = render_leave_block;
    parser.enter_span  = render_enter_span;
    parser.leave_span  = render_leave_span;
    parser.text        = render_text;

    // Reads the whole Markdown; &buffer is handed back to each callback as "userdata"
    md_parse(markdown, strlen(markdown), &parser, &buffer);

    // Show the result in the preview panel (the text is copied, so it can be freed afterwards)
    if (buffer.text != NULL) IupSetStrAttribute(preview, "VALUE", buffer.text);
    else IupSetStrAttribute(preview, "VALUE", "");
    free(buffer.text);
}

void preview_init(Ihandle *text_preview)
{
    preview = text_preview;
}
