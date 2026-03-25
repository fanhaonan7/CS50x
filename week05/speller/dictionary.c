// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

unsigned int word_count = 0;

bool free_node(node *n);

// TODO: Choose number of buckets in hash table
const unsigned int N = 'Z' * LENGTH + 1;

// Hash table
node *table[N] = {NULL};

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    node *n = table[hash(word)];
    while (n != NULL)
    {
        if (strcasecmp(n->word, word) == 0)
            return true;
        n = n->next;
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    // return toupper(word[0]) - 'A';
    unsigned int index = 0;
    for (int i = 0, n = strlen(word); i < n; i++)
        index += toupper(word[i]);
    return index;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Open the dictionary file
    FILE *f = fopen(dictionary, "r");
    if (f == NULL)
        return false;

    // Read each word in the file
    char word[LENGTH + 1];
    while (fscanf(f, "%s", word) == 1)
    {
        // Add each word to the hash table
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            fclose(f);
            return false;
        }

        strcpy(n->word, word);
        unsigned int index = hash(word);
        n->next = table[index];
        table[index] = n;

        word_count++;
    }
    // Close the dictionary file
    fclose(f);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    for (int i = 0; i < N; i++)
        free_node(table[i]);
    return true;
}

bool free_node(node *n)
{
    if (n == NULL)
        return true;

    free_node(n->next);
    free(n);
    return true;
}
