#include "text_editor.h"
#include "text_Ops.h"
#include "cursor_navigations.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void display_menu(void)
{
    printf("-----------------------------------------------------------\n");
    printf("                  TEXT EDITOR v1.0\n");
    printf("-----------------------------------------------------------\n");
    printf("Text Editor Commands:\n");
    printf("\n Editing\n");
    printf("  1. insert [text]        - Add a blank line, or a new line with text\n");
    printf("  2. delete <num_chars>   - Delete characters before the cursor\n");
    printf("  3. undo                 - Undo the last operation\n");
    printf("  4. redo                 - Redo the last undone operation\n");
    printf("\n Cursor\n");
    printf("  5. sol / eol            - Start / end of the current line\n");
    printf("  6. sof / eof            - Start / end of the file\n");
    printf("  7. left / right         - Move one character left / right\n");
    printf("  8. up / down            - Move to the previous / next line\n");
    printf("\n Clipboard\n");
    printf("  9. copy <start> <end>   - Copy a range of the current line\n");
    printf(" 10. cut <start> <end>    - Cut a range of the current line\n");
    printf(" 11. paste                - Insert the clipboard at the cursor\n");
    printf("\n Search\n");
    printf(" 12. find <text>          - Search for text\n");
    printf(" 13. replace <old> <new>  - Replace old text with new text\n");
    printf("\n Files\n");
    printf(" 14. open <file>          - Open a file\n");
    printf(" 15. save <file>          - Save the document\n");
    printf(" 16. close                - Close the document\n");
    printf("\n Other\n");
    printf(" 17. print                - Print the current document\n");
    printf(" 18. help                 - Show this menu\n");
    printf(" 19. exit                 - Exit the text editor\n");
}
static int read_range_arguments(char *args, long *start_pos, long *end_pos)
{
    char *after_number;

    if (args == NULL)
    {
        return 0;
    }

    *start_pos = strtol(args, &after_number, 10);

    if (after_number == args || *after_number != ' ')
    {
        return 0;
    }

    *end_pos = strtol(after_number + 1, &after_number, 10);

    if (*after_number != '\0')
    {
        return 0;
    }

    return 1;
}


