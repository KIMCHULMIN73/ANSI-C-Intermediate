/******************************************
 **                                      **
 **              name card               **
 **                                      **
 ******************************************
 **              namecard.c              **
 ******************************************
 **          kimchulmin, 2026.5          **
 ******************************************/

#include "./usrlib.h"

#define MAX_NODE     100
#define STR_LEN      81 
#define LF           10
#define FIELD_LEN    30     

/*command set*/
#define MAN        0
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
    char hometown[STR_LEN];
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

int main(int argc, char* argv[])
{
    int temp;
    static int number, flag;
    char command[STR_LEN];
    static struct node init_node = {0, "", "", "", 0, "", &init_node, &init_node};
    FILE *nc_file;

    number = 0;
    flag = TRUE;

    printf ("********************************************************************\n");
    printf ("*****                                                          *****\n");
    printf ("*****                    Welcome to HR DB                      *****\n");
    printf ("*****                                                          *****\n");
    printf ("********************************************************************\n\n");

    while(flag)
    {	
        nc_command("HR", command);

        switch (nc_com2int(command))
        {
            case MAN    : nc_manual();
                          break;

            case INPUT  : printf("Current number of all nodes is %d\n", number);
                          nc_input(&init_node, &number, DOWN);
                          break;
			              
            case DELETE : printf("Current number of all nodes is %d\n", number);
                          nc_delete(&init_node, &number);
                          nc_input(nc_renum(&init_node, &number, DOWN), &number, UP);
                          break;

            case LIST   : nc_list(&init_node);
                          break;

            case SEEK   : printf("Input field name(number, name, gender, age, hometown) to seek\n");
                          nc_command("DB", command);
                          temp = nc_com2int(command);
                          printf("Input field data wanna seek\n");
                          nc_command("DB", command);
                          nc_seek(&init_node, command, temp);
                          break;

            case SORT   : printf("Input field name(number, name, gender, age, hometown) to sort\n");
                          nc_command("DB", command);
                          temp = nc_com2int(command);
                          nc_sort(&init_node, &number, temp);
                          printf("data is sorted by %s\n", command);
                          break;
                          
            case RENUM  : nc_renum(&init_node, &number, UP);
                          break;

            case SAVE   : printf("Input FILE name to save DB\n");
                          nc_command("DB", command);
                          nc_file = fopen(command, "w");
                          if(nc_file == NULL)
                              printf("No FILE to save DB\n");
                          else if (nc_save(nc_file, &init_node, number))
                              printf("DB is saved in FILE \'%s\' successfully\n", command);
                          else
                              printf("Fail to save DB\n");

                          if(nc_file != NULL)
                              fclose(nc_file);
			              break;

            case LOAD   : printf("Input FILE name to load DB\n");
                          nc_command("DB", command);
                          nc_file = fopen(command, "r");
                          if(nc_file == NULL)
                              printf("No FILE to load DB\n");
                          else if (nc_load (nc_file, &init_node, &number))
                              printf("DB is loaded to MEMORY from FILE \'%s\' successfully\n", command);
                          else
                              printf("Fail to load DB\n");

                          if(nc_file != NULL)
                              fclose(nc_file);
                          break;

            case QUIT   : flag = FALSE;
                          nc_quit(&init_node);
                          break;

            default     : printf("no command supported\n");
                          break;
        }
    }

    printf("Ending of DB, Bye~\n");

    return SUCCESS;
}

int nc_command(char* prompt, char *command)
{
    int i;

    printf("%s>",prompt);
    fgets(command, STR_LEN-1, stdin);

    while( *(command) != LF ) command++;
    *command = '\0';   

    return SUCCESS;
}

int nc_com2int(char *command)
{
    int cmd;

    if ( strcmp(command,"man") == 0)            cmd = MAN;
	
    else if ( strcmp(command,"input") == 0)     cmd = INPUT;
    else if ( strcmp(command,"delete") == 0)    cmd = DELETE;
    else if ( strcmp(command,"list") == 0)      cmd = LIST;
    else if ( strcmp(command,"seek") == 0)      cmd = SEEK;
    else if ( strcmp(command,"sort") == 0)      cmd = SORT;
    else if ( strcmp(command,"renum") == 0)     cmd = RENUM;
    else if ( strcmp(command,"save") == 0)      cmd = SAVE;
    else if ( strcmp(command,"load") == 0)      cmd = LOAD;
    else if ( strcmp(command,"quit") == 0)      cmd = QUIT;

    else if ( strcmp(command,"number") == 0)    cmd = NUMBER;
    else if ( strcmp(command,"name") == 0)      cmd = NAME;
    else if ( strcmp(command,"gender") == 0)    cmd = GENDER;
    else if ( strcmp(command,"age") == 0)       cmd = AGE;
    else if ( strcmp(command,"hometown") == 0)  cmd = HOMETOWN;

    else if ( strcmp(command,"up") == 0)        cmd = UP;
    else if ( strcmp(command,"down") == 0)      cmd = DOWN;

    else cmd = 2 ^ sizeof(double);

    return cmd;
}

