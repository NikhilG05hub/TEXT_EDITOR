#include <stdio.h>
#include <string.h>
#include "text_editor.h"
#include "cursor_navigations.h"

int is_cursor_command(const char *cmd)
{
    const char *names[] = { "sol", "eol", "sof", "eof",
                            "left", "right", "up", "down" };
    int i;

    for (i = 0; i < 8; i++)
        if (strcmp(cmd, names[i]) == 0)
            return 1;
    return 0;
}
int move_cursor(Editor *ed, const char *cmd)
{
    if (ed->cursor_node == NULL)
        return ERR_EMPTY;

    if (strcmp(cmd, "sol") == 0)
    {
        ed->cursor_col = 0;
    }
    else if (strcmp(cmd, "eol") == 0)
    {
        ed->cursor_col = strlen(ed->cursor_node->data);
    }
    else if (strcmp(cmd, "sof") == 0)
    {
        ed->cursor_node = ed->head;
        ed->cursor_line = 1;
        ed->cursor_col  = 0;
    }
    else if (strcmp(cmd, "eof") == 0)
    {
        textNode *temp = ed->head;
        int count = 1;

        while (temp->next != NULL)
        {
            temp = temp->next;
            count++;
        }

        ed->cursor_node = temp;
        ed->cursor_line = count;
        ed->cursor_col  = strlen(temp->data);
    }
    else if (strcmp(cmd, "left") == 0)
    {
        if (ed->cursor_col == 0)
        return ERR_RANGE;

        ed->cursor_col--;
    }
    else if (strcmp(cmd, "right") == 0)
    {
        if (ed->cursor_col >= (int)strlen(ed->cursor_node->data))
            return ERR_RANGE;

        ed->cursor_col++;
    }
    else if (strcmp(cmd, "up") == 0)
    {
        int len;

        if (ed->cursor_node->prev == NULL)
            return ERR_RANGE;

        ed->cursor_node = ed->cursor_node->prev;
        ed->cursor_line--;

        len = strlen(ed->cursor_node->data);
        if (ed->cursor_col > len)
            ed->cursor_col = len;
    }
    else if (strcmp(cmd, "down") == 0)
    {
        int len;

        if (ed->cursor_node->next == NULL)
            return ERR_RANGE;

        ed->cursor_node = ed->cursor_node->next;
        ed->cursor_line++;

        len = strlen(ed->cursor_node->data);
        if (ed->cursor_col > len)
            ed->cursor_col = len;
}
    return SUCCESS;
}