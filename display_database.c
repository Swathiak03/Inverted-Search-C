#include "main.h"

void display_database(hash table[])
{
    int flag = 0;

    printf("\n");
    printf("--------------------------------------------------------------------------\n");
    printf("%-10s %-15s %-12s %-18s %-12s\n","Index", "Word", "File Count", "Filename", "Word Count");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < SIZE; i++)
    {
        main_node *temp = table[i].link;

        while (temp != NULL)
        {
            flag = 1;

            sub_node *sub = temp->sublink;
            int first = 1;

            while (sub != NULL)
            {
                if (first)
                {
                    printf("%-10d %-15s %-12d %-18s %-12d\n",i, temp->word, temp->file_count,sub->f_name, sub->word_count);

                    first = 0;
                }
                else
                {
                    printf("%-10s %-15s %-12s %-18s %-12d\n","", "", "", sub->f_name,sub->word_count);
                }

                sub = sub->sublink;
            }

            temp = temp->mainlink;
        }
    }

    if (flag == 0)
        printf("Database is empty\n");

    printf("--------------------------------------------------------------------------\n");
}