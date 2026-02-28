#include"header.h"
void comment_removal(FILE *fp1, FILE *fp2)
{
    char ch, next;
    while((ch = fgetc(fp1))!=EOF)
    {
    if(ch == '/')
    { 
        next = fgetc(fp1);

        if(next == '/')
        {
            while((ch = fgetc(fp1))!= '\n' && ch != EOF);
        }
        else if(next == '*')
        {
            while(1)
            {
                ch = fgetc(fp1);
                next = fgetc(fp1);
                if(ch == '*' && next == '/')
                break;

                if(next != EOF)
                fseek(fp1, -1, SEEK_CUR);
            }
            
        }
        else
        {
            fputc(ch, fp2);
            fputc(next, fp2);
        }
    }
    else
    fputc(ch, fp2);
    }
}