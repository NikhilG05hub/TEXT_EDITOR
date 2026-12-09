#include<stdio.h>
#include<ctype.h>
#include"text_editor.h"
#include<string.h>
#include<stdlib.h>
void init_editor(Editor *ed)
{
    ed -> head = NULL;
    ed -> tail = NULL;

    ed->clipboard[0] = '\0';
    ed -> cursor_node = NULL;

    ed -> cursor_line =1;
    ed -> cursor_col = 0;

    ed->undo_top = NULL;
    ed->redo_top = NULL;
}
int  insert_text(Editor *ed, char *text)
{
    textNode * newNode = malloc(sizeof(textNode));
    if(newNode == NULL)
    {
        //printf("Memory allocation failed\n");
        return FAILURE;
    }
    if(text == NULL)
    {
        strcpy(newNode -> data ,"\0");
    }
    else
    {
        if(strlen(text)>= DATASIZE)
        {
            free(newNode);
            return FAILURE;
        } 
        strcpy(newNode -> data , text);  
    }
    newNode -> next = NULL;
    newNode -> prev = NULL;
    if (ed->head == NULL)
    {
        ed->head = newNode;
        ed->tail = newNode;
        ed -> cursor_line=1;
    }
    else
    {
        ed->tail->next = newNode;
        newNode->prev = ed->tail;
        ed->tail = newNode;
        ed -> cursor_line =0;

        textNode * temp = ed -> head;
        while (temp != NULL)
        {
            ed ->cursor_line++;
            temp = temp -> next;
        }
    }
    
    ed -> cursor_col = strlen(newNode->data);
    ed -> cursor_node = newNode;

    return SUCCESS;
    

}
void print_document(const Editor *ed)
{
    if (ed == NULL)
        return;

    printf("\nCursor Line = %d\n", ed->cursor_line);
    printf("Cursor Column = %d\n", ed->cursor_col);

    textNode *temp = ed->head;

    int line = 1;

    while (temp != NULL)
    {
        printf("%d. %s\n", line, temp->data);

        temp = temp->next;
        line++;
    }
}
int push(Editor *ed, char *args, int flag,int old_line, int old_col)
{
    Record *newRecord = malloc(sizeof(Record));

    if (newRecord == NULL)
        return FAILURE;

    if (args == NULL)
        args = "";
    if (strlen(args) >= DATASIZE)
    {
        free(newRecord);
        return FAILURE;
    }

    if (flag == 1)
        newRecord->type = OP_INSERT;
    else if (flag == 2)
        newRecord->type = OP_PASTE;
    else
        newRecord->type = OP_DELETE;

    strcpy(newRecord->text, args);

    newRecord->line = ed->cursor_line;
    //newRecord->column = 0;
    if (flag == 1)
    {
        newRecord->column = 0;
    }
    else if (flag == 2)
    {
        newRecord->column = old_col;
    }
    else
    {
        newRecord->column = ed->cursor_col;
    }
    /* Cursor before insertion */
    newRecord->line_before = old_line;
    newRecord->col_before = old_col;

    /* Cursor after insertion */
    newRecord->line_after = ed->cursor_line;
    newRecord->col_after = ed->cursor_col;

    newRecord->next = ed->undo_top;
    ed->undo_top = newRecord;

    return SUCCESS;
}
void print_record(Record *rec)
{
    if (rec == NULL)
    {
        printf("No record found\n");
        return;
    }

    printf("------ RECORD DETAILS ------\n");

    printf("Operation : %s\n",
           rec->type == OP_INSERT ? "INSERT" : "DELETE");

    printf("Line      : %d\n", rec->line);
    printf("Column    : %d\n", rec->column);
    printf("Text      : %s\n", rec->text);

    printf("Before Cursor : Line = %d, Column = %d\n",
           rec->line_before, rec->col_before);

    printf("After Cursor  : Line = %d, Column = %d\n",
           rec->line_after, rec->col_after);
}
/*int  delete_opration(Editor *ed, int place)
{
    if(ed -> head == NULL)
    {
        printf("List is empty\n");
        return FAILURE;
    }
    textNode * temp = ed -> head;
    while(temp -> next != NULL)
    {
        temp = temp -> next;
    }
    int len = strlen(temp -> head);
    if(place < len)
    {
        printf("Give valid size\n");
        return FAILURE;
    }
    for(int i=(len-1);i<(len-place);i--)
    {
        temp->data[i]='\0';
    }
    return SUCCESS;
}*/
/*int delete_operation(Editor *ed, long count)
{
    textNode *line;
    int len, i;

    if (ed->head == NULL)
    {
        printf("List is empty\n");
        return ERR_EMPTY;
    }
    
    line = ed->tail;                 
    len = strlen(line->data);

    if (count > ed->cursor_col)
    {
        return ERR_RANGE;  
    }          

    
    for (i = ed->cursor_col; i <= len; i++)
    {
        line->data[i - count] = line->data[i];
    }
        line->data[i - count] = line->data[i];

   
    return SUCCESS;
}*/


