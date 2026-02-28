#include"header.h"
int main()
{
    FILE *fp1 = fopen("abc.c", "r");
    FILE *temp1 = fopen("temp1.c", "w+");
    FILE *temp2 = fopen("temp2.c", "w+");
    FILE *fp2 = fopen("abc.i", "w");
    
    if(fp1 == NULL || fp2 == NULL || temp1 == NULL || temp2 == NULL)
    {
        printf("Files not present. \n");
        return 0;
    }
    
    comment_removal(fp1, temp1);
    rewind(temp1);
    header_inclusion(temp1, temp2);
    rewind(temp2);
    macro_replace1(temp2, fp2);

    fclose(fp1);
    fclose(fp2);
    fclose(temp1);
    fclose(temp2);

   
}