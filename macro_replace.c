#include"header.h"
#define MAX_MACRO 50
struct macro
{
    char name[50];
    char value[50];
};
struct macro mtable[MAX_MACRO];
 int macro_count = 0;
void macro_replace(FILE *fp1, FILE *fp2)
{
   char s[200];
   while(fgets(s, sizeof(s), fp1))
   {
    if(strstr(s, "#define")!= NULL)
    {
        char name[50], value[50];
        sscanf(s, "#define %s %s", name, value);
        strcpy(mtable[macro_count].name, name);//store the name of the macro to structure
        strcpy(mtable[macro_count].value, value);//store the value of the macro to structure
        macro_count++;
        continue;// don't include the #define
    }
    for(int i =0;i<macro_count;i++)
    {
        char *pos = strstr(s, mtable[i].name);
        
        if(pos != NULL)
        {
            int index = pos - s;
            char temp[100];
            strncpy(temp, s, index);
            temp[index] = '\0';
            strcat(temp, mtable[i].value);
            strcat(temp, pos+strlen(mtable[i].name));

            strcpy(s, temp);
        }

        
    }
    fputs(s, fp2);
   } 
}