int delete_operation(Editor *ed, long count, char *removed)   /* CHANGED: added char *removed */
{
    textNode *line;
    int len, i;

    if (ed->cursor_node == NULL)
        return ERR_EMPTY;

    line = ed->cursor_node;
    len = strlen(line->data);

    if (count > ed->cursor_col)
        return ERR_RANGE;

    /* NEW: copy the letters that will be deleted */
    for (i = 0; i < count; i++)
    {
        removed[i] = line->data[ed->cursor_col - count + i];
    }
    removed[count] = '\0';

    for (i = ed->cursor_col; i <= len; i++)
    {
        line->data[i - count] = line->data[i];
    }

    ed->cursor_col -= count;
    return SUCCESS;
}
textNode *get_node(Editor *ed, int line)
{
    textNode *temp = ed->head;
    int n = 1;

    while (temp != NULL && n < line)
    {
        temp = temp->next;
        n++;
    }
    return temp;
}
static int insert_into_line(textNode *line, int column, const char *text)
{
    int line_length = strlen(line->data);
    int text_length = strlen(text);
    int i;

    /* the line must not become longer than the buffer */
    if (column < 0 || column > line_length)
    {
        return FAILURE;
    }
    if (line_length + text_length >= DATASIZE)
    {
        return FAILURE;
    }

    /* move the text from the column to the right to make room,
       starting from the right end, the '\0' moves too */
    for (i = line_length; i >= column; i--)
    {
        line->data[i + text_length] = line->data[i];
    }

    /* put the new text into the gap */
    for (i = 0; i < text_length; i++)
    {
        line->data[column + i] = text[i];
    }

    return SUCCESS;
}

