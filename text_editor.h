
/*#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

#define SUCCESS 0
#define FAILURE 1
#define LINESIZE 1000
#define DATASIZE 1000
typedef struct node
{
    char data[1000];
    struct node *next;
    struct node *prev;

}textNode;
typedef struct record
{
    OpType type;
    int line;
    int column;
    char text[DATASIZE];

    int line_before;
    int col_before;

    int line_after;
    int col_after;

    struct record *next;
} Record;
typedef struct
{
    textNode *head;        
    textNode *tail;        
    int cursor_line;       
    int cursor_col;  
    Record *undo_top;
    Record *redo_top;      
} Editor;
typedef enum { OP_INSERT, OP_DELETE } OpType;


#endif*/

#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

#define SUCCESS 0
#define FAILURE 1
#define LINESIZE 1000
#define DATASIZE 1000


// 1. Text node
typedef struct node
{
    char data[DATASIZE];
    struct node *next;
    struct node *prev;
} textNode;

// 2. Operation type
typedef enum
{
    OP_INSERT,
    OP_DELETE,
    OP_PASTE,        
    ERR_EMPTY,
    ERR_RANGE
} OpType;
#define ERR_NOCLIP   10      
#define ERR_TOOLONG  11
// 3. Record structure
typedef struct record
{
    OpType type;
    int line;
    int column;
    char text[DATASIZE];

    int line_before;
    int col_before;

    int line_after;
    int col_after;

    struct record *next;
} Record;

// 4. Editor structure
typedef struct
{
    textNode *head;
    textNode *tail;

    textNode *cursor_node;
    
    int cursor_line;
    int cursor_col;

     char clipboard[DATASIZE];

    Record *undo_top;
    Record *redo_top;
} Editor;



#endif