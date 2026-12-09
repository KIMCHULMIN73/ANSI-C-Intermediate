/******************************************
 **                                      **
 **              nc(name card)           **
 **                                      **
 ******************************************
 **              namecard.h              **
 ******************************************
 **          kimchulmin, 2026.11         **
 ******************************************/

#include "./usrlib.h"

#define MAX_NODE     100
#define STR_LEN      (80+1)    // '+1' is needed to write '\n' into buffer
#define LF           10        // ASCII CODE 10 'LF' is line feed, '\n'
#define FIELD_LEN    30
#define COMMAND_BASE       100

/* main commands set */
#define MAN                1    // command to show user manual page
#define INPUT              2
#define DELETE             3
#define LIST               4
#define SEEK               5
#define SORT               6
#define RENUM              7
#define SAVE               8
#define LOAD               9
#define QUIT               99

/* searching type commands set */
#define NUMBER             (COMMAND_BASE+1)
#define NAME               (COMMAND_BASE+2)
#define GENDER             (COMMAND_BASE+3)
#define AGE                (COMMAND_BASE+4)
#define HOMETOWN           (COMMAND_BASE+5)

/* searching direction commands set */
#define UP_WARD            ((COMMAND_BASE*2)+1)
#define DOWN_WARD          ((COMMAND_BASE*2)+2)

/*default command */
#define DEFAULT_COMMAND    999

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
