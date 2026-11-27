/******************************************
 **                                      **
 **              file copy               **
 **                                      **
 ******************************************
 **                fcopy.c               **
 ******************************************
 **          kimchulmin, 2026.5          **
 ******************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>    // curse 기반 텍스트 그래픽 처리용 라이브러리

int main(int argc, char* argv[])
{
    int ch;    // To use EOF macro, 'int' type is needed instead of 'char' thype for caracter
    int index;
    int count_char, count_line;
    FILE *in, *out;

    count_char = count_line = 0;

    system("clear");
    printf("Total count of input parameters for \'%s\'command : %d\n", argv[0], argc);
    for(index = 0; index < argc ; index++)
        printf("parameter[%d] : %s\n", index, argv[index]);

    in = fopen(argv[1],"r");
    out = fopen(argv[2],"rw");
    if((in == NULL) || (out == NULL))
        return -1;

    while((ch = getc(in)) != EOF)
    {
        putc(ch, out);
        count_char++;
        if(ch == '\n') count_line++;
    }

    printf("\nFile copy from \'%s\' to \'%s\' is completed.\n", argv[1], argv[2]);

    printf("Total count of charaters in FILE is %d\nTotal count of line in FILE is %d\n\n"
           , count_char, count_line);

    fclose(in);
    fclose(out);

    printf("**************** Contents of copied File****************\n\n");

    out = fopen(argv[2],"r");
    if(out == NULL)
        return -1;

    while((ch = getc(out)) != EOF)
        putchar(ch);

    fclose(out);

    return 0;
}
