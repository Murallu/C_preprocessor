#include "header.h"

#define MAX_MACRO 50

struct macro
{
    char name[50];
    char value[50];
};

struct macro mtable[MAX_MACRO];
int macro_count = 0;

void macro_replace1(FILE *fp1, FILE *fp2)
{
    char s[200];

    while (fgets(s, sizeof(s), fp1))
    {
        /* Store macro definitions */
        if (s[0] == '#' && strncmp(s, "#define", 7) == 0)
        {
            char name[50], value[50];

            sscanf(s, "#define %s %s", name, value);

            strcpy(mtable[macro_count].name, name);
            strcpy(mtable[macro_count].value, value);

            macro_count++;
            continue;   // Do not write #define line
        }

        /* Replace macros in normal lines */
        for (int i = 0; i < macro_count; i++)
        {
            char *pos;

            while ((pos = strstr(s, mtable[i].name)) != NULL)
            {
                char before = (pos == s) ? ' ' : *(pos - 1);
                char after  = *(pos + strlen(mtable[i].name));

                if (
                    (pos == s ||
                     !((before >= 'a' && before <= 'z') ||
                       (before >= 'A' && before <= 'Z') ||
                       (before >= '0' && before <= '9') ||
                       before == '_'))
                    
                    &&
                    !((after >= 'a' && after <= 'z') ||
                      (after >= 'A' && after <= 'Z') ||
                      (after >= '0' && after <= '9') ||
                      after == '_')
                )
                {
                    int index = pos - s;

                    char temp[300];

                    strncpy(temp, s, index);
                    temp[index] = '\0';

                    strcat(temp, mtable[i].value);
                    strcat(temp, pos + strlen(mtable[i].name));

                    strcpy(s, temp);
                }
                else
                {
                    break;
                }
            }
        }

        /* Write processed line */
        fputs(s, fp2);
    }
}
