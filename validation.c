#include "main.h"

/* Insert filename at the end of the linked list */

int insert_at_last(Flist **head, char *filename)
{
    Flist *new = malloc(sizeof(Flist));

    if (new == NULL)
    {
        return FAILURE;
    }

    strcpy(new->filename, filename);
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Flist *temp = *head;

    while (temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new;

    return SUCCESS;
}


/* Validate input files */

int validation(Flist **head, char *argv[])
{
    int i = 1;

    while (argv[i] != NULL)
    {
        int len = strlen(argv[i]);

        /* Check .txt extension */

        if (len < 5 || strcmp(argv[i] + len - 4, ".txt") != 0)
        {
            printf("Error: %s is not a .txt file\n", argv[i]);
            i++;
            continue;
        }

        /* Check duplicate filename */

        Flist *temp = *head;
        int duplicate = 0;

        while (temp != NULL)
        {
            if (strcmp(temp->filename, argv[i]) == 0)
            {
                duplicate = 1;
                break;
            }

            temp = temp->link;
        }

        if (duplicate)
        {
            printf("Error: %s is already present\n", argv[i]);
            i++;
            continue;
        }

        /* Check whether file exists and is non-empty */

        FILE *fptr = fopen(argv[i], "r");

        if (fptr == NULL)
        {
            printf("Error: Unable to open %s\n", argv[i]);
            i++;
            continue;
        }

        fseek(fptr, 0, SEEK_END);

        if (ftell(fptr) == 0)
        {
            printf("Error: %s is empty\n", argv[i]);
            fclose(fptr);
            i++;
            continue;
        }

        fclose(fptr);

        /* Insert valid filename */

        if (insert_at_last(head, argv[i]) == FAILURE)
        {
            return FAILURE;
        }

        printf("%s : File added successfully\n", argv[i]);

        i++;
    }

    if (*head == NULL)
    {
        return FAILURE;
    }

    return SUCCESS;
}


/* Display filename list */

void print_list(Flist *head)
{
    printf("\nFiles in the list:\n");

    while (head != NULL)
    {
        printf("%s -> ", head->filename);
        head = head->link;
    }

    printf("NULL\n");
}