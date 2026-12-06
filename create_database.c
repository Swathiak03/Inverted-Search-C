#include "main.h"

static int is_stop_word(char *word)
{
    char *stop_words[] = {
        "a", "an", "and", "are", "as", "at",
        "be", "but", "by", "for", "from",
        "in", "is", "it", "of", "on", "or",
        "the", "this", "that", "to", "was",
        "were", "with"
    };

    for (int i = 0; i < 24; i++)
    {
        if (strcmp(word, stop_words[i]) == 0)
            return 1;
    }

    return 0;
}

int create_database(Flist *head, hash table[])
{
    if (head == NULL)
        return FAILURE;

    int files_read = 0;

    while (head != NULL)
    {
        FILE *fptr = fopen(head->filename, "r");

        if (fptr == NULL)
        {
            printf("Unable to open %s\n", head->filename);
            head = head->link;
            continue;
        }

        char word[WORD_SIZE];
        int ch, i = 0, overflow = 0;

        while ((ch = fgetc(fptr)) != EOF)
        {
            if (isalpha((unsigned char)ch))
            {
                if (i < WORD_SIZE - 1 && !overflow)
                    word[i++] = (char)tolower((unsigned char)ch);
                else
                    overflow = 1;
            }
            else
            {
                if (i > 0 && !overflow)
                {
                    word[i] = '\0';

                    if (!is_stop_word(word))
                        upload_to_hashtable(word, head->filename, table);
                }

                i = 0;
                overflow = 0;
            }
        }

        if (i > 0 && !overflow)
        {
            word[i] = '\0';

            if (!is_stop_word(word))
                upload_to_hashtable(word, head->filename, table);
        }

        fclose(fptr);
        files_read++;
        head = head->link;
    }

    return (files_read > 0) ? SUCCESS : FAILURE;
}