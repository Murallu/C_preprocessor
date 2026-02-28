#include"header.h"
void header_inclusion(FILE *fp1, FILE *fp2)
{
char ch;
int count=0, found=0;
while((ch = fgetc(fp1))!=EOF)
count++;
rewind(fp1);
char *s = malloc(count+1);
char filename[200];
int i=0, j=0;
while(fgets(s, count+1, fp1))
{
    if(strstr(s, "#include")!=NULL)
    {
        i=0, j=0;
        while(s[i] != '\0')
        {
            if(s[i] == '<' || s[i] == '"')
            {
                i++;// move past to to find the first char of the word
                while(s[i] != '>' && s[i] != '"' && s[i] != '\0')
                {
                    filename[j++] = s[i++];
                }
                 break;
            }
            i++;
            
           
        }
        filename[j] = '\0';

        //copy the contents of header file
        FILE *hf = fopen(filename, "r");
        if(hf == 0)
        {
            printf("File not present.\n");
            return;
        }
        while((ch = fgetc(hf))!=EOF)
        fputc(ch, fp2);
        fputc('\n', fp2);

        fclose(hf);


    }
    else
    {
        fputs(s, fp2);
    }
   

    
}

}