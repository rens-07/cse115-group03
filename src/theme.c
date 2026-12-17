#include <stdio.h>
#include <string.h>
#include "theme.h"



int load_theme(const char usr[])
{
    FILE* fp = NULL;
    char user[20];
    int theme;

    if (strcmp(usr, "GUEST") == 0)  return 0;

    fp = fopen(CUSTOM, "r");
    if (fp == NULL)     return 0;

    while (fscanf(fp, "%s %d", user, &theme) == 2)
    {
        if (strcmp(user, usr) == 0)
        {
            fclose(fp);
            fp = NULL;
            return theme;
        }
    }

    fclose(fp);
    fp = NULL;

    return 0;
}


void save_theme(const char usr[], int theme)
{
    FILE *read, *write;
    read = write = NULL;
    char user[20];
    int theme_, written = 0;

    if (strcmp(usr, "GUEST") == 0)   return;

    read = fopen(CUSTOM, "r");
    if (read == NULL)
    {
        write = fopen(CUSTOM, "w");
        if (write == NULL)
        {
            return;
        }

        fprintf(write, "%s %d\n", usr, theme);
        fclose(write);
        write = NULL;
        return;
    }

    write = fopen(TEMP, "w");
    if (write == NULL)      return;

    while (fscanf(read, "%s %d", user, &theme_) == 2)
    {
        if(strcmp(user, usr) == 0)
        {
            if (theme == theme_)    
            {
                fclose(write);
                fclose(read);
                write = read = NULL;

                remove(TEMP);
                return;
            } else 
            {
                theme_ = theme;
                written = 1;
            } 
        }

        fprintf(write, "%s %d\n", user, theme_);
    }

    if (!written)   fprintf(write, "%s %d\n", usr, theme);

    fclose(read);
    read = NULL;
    remove(CUSTOM);

    fclose (write);
    write = NULL;
    rename(TEMP, CUSTOM);
}