int insert_status=0;
int main(void)
{
	Editor ed;
	char input[LINESIZE];
	char *strt;  // it will store the address of first commnad 
    char *args; // it will point to input line given by user 
	// Example Enter the command : insert Hello World
	// strt-> point to insert
	// args -> point to Hello World

	/*char removed[DATASIZE];
	int old_line = ed.cursor_line;
	int old_col  = ed.cursor_col;*/
	init_editor(&ed);
	display_menu();

	while(1)
	{
		printf("Enter the command : ");
		if(fgets(input,sizeof(input),stdin) == NULL)
			break;

		input[strcspn(input, "\n")] = '\0';

		if(input[0]=='\0')
			continue;
		//input[strcspn(input, "\n")] = '\0';
		strt = input;
		args= strchr(input,' ');
		if(args != NULL)
		{
			*args = '\0';
			args++;
		}
		if(strcmp(strt,"help")==0)
		{
			display_menu();
		}
		else if(strcmp(strt,"exit")==0)
		{
			printf("Command exit processing...\n");
			//
			break;
		}
		else if(strcmp(strt,"insert")==0)
		{
			int old_line = ed.cursor_line;
    		int old_col = ed.cursor_col;
			printf("Inserting the <%s>...\n",(char *)args);
			if (insert_text(&ed, args) == SUCCESS)
            {
                printf("OK: line inserted.\n");
                print_document(&ed);
				printf("Making a new record in undo stack\n");
        		if(push(&ed, args, 1, old_line, old_col) == FAILURE)
        		{
            		printf("Error: operation failed...\n");
            		continue;
        		}

        		printf("Record made\n");
				clear_stack(&ed.redo_top);
        		print_record(ed.undo_top);
            }
			else
			{
				printf("Error: could not insert the line (text too long or out of memory).\n");
			}
			
		}
		else if (strcmp(strt, "delete") == 0)
		{
    		char *end;
    		long n;
    		int rc;
			int old_line;
            int old_col;
            char removed[DATASIZE];

    		if (args == NULL || args[0] == '\0')
    		{
        		printf("Error: missing argument. Usage: delete <num_chars>\n");
        		continue;
    		}

    		n = strtol(args, &end, 10);
    		if (*end != '\0' || n <= 0)
    		{
        		printf("Error: '%s' is not a positive number. Usage: delete <num_chars>\n", args);
        		continue;
    		}
			old_line = ed.cursor_line;      /* NEW: save before the delete */
    		old_col  = ed.cursor_col;
    		rc = delete_operation(&ed, n,removed);
    		if (rc == SUCCESS)
			{
    			if (push(&ed, removed, 0, old_line, old_col) == SUCCESS)
        			clear_stack(&ed.redo_top);
    			else
        			printf("Warning: could not save undo record.\n");

    			printf("OK: deleted %ld character(s).\n", n);
    			print_document(&ed);
			}
    		else if (rc == ERR_EMPTY)
        		printf("Error: document is empty, nothing to delete.\n");
    		else
        		printf("Error: cannot delete %ld characters, only %d before the cursor.\n",n, ed.cursor_col);
		}
		else if (is_cursor_command(strt))
		{
    		int rc;

    		if (args != NULL)
    		{
        		printf("Error: '%s' takes no arguments.\n", strt);
        		continue;
    		}

    		rc = move_cursor(&ed, strt);
    		if (rc == SUCCESS)
        		print_cursor(&ed);
    		else if (rc == ERR_EMPTY)
        		printf("Error: document is empty.\n");
    		else
        		printf("Error: cannot move '%s', cursor is at the boundary.\n", strt);
		}

		else if (strcmp(strt, "copy") == 0)
		{
    		char *end_ptr;
    		int start_pos, end_pos;
    		int status;

    		// Check whether the user entered arguments
    		if (args == NULL)
   			 {
        		printf("Error: Please enter start and end positions.\n");
        		printf("Usage: copy <startpos> <endpos>\n");
        		continue;
    		}

    		// Read the starting position
    		start_pos = strtol(args, &end_ptr, 10);

    		// Check whether the starting position is valid
    		if (end_ptr == args || *end_ptr != ' ')
    		{
        		printf("Error: Invalid start position or missing end position.\n");
        		printf("Usage: copy <startpos> <endpos>\n");
       			 continue;
    		}

    		// Reading  the ending position
    			end_pos = strtol(end_ptr + 1, &end_ptr, 10);

    		// Checking whether extra or invalid characters were entered
    		if (*end_ptr != '\0')
    		{
    		    printf("Error: Please enter only two valid positions.\n");
        		printf("Usage: copy <startpos> <endpos>\n");
    	    	continue;
	    	}

    		status = copy_text(&ed, start_pos, end_pos);

    		if (status == SUCCESS)
    		{
        		printf("Success: %d character(s) copied to clipboard.\n",end_pos - start_pos);
        		printf("Copied text: [%s]\n", ed.clipboard);
    		}
    		else if (status == ERR_EMPTY)
    		{
        			printf("Error: The document is empty. Nothing to copy.\n");
    		}
    		else
    		{
        		printf("Error: Invalid copy range.\n");
        		printf("Please use: 0 <= start < end <= line length\n");
    		}
		}
		else if (strcmp(strt, "cut") == 0)
		{
    		long start_pos;
			long end_pos;
    		int status;
    		int old_line;
    		int old_col;

    		if (!read_range_arguments(args, &start_pos, &end_pos))
    		{
        		printf("Error: invalid arguments. Usage: cut <startpos> <endpos>\n");
        		continue;
    		}

    
    		old_line = ed.cursor_line;
   		 	old_col = ed.cursor_col;

    		status = cut_text(&ed, start_pos, end_pos);

    		if (status == SUCCESS)
    		{
        		/* a cut is saved as a delete record, so undo and redo work without changes */
        		if (push(&ed, ed.clipboard, 0, old_line, old_col) == SUCCESS)
        		{
            		ed.undo_top->column = (int)start_pos;
            		clear_stack(&ed.redo_top);
        		}
        		else
        		{
            		printf("Warning: could not save undo record.\n");
       			}

        		printf("OK: cut %ld character(s): [%s]\n", end_pos - start_pos, ed.clipboard);
        		print_document(&ed);
    		}
    		else if (status == ERR_EMPTY)
    		{
        		printf("Error: document is empty, nothing to cut.\n");
    		}
    		else
    		{
        		printf("Error: invalid range %ld to %ld. Use 0 <= start < end <= line length.\n",start_pos, end_pos);
    		}
		}
		else if (strcmp(strt, "paste") == 0)
		{
    		int status;
    		int old_line;
    		int old_col;

    		if (args != NULL)
    		{
        		printf("Error: 'paste' takes no arguments.\n");
        		continue;
    		}

    		/* save the cursor before the paste, undo needs it */
    		old_line = ed.cursor_line;
    		old_col = ed.cursor_col;

    		status = paste_text(&ed);

    		if (status == SUCCESS)
    		{
        		if (push(&ed, ed.clipboard, 2, old_line, old_col) == SUCCESS)
        		{
            		clear_stack(&ed.redo_top);
        		}
        		else
        		{
            		printf("Warning: could not save undo record.\n");
        		}

        		printf("OK: pasted %d character(s).\n", (int)strlen(ed.clipboard));
        		print_document(&ed);
    		}
    		else if (status == ERR_EMPTY)
    		{
        		printf("Error: document is empty, nothing to paste into.\n");
    		}
    		else if (status == ERR_NOCLIP)
    		{
        		printf("Error: clipboard is empty. Use copy or cut first.\n");
    		}
    		else
    		{
        		printf("Error: paste would make the line too long.\n");
    		}
		}
		else if(strcmp(strt,"find")==0)
		{
			int rc=find_text(&ed,args);
			if(rc == SUCCESS)
			{
				printf("%s found\n",args);
			}
			else if(rc == ERR_EMPTY)
			{
				printf("Error: The document is empty. Nothing to find.\n");
			}
			else{
				printf("%s not found\n",args);
			}

		}
		else if(strcmp(strt, "replace") == 0)
		{
			char *args2;
    		args2 = strchr(args, ' ');

    		if(args2 == NULL)
    		{
        		printf("Error: Provide old text and new text.\n");
        	continue;
    		}

    		*args2 = '\0';
    		args2++;

    		if(args[0] == '\0' || args2[0] == '\0')
    		{
        		printf("Error: Old text and new text cannot be empty.\n");
        		continue;
    		}

    		int rx = replace_text(&ed, args, args2);

    		if(rx == SUCCESS)
    		{
        		printf("'%s' found and replaced with '%s'\n", args, args2);
    		}
    		else if(rx == ERR_EMPTY)
    		{
        		printf("Error: The document is empty. Nothing to find.\n");
    		}
    		else
    		{
        		printf("'%s' not found\n", args);
    		}
		}
		else if(strcmp(strt,"print")==0)
		{
			if(insert_status ==0)
			{
				printf("INFO: List is empty, First insert the data\n");
				continue;
			}

		}
		else if (strcmp(strt, "undo") == 0)
		{
    		int rc = undo_Oper(&ed);

    		if (rc == SUCCESS)
    		{
        		printf("OK: undo done.\n");
        		print_document(&ed);
    		}
    		else if (rc == ERR_EMPTY)
        		printf("Error: no operation to undo.\n");
    		else
        		printf("Error: undo failed.\n");
		}
		else if (strcmp(strt, "redo") == 0)
		{
    		int rc = redo_Oper(&ed);

    		if (rc == SUCCESS)
    		{
        		printf("OK: redo done.\n");
        		print_document(&ed);
    		}
    		else if (rc == ERR_EMPTY)
        		printf("Error: no operation to redo.\n");
    		else
        		printf("Error: redo failed.\n");
		}
		else if(strcmp(strt,"print")==0)
		{
			print_document(&ed);
		}
		else
        {
            printf("Error: unknown command '%s'. Type 'help' for usage.\n", strt);
        }

	}
	
}
