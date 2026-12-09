/******************************************
 **                                      **
 **              name card               **
 **                                      **
 ******************************************
 **              namecard.h              **
 ******************************************
 **          kimchulmin, 2026.11         **
 ******************************************/

#include "./usrlib.h"

#define MAX_NODE     100
#define STR_LEN      80 
#define LF           10    // ASCII CODE 10 'LF' is line feed, '\n'
#define FIELD_LEN    30     

/*command set*/
#define MAN        0       // manual
#define INPUT      1
#define DELETE     2
#define LIST       3
#define SEEK       4
#define SORT       5
#define RENUM      6
#define SAVE       7
#define LOAD       8
#define QUIT       99

/*search type*/
#define NUMBER      1
#define NAME        2
#define GENDER      3
#define AGE         4
#define HOMETOWN    5

struct node
{
    int number;
    char name[STR_LEN];
    char gender[2];
    char age[4];
    int age_int;
    char hometown[STR_LEN*5];
    struct node *this;
    struct node *prev;
};

int nc_command(char* prompt, char *command);
int nc_com2int(char *command);

int nc_manual(void);
int nc_input(struct node *this_node, int *number, int delete_flag);
int nc_delete(struct node *this_node, int *number);
int nc_list(struct node *this_node);
int nc_seek(struct node *this_node, char *fielddata, int fieldname);
int nc_sort(struct node *this_node, int *number, int fieldname);
struct node *nc_renum(struct node *this_node, int *number, int flag);
int nc_save(FILE *nc_file, struct node *this_node, int number);
int nc_load (FILE *nc_file, struct node *this_node, int *number);
int nc_quit(struct node *this_node);

int show_node(struct node *this_node);
int swap_node(struct node *node_a, struct node *node_b);
int sort_condition(struct node *i_node, struct node *j_node, int fieldname, int direction);
struct node *sort_node(struct node *this_node, int *number, int fieldname, int direction);