int nc_manual(void)
{
    printf("#### Manual Page ####\n");
    printf("\'man\'    : to display all commands to use\n");
    printf("\'input\'  : to input some data of new nodes\n");
    printf("\'delete\' : to delete some nodes\n");
    printf("\'list\'   : to list up all nodes\n");
    printf("\'seek\'   : to seek a node with some data in node\n");
    printf("\'sort\'   : to sort all nodes\n");
    printf("\'save\'   : to save all DB data into FILE system\n");
    printf("\'load\'   : to load all DB data from FILE system\n");	
    printf("\'quit\'   : to quit from current mode\n");

    return SUCCESS;
}

int nc_input(struct node *this_node, int *number, int delete_flag)
{
    int flag, count, limit;
    char command[STR_LEN];
    struct node *i_node;
    static struct node *j_node;

    if(delete_flag == UP)
    {
        flag = FALSE;
        j_node = this_node;
    }
    else if(delete_flag == DOWN)
        flag = TRUE;

    if( *number > DOWN )
        count = *number;
    else
    {
        count = 0;
        limit = abs(*number - DOWN);
    }

    while(flag)
    {
        i_node = (struct node*)malloc(sizeof(struct node));

        i_node->this = i_node;
        i_node->prev = this_node->this;

        if(count == 0)
            this_node->prev = i_node->this;
        else
            j_node->prev = i_node->this;

        j_node = i_node->this;
        count++; 

        if( *number > DOWN )
        {
            i_node->number = count;
            nc_command("DB_name", i_node->name);
            nc_command("DB_gender(M/F)", i_node->gender);
            nc_command("DB_age", i_node->age);
            str2int(i_node->age, &(i_node->age_int));
            nc_command("DB_hometown", i_node->hometown);
            nc_command("DB", command);
            if(nc_com2int(command) != QUIT)
                flag = TRUE;
            else
                flag = FALSE;
        }
        else
        {
            if (count >= limit)
                flag = FALSE;
            else
                flag = TRUE;
        }
    }

    *number = count;

    return SUCCESS;
}

/* REF. CODE : input & sort
record *list;

void alist(record *pt)
{
    record *current, *before;

    before = &list;
    current = list.next;

    while( current != NULL && current->height < pt->height )
    {
        before = current;
        current = current->next;
    }

    pt->next = current;
    before->next = pt;
}
*/

int nc_delete(struct node *this_node, int *number)
{
    int fieldname, count, temp;
    char *fielddata, command[STR_LEN];
    struct node *i_node, *j_node, *temp_ptr;

    printf("Input field name(number, name, gender, age, hometown) to delete\n");
    nc_command("DB", command);
    fieldname = nc_com2int(command);
    printf("Input field data wanna delete\n");
    nc_command("DB", command);
    fielddata = command;
    
    count = *number;

    switch (fieldname)
    {
        case NUMBER    : str2int(fielddata,&temp);
                         for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
                             if ( i_node->number == temp )
                             {
                                 for ( j_node = i_node-> prev ; j_node != i_node->this ; j_node = j_node->prev)
                                     if(j_node->prev == i_node->this)
                                         temp_ptr = j_node;
                                 temp_ptr->prev = (temp_ptr->prev)->prev;
                                 free(i_node);
                                 count--;
                             }
            break;

        case NAME      : for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
                             if ( strcmp(i_node->name, fielddata) == 0 )
                             {
                                 for ( j_node = i_node-> prev ; j_node != i_node->this ; j_node = j_node->prev)
                                     if(j_node->prev == i_node->this)
                                         temp_ptr = j_node;
                                 temp_ptr->prev = (temp_ptr->prev)->prev;
                                 free(i_node);
                                 count--;
                             }
                         break;

        case GENDER    : for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
                             if ( strcmp(i_node->gender, fielddata) == 0 )
                             {
                                 for ( j_node = i_node-> prev ; j_node != i_node->this ; j_node = j_node->prev)
                                     if(j_node->prev == i_node->this)
                                         temp_ptr = j_node;
                                 temp_ptr->prev = (temp_ptr->prev)->prev;
                                 free(i_node);
                                 count--;
                             }
                         break;

        case AGE       : for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
                             if ( strcmp(i_node->age, fielddata) == 0 )
                             {
                                 for ( j_node = i_node-> prev ; j_node != i_node->this ; j_node = j_node->prev)
                                     if(j_node->prev == i_node->this)
                                         temp_ptr = j_node;    
                                 temp_ptr->prev = (temp_ptr->prev)->prev;
                                 free(i_node);
                                 count--;
                             }
                         break;

        case HOMETOWN  : for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
                             if ( strcmp(i_node->hometown, fielddata) == 0 )
                             {
                                 for ( j_node = i_node-> prev ; j_node != i_node->this ; j_node = j_node->prev)
                                     if(j_node->prev == i_node->this)
                                         temp_ptr = j_node;    
                                 temp_ptr->prev = (temp_ptr->prev)->prev;
                                 free(i_node);
                                 count--;
                             }
                         break;

        default        : printf("no data node to delete\n");
                         break;
    }

    *number = count;

    return SUCCESS;
}

