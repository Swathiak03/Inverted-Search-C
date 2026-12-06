
#include "main.h"

// Check common stop words
static int is_stop_word(char *word)
{
    char *stop_words[] =
    {
        "a", "an", "the", "is", "are", "was", "were",
        "in", "on", "at", "of", "to", "for", "and",
        "or", "but", "with", "by", "from", "as",
        "this", "that", "it", "be"
    };

    for (int i = 0; i < 24; i++)
    {
        if (strcmp(word, stop_words[i]) == 0)
            return 1;
    }

    return 0;
}

// Search database
int search_database(hash table[], char *word)
{
    char search_word[WORD_SIZE];
    int found = 0;
    int index;

    char *token = strtok(word, " \t\n");

    printf("\n");
    printf("+-------+----------------------+------------+----------------------+------------+\n");
    printf("| Index | Word                 | File Count | Filename             | Word Count |\n");
    printf("+-------+----------------------+------------+----------------------+------------+\n");

    while (token != NULL)
    {
        int i = 0;

        while (token[i] != '\0' && i < WORD_SIZE - 1)
        {
            search_word[i] = tolower((unsigned char)token[i]);
            i++;
        }

        search_word[i] = '\0';

        if (is_stop_word(search_word))
        {
            token = strtok(NULL, " \t\n");
            continue;
        }

        if (!isalpha((unsigned char)search_word[0]))
        {
            token = strtok(NULL, " \t\n");
            continue;
        }

        index = search_word[0] - 'a';

        if (index < 0 || index >= SIZE)
        {
            token = strtok(NULL, " \t\n");
            continue;
        }

        main_node *temp = table[index].link;

        while (temp != NULL)
        {
            if (strcmp(temp->word, search_word) == 0)
            {
                sub_node *sub = temp->sublink;
                int first = 1;

                while (sub != NULL)
                {
                    if (first)
                    {
                        printf("| %-5d | %-20s | %-10d | %-20s | %-10d |\n",index,temp->word,temp->file_count,sub->f_name,sub->word_count);

                        first = 0;
                    }
                    else
                    {
                        printf("| %-5s | %-20s | %-10s | %-20s | %-10d |\n","", "", "", sub->f_name, sub->word_count);
                    }

                    sub = sub->sublink;
                }

                found = 1;
                break;
            }

            temp = temp->mainlink;
        }

        token = strtok(NULL, " \t\n");
    }

    printf("+-------+----------------------+------------+----------------------+------------+\n");

    if (found == 0)
        printf("Word not found in database\n");

    return found ? SUCCESS : FAILURE;
}
