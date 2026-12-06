#include "main.h"

/* Save database */

int save_database(hash table[], char *backup_file)
{
    FILE *fptr = fopen(backup_file, "w");

    if (fptr == NULL)
        return FAILURE;

    for (int i = 0; i < SIZE; i++)
    {
        main_node *temp = table[i].link;

        while (temp != NULL)
        {
            fprintf(fptr, "#%d;%s;%d;", i,temp->word, temp->file_count);
            sub_node *sub = temp->sublink;

            while (sub != NULL)
            {
                fprintf(fptr, "%s;%d",sub->f_name, sub->word_count);
                sub = sub->sublink;

                if (sub != NULL)
                    fprintf(fptr, ";");
            }

            fprintf(fptr, "#\n");

            temp = temp->mainlink;
        }
    }

    fclose(fptr);

    return SUCCESS;
}


/* Load database */

int load_database(hash table[], char *backup_file)
{
    FILE *fptr = fopen(backup_file, "r");

    if (fptr == NULL)
        return FAILURE;

    char line[1000];

    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        char *token = strtok(line, "#;\r\n");

        if (token == NULL)
            continue;

        int index = atoi(token);

        if (index < 0 || index >= SIZE)
            continue;

        token = strtok(NULL, "#;\r\n");

        if (token == NULL || strlen(token) >= WORD_SIZE)
            continue;

        main_node *new_main = malloc(sizeof(main_node));

        if (new_main == NULL)
        {
            fclose(fptr);
            return FAILURE;
        }

        strcpy(new_main->word, token);

        token = strtok(NULL, "#;\r\n");

        if (token == NULL)
        {
            free(new_main);
            continue;
        }

        int file_count = atoi(token);

        if (file_count <= 0)
        {
            free(new_main);
            continue;
        }

        new_main->file_count = 0;
        new_main->sublink = NULL;
        new_main->mainlink = NULL;

        sub_node *last = NULL;
        int valid = 1;

        for (int i = 0; i < file_count; i++)
        {
            char *filename = strtok(NULL, "#;\r\n");
            char *count = strtok(NULL, "#;\r\n");

            if (filename == NULL || count == NULL ||
                strlen(filename) >= FILE_SIZE ||
                atoi(count) <= 0)
            {
                valid = 0;
                break;
            }

            sub_node *new_sub = malloc(sizeof(sub_node));

            if (new_sub == NULL)
            {
                valid = 0;
                break;
            }

            strcpy(new_sub->f_name, filename);
            new_sub->word_count = atoi(count);
            new_sub->sublink = NULL;

            if (new_main->sublink == NULL)
                new_main->sublink = new_sub;
            else
                last->sublink = new_sub;

            last = new_sub;
            new_main->file_count++;
        }

        if (!valid || new_main->file_count != file_count)
        {
            sub_node *sub = new_main->sublink;

            while (sub != NULL)
            {
                sub_node *temp = sub;
                sub = sub->sublink;
                free(temp);
            }

            free(new_main);
            continue;
        }

        /* Insert main node in sorted order */

        main_node *temp = table[index].link;
        main_node *prev = NULL;

        while (temp != NULL &&
               strcmp(temp->word, new_main->word) < 0)
        {
            prev = temp;
            temp = temp->mainlink;
        }

        if (temp != NULL &&
            strcmp(temp->word, new_main->word) == 0)
        {
            /* Avoid duplicate word nodes during loading */

            sub_node *sub = new_main->sublink;

            while (sub != NULL)
            {
                upload_to_hashtable(new_main->word,sub->f_name, table);

                /* Preserve the saved frequency */

                main_node *existing = table[index].link;

                while (existing != NULL &&
                       strcmp(existing->word, new_main->word) != 0)
                    existing = existing->mainlink;

                if (existing != NULL)
                {
                    sub_node *existing_sub = existing->sublink;

                    while (existing_sub != NULL && strcmp(existing_sub->f_name,sub->f_name) != 0)
                        existing_sub = existing_sub->sublink;

                    if (existing_sub != NULL)
                        existing_sub->word_count = sub->word_count;
                }
                sub = sub->sublink;
            }

            sub = new_main->sublink;

            while (sub != NULL)
            {
                sub_node *temp_sub = sub;
                sub = sub->sublink;
                free(temp_sub);
            }

            free(new_main);
        }
        else
        {
            new_main->mainlink = temp;

            if (prev == NULL)
                table[index].link = new_main;
            else
                prev->mainlink = new_main;
        }
    }

    fclose(fptr);

    return SUCCESS;
}