int nc_list(struct node *this_node)
{
    int i;
    struct node *i_node;

    for (i = 0 ; i < 3 ; i++)
        putch('\n');	

    printf ("  NUM            Name           Gender     Age          Hometown          \n");
    printf ("----------------------------------------------------------------------------\n");

    for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
        show_node(i_node);

    return SUCCESS;
}

int nc_seek(struct node *this_node, char *fielddata, int fieldname)
{
    int i, temp, data = 0;
    struct node *i_node;

    for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
    {
        switch (fieldname)
        { 
            case NUMBER    : str2int(fielddata,&temp);
                             if ( i_node->number == temp )
                             {
                                 show_node(i_node);
                                 data++;
                             }
                             break;

            case NAME      : if ( strcmp(i_node->name, fielddata) == 0 )
                             {
                                 show_node(i_node);
                                 data++;
                             }
                             break;

            case GENDER    : if ( strcmp(i_node->gender, fielddata) == 0 )
                             {
                                 show_node(i_node);
                                 data++;
                             }
                             break;

            case AGE       : if ( strcmp(i_node->age, fielddata) == 0 )
                             {
                                 show_node(i_node);
                                 data++;
                             }
                             break;

            case HOMETOWN  : if ( strcmp(i_node->hometown, fielddata) == 0 )
                             {
                                 show_node(i_node);
                                 data++;
                             }
                             break;

            default        : break;
        }
    }

    if(data)
        return SUCCESS;
    else
    {
        printf("no data are founded\n");
        return FAIL;
    }
}

int nc_sort(struct node *this_node, int *number, int fieldname)
{
    int i, temp, data = 0;
    struct node *i_node;
    char command[STR_LEN];

    printf("Input \'up\' or \'down\' to sort direction\n");
    nc_command("DB", command);

    nc_input(sort_node(this_node, number, fieldname, nc_com2int(command)), number, UP);

    return SUCCESS;
}

struct node *nc_renum(struct node *this_node, int *number, int flag)
{
    int count;
    struct node *i_node,*rtn_node;

    count = 0;

    for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
    {
        if (flag == UP) i_node->number = ++count;
        rtn_node = i_node;
    }

    return rtn_node;
}

int nc_save(FILE *nc_file, struct node *this_node, int number)
{
    int rtn;
    char ch, *str, num_str[10];
    struct node *i_node;

    if (nc_file != NULL && this_node != NULL)
        rtn = SUCCESS; 
    else
    {
        rtn = FAIL;
        goto EXIT;
    }

    int2str(number, num_str);
    putstr(nc_file, num_str);   

    for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
    {
        int2str(i_node->number, num_str);
        putstr(nc_file, num_str);
        putstr(nc_file, i_node->name);
        putstr(nc_file, i_node->gender);
        putstr(nc_file, i_node->age);
        int2str(i_node->age_int, num_str);
        putstr(nc_file, num_str);
        putstr(nc_file, i_node->hometown);
    }

EXIT :
    return rtn;
}

