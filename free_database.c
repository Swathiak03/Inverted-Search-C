#include "main.h"

/* Free database memory */

void free_database(hash table[])
{
    for (int i = 0; i < SIZE; i++)
    {
        main_node *temp = table[i].link;

        while (temp != NULL)
        {
            main_node *main_temp = temp;
            sub_node *sub = temp->sublink;

            /* Free subnodes */

            while (sub != NULL)
            {
                sub_node *sub_temp = sub;
                sub = sub->sublink;

                free(sub_temp);
            }

            /* Free main node */

            temp = temp->mainlink;
            free(main_temp);
        }

        table[i].link = NULL;
    }
}


/* Free filename linked list */

void free_file_list(Flist *head)
{
    while (head != NULL)
    {
        Flist *temp = head;
        head = head->link;

        free(temp);
    }
}