static int remove_from_line(textNode *line, int column, int count)
{
    int line_length = strlen(line->data);
    int i;

    if (column < 0 || column + count > line_length)
    {
        return FAILURE;
    }

    /* move the text after the removed part to the left, '\0' included */
    for (i = column + count; i <= line_length; i++)
    {
        line->data[i - count] = line->data[i];
    }

    return SUCCESS;
}
int paste_text(Editor *ed)
{
    int clipboard_length;
    int status;

    /* there must be a current line */
    if (ed == NULL || ed->cursor_node == NULL)
    {
        return ERR_EMPTY;
    }

    /* nothing to paste */
    clipboard_length = strlen(ed->clipboard);
    if (clipboard_length == 0)
    {
        return ERR_NOCLIP;
    }

    status = insert_into_line(ed->cursor_node, ed->cursor_col, ed->clipboard);
    if (status != SUCCESS)
    {
        return ERR_TOOLONG;
    }

    /* the cursor goes after the pasted text */
    ed->cursor_col += clipboard_length;

    return SUCCESS;
}
int undo_Oper(Editor *ed)
{
    Record *rec;
    textNode *node;
    int len, rlen, i;

    if (ed->undo_top == NULL)
        return ERR_EMPTY;                 /* nothing to undo */

    rec = ed->undo_top;                   /* look, do not remove yet */

    if (rec->type == OP_INSERT)
    {
        node = ed->tail;                  /* the inserted line is the last one */
        if (node == NULL)
            return FAILURE;

        if (node->prev == NULL)           /* it was the only line */
        {
            ed->head = NULL;
            ed->tail = NULL;
        }
        else
        {
            ed->tail = node->prev;
            ed->tail->next = NULL;
        }
        free(node);
    }
    else if (rec->type == OP_DELETE)
    {
        node = get_node(ed, rec->line);
        if (node == NULL)
            return FAILURE;

        len  = strlen(node->data);
        rlen = strlen(rec->text);
        if (len + rlen >= DATASIZE)
            return FAILURE;

        /* slide the text right, from the right end, including '\0' */
        for (i = len; i >= rec->column; i--)
            node->data[i + rlen] = node->data[i];

        /* put the saved text into the gap */
        for (i = 0; i < rlen; i++)
            node->data[rec->column + i] = rec->text[i];
    }
    else if (rec->type == OP_PASTE)
    {
        node = get_node(ed, rec->line);
        if (node == NULL)
        {
            return FAILURE;
        }

        if (remove_from_line(node, rec->column, (int)strlen(rec->text)) != SUCCESS)
        {
            return FAILURE;
        }
    }

    ed->cursor_line = rec->line_before;
    ed->cursor_col  = rec->col_before;
    ed->cursor_node = get_node(ed, ed->cursor_line); 

    /* move the record: undo stack -> redo stack */
    ed->undo_top = rec->next;
    rec->next = ed->redo_top;
    ed->redo_top = rec;

    return SUCCESS;
}
int redo_Oper(Editor *ed)
{
    Record *rec;
    textNode *node;
    int len, rlen, i;

    if (ed->redo_top == NULL)
        return ERR_EMPTY;                 /* nothing to redo */

    rec = ed->redo_top;

    if (rec->type == OP_INSERT)
    {
        if (insert_text(ed, rec->text) != SUCCESS)
            return FAILURE;
    }
    else if (rec->type == OP_DELETE)
    {
        node = get_node(ed, rec->line);
        if (node == NULL)
            return FAILURE;

        len  = strlen(node->data);
        rlen = strlen(rec->text);
        if (rec->column + rlen > len)
            return FAILURE;

        for (i = rec->column + rlen; i <= len; i++)
            node->data[i - rlen] = node->data[i];
    }
    else if (rec->type == OP_PASTE)
    {
        node = get_node(ed, rec->line);
        if (node == NULL)
        {
            return FAILURE;
        }

        if (insert_into_line(node, rec->column, rec->text) != SUCCESS)
        {
            return FAILURE;
        }
    }

    ed->cursor_line = rec->line_after;
    ed->cursor_col  = rec->col_after;
       ed->cursor_node = get_node(ed, ed->cursor_line);

    /* move the record: redo stack -> undo stack */
    ed->redo_top = rec->next;
    rec->next = ed->undo_top;
    ed->undo_top = rec;

    return SUCCESS;
}
void clear_stack(Record **top)
{
    Record *temp;
    while (*top != NULL)
    {
        temp = *top;          /* remember the top record */
        *top = temp->next;    /* move the top down one */
        free(temp);           /* free the old top */
    }
}
void print_cursor(const Editor *ed)
{
    printf("Cursor position: Line %d, Column %d\n",
           ed->cursor_line, ed->cursor_col);
}
int copy_text(Editor *ed, long start, long end)
{
    textNode *line;
    int len, count, i;

    if (ed == NULL || ed->cursor_node == NULL)
        return ERR_EMPTY;

    line = ed->cursor_node;
    len = strlen(line->data);

    if (start < 0 || end <= start || end > len)
        return ERR_RANGE;

    count = end - start;

    for (i = 0; i < count; i++)
        ed->clipboard[i] = line->data[start + i];

    ed->clipboard[count] = '\0';

    return SUCCESS;
}
int find_text(Editor *ed, char *str)
{
    if (ed == NULL || ed->head == NULL)
        return ERR_EMPTY;

    if (str == NULL || str[0] == '\0')
        return FAILURE;

    textNode *temp = ed->head;

    while (temp != NULL)
    {
        if (strstr(temp->data, str) != NULL)
        {
            return SUCCESS;
        }

        temp = temp->next;
    }

    return FAILURE;
}
// logic to replace the old and new code
int replace_text(Editor *ed, char *str, char *str2)
{
    if(ed -> head == NULL)
        return ERR_EMPTY;
    else if(str[0]=='\0' || str2[0]=='\0')
        return FAILURE;
    textNode *temp = ed->head;
    int flag;
    while (temp != NULL)
    {
        if (strstr(temp->data, str) != NULL)
        {
            
            flag=1;
            break;
        }

        temp = temp->next;
    }
    if(flag ==0)
    {
        return FAILURE;
    }
    return SUCCESS;
}
int cut_text(Editor *ed, long start, long end)
{
    textNode *line;
    int len, count, i;
    int rc;

    rc = copy_text(ed, start, end);     // checks everything  fills in the clipboard or not  
    if (rc != SUCCESS)
        return rc;

    line = ed->cursor_node;
    len = strlen(line->data);
    count = end - start;

    /* slide everything from 'end' onward left by count, including '\0' */
    for (i = end; i <= len; i++)
        line->data[i - count] = line->data[i];

    ed->cursor_col = start;

    return SUCCESS;
}