int nc_load (FILE *nc_file, struct node *this_node, int *number)
{
    int rtn, temp;
    char ch, *str, num_str[10];
    struct node *i_node, *j_node;

    if (nc_file != NULL && this_node != NULL) rtn = SUCCESS; 
    else
    {
        rtn = FAIL;
        goto EXIT;
    }

    getstr(nc_file, num_str);
    str2int(num_str, &temp);
    
    if ( temp != *number )
    {
        printf("# of nodes from FILE : %dEA , but that in memory : %dEA\n", temp, *number);
        temp = DOWN - temp;
        nc_quit(this_node);
        nc_input(this_node, &temp, DOWN);
        *number = temp;
    }
    else
        printf("# of nodes : %dEA\n", temp);

    for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
    {
        getstr(nc_file, num_str);
        str2int(num_str, &i_node->number);
        getstr(nc_file, i_node->name);
        getstr(nc_file, i_node->gender);
        getstr(nc_file, i_node->age);
        getstr(nc_file, num_str);
        str2int(num_str, &i_node->age_int);
        getstr(nc_file, i_node->hometown);
    }

EXIT :
    return rtn;
}

int nc_quit(struct node *this_node)
{
    struct node *i_node;

    for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
        free(i_node);

    return SUCCESS;
}

int show_node(struct node *this_node) 
{
    int i;
    float space;
    struct node *i_node;

    i_node = this_node;

    printf("%5d", i_node->number);

    space = (float)strlen(i_node->name)/2;
    space = (FIELD_LEN/2-space) ? (FIELD_LEN/2-space) : 0 ;
    for (i = 0 ; i < (int)space ; i++)
 
    for( i_node = this_node->prev, i_count = 0 ; i_node->this != this_node->this ; i_node = i_node->prev, i_count++ )
        last_node = i_node;
    last_node->prev = this_node->prev;

    for( i_node = last_node->prev, i_count = 0, temp_num = (*number-1) ; i_count < (*number-1) ; i_node = i_node->prev, i_count++, temp_num--)
    {
        for ( j_node = i_node-> prev, j_count = 0 ; j_count < temp_num ; j_node = j_node->prev, j_count++)
            if(sort_condition(i_node, j_node, fieldname, direction))
                swap_node(i_node, j_node);
    }

    last_node->prev = this_node->this;

    for( i_node = this_node->prev ; i_node->this != this_node->this ; i_node = i_node->prev )
        rtn_node = i_node;

    return rtn_node;
}

int sort_condition(struct node *i_node, struct node *j_node, int fieldname, int direction)
{
    int condition;

    switch (fieldname)
    {
        case NUMBER     : if(direction == UP)
                          {
                              if(i_node->number > j_node->number)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else if(direction == DOWN
                          {
                              if(i_node->number < j_node->number)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else
                              condition = FALSE;

                          break;

        case NAME       : if(direction == UP)
                          {
                              if(strcmp(i_node->name, j_node->name) > 0)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else if(direction == DOWN)
                          {
                              if(strcmp(i_node->name, j_node->name) < 0)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else
                              condition = FALSE;

                          break;

        case GENDER     : if(direction == UP)
                          {
                              if(strcmp(i_node->gender, j_node->gender) > 0)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else if(direction == DOWN)
                          {
                              if(strcmp(i_node->gender, j_node->gender) < 0)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else
                              condition = FALSE;

                          break;

        case AGE        : if(direction == UP)
                          {
                              if(strcmp(i_node->age, j_node->age) > 0)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else if(direction == DOWN)
                          {
                              if(strcmp(i_node->age, j_node->age) < 0)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else
                              condition = FALSE;

                          break;

        case HOMETOWN   : if(direction == UP)
                          {
                              if(strcmp(i_node->hometown, j_node->hometown) > 0)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else if(direction == DOWN)
                          {
                              if(strcmp(i_node->hometown, j_node->hometown) < 0)
                                  condition = TRUE;
                              else
                                  condition = FALSE;
                          }
                          else
                              condition = FALSE;

                          break;

        default         : printf("no sort\n");
                          condition = FALSE;
                          break;
    }

    return condition;
}

int swap_node(struct node *node_a, struct node *node_b)
{
    struct node temp_node; 

    temp_node.number = node_a->number;
    strcpy(temp_node.name, node_a->name);
    strcpy(temp_node.gender, node_a->gender);
    strcpy(temp_node.age, node_a->age);
    temp_node.age_int = node_a->age_int;
    strcpy(temp_node.hometown, node_a->hometown);

    node_a->number = node_b->number;
    strcpy(node_a->name, node_b->name);
    strcpy(node_a->gender, node_b->gender);
    strcpy(node_a->age, node_b->age);
    node_a->age_int = node_b->age_int;
    strcpy(node_a->hometown, node_b->hometown);

    node_b->number = temp_node.number;
    strcpy(node_b->name, temp_node.name);
    strcpy(node_b->gender, temp_node.gender);
    strcpy(node_b->age, temp_node.age);
    node_b->age_int = temp_node.age_int;
    strcpy(node_b->hometown, temp_node.hometown);

    return SUCCESS;
}
