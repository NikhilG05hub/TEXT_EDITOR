
#ifndef TEXT_OPS_H
#define TEXT_OPS_H

#include "text_editor.h"

void init_editor(Editor *ed);

int insert_text(Editor *ed, const char *text);

void print_document(const Editor *ed);

int push(Editor *ed, char *args, int flag,int old_line, int old_col);

void print_record(Record *rec);

int delete_operation(Editor *ed, long count, char *removed);

int redo_Oper(Editor *ed);

int undo_Oper(Editor *ed);

void clear_stack(Record **top);

textNode *get_node(Editor *ed, int line);

void print_cursor(const Editor *ed);

int copy_text(Editor *ed, long start, long end);

int find_text(Editor *ed, char *str);

int replace_text(Editor *ed, char *str, char *str2);

int cut_text(Editor *ed, long start, long end);

static int read_range_arguments(char *args, long *start_pos, long *end_pos);

int paste_text(Editor *ed);


#endif
