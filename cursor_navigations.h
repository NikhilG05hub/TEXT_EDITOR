#ifndef CURSOR_NAVIGATIONS_H
#define CURSOR_NAVIGATIONS_H

#include "text_editor.h"

int is_cursor_command(const char *cmd);
int move_cursor(Editor *ed, const char *cmd);

#endif