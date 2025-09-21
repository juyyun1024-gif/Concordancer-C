#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "concordancer.h"

#define MAX_CMD_LEN 256

// Helper function to clean words
void clean_word(char *word) {
    int len = strlen(word); // calculate the length of word
    while (len > 0 && (isspace(word[len - 1]) || word[len - 1] == '\r')) { // it checks the last character and trims trailers
        len--; // decrease length
    }
    word[len] = '\0'; // terminates the string at the new len position
}

// Compare function for sorting
int compare_nodes(const void *a, const void *b) {
    const list_node_t *nodeA = *(const list_node_t **)a; // dereferences a to retrieve the actual list_node_t (a pointer to a node)
    const list_node_t *nodeB = *(const list_node_t **)b; // vice versa

    if (nodeA->count != nodeB->count) {
        return nodeB->count - nodeA->count; // descending count
    }
    return strcmp(nodeA->word, nodeB->word); // if counts are equal, go by alphabetical
}

// Create Hash Table
table_t *create_table() {
    table_t *table = (table_t *)malloc(sizeof(table_t)); // intializes and allocates memory space for a new hash table
    if (!table) return NULL; // if failed return NULL
    table->length = INITIAL_HASH_TABLE_SIZE; // intializes size
    table->array = (list_node_t **)calloc(table->length, sizeof(list_node_t *)); //allocates memory for the array of linked list
    if (!table->array) { // if allocation failed, free and return NULL
        free(table);
        return NULL;
    }
    return table;
}
// Create Concordancer
concordancer_t *create_concordancer() {
    concordancer_t *cord = (concordancer_t *)malloc(sizeof(concordancer_t)); // allocates memory space
    if (!cord) return NULL; // if failed return NULL
    cord->table = create_table();
    if (!cord->table) {
        free(cord);
        return NULL; // if memory allocation failed free and return NULL
    }
    cord->size = 0;
    return cord;
}

// Hash Function, http://www.cse.yorku.ca/~oz/hash.html
int hash_code(const char* word) { 
    unsigned long hash = 5381;
    int c;
    while ((c = *word++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % INITIAL_HASH_TABLE_SIZE;
}

// Insert Word
int cord_insert(concordancer_t *cord, const char *word) {
    if (!cord || !word) return -1;  // check if cord or word is NULL

    char clean[MAX_WORD_LEN];
    strncpy(clean, word, MAX_WORD_LEN); // copies word into clean buffer up to MAX_WORD_LEN
    clean[MAX_WORD_LEN - 1] = '\0'; // ensure string is null-terminated
    clean_word(clean); // remove any trailers

    int index = hash_code(clean);

    list_node_t *node = cord->table->array[index];
    while (node) {
        if (strcmp(node->word, clean) == 0) {
            return -1; // Word already exists
        }
        node = node->next; // move on to next node
    }

    node = (list_node_t *)malloc(sizeof(list_node_t)); // allocates new node memory
    if (!node) return -1;

    strncpy(node->word, clean, MAX_WORD_LEN);
    node->word[MAX_WORD_LEN - 1] = '\0';  // Ensure null-termination
    node->count = 0;
    node->next = cord->table->array[index]; // insert node at the head at array index
    cord->table->array[index] = node;

    cord->size++;

    return 0;
}

// Query Word
int cord_query(concordancer_t *cord, const char *word) {
    if (!cord || !word) return -1;

    char clean[MAX_WORD_LEN];
    strncpy(clean, word, MAX_WORD_LEN);
    clean[MAX_WORD_LEN - 1] = '\0';
    clean_word(clean);

    int index = hash_code(clean);

    list_node_t *node = cord->table->array[index]; // get head of the linked-list at calculated hash index
    while (node) { // traverse linked list
        if (strcmp(node->word, clean) == 0) { // if found
            node->count++; // increase the count
            return 0;
        }
        node = node->next; // continues to search
    }

    return -1; // not found
}

// Print Concordancer
void cord_print(const concordancer_t *cord) {
    if (!cord) return; // check if cord is null

    list_node_t **nodes = malloc(cord->size * sizeof(list_node_t *)); // allocates memory
    int index = 0; // tracks current index

    for (unsigned int i = 0; i < cord->table->length; i++) { // iterate over each bucket
        list_node_t *node = cord->table->array[i];
        while (node) { // traverse
            nodes[index++] = node;
            node = node->next;
        }
    }

    qsort(nodes, cord->size, sizeof(list_node_t *), compare_nodes); // C standard library function

    for (unsigned int i = 0; i < cord->size; i++) { // print each word and counts after sorting
        printf("%s %d\n", nodes[i]->word, nodes[i]->count);
    }

    free(nodes); // free allocated memory
}

// Debug function to print linked list at a given index
/*void print_linked_list(concordancer_t *cord, int index) {*/
/*    printf("[DEBUG] Linked List at index %d: ", index);*/
/*    list_node_t *node = cord->table->array[index];*/
/*    while (node) {*/
/*        printf("%s -> ", node->word);*/
/*        node = node->next;*/
/*    }*/
/*    printf("NULL\n");*/
/*}*/

//reset counts
void cord_reset(concordancer_t *cord) {
    if (!cord) return;
    for (unsigned int i = 0; i < cord->table->length; i++) { // cord->table->length is total buckets
        list_node_t *node = cord->table->array[i]; // points to the head of linked list at index i
        while (node) { // traverse
            node->count = 0;
            node = node->next;
        }
    }
}

void cord_free(concordancer_t *cord) {
    if (!cord) return; // prevents errors like segmentation fault
    if (cord->table) { // if concordancer has an allocated hash table
        for (unsigned int i = 0; i < cord->table->length; i++) { // iterate through buckets
            list_node_t *node = cord->table->array[i];
            while (node) { // traverse linked list in the bucket
                list_node_t *temp = node;
                node = node->next;
                free(temp);
            }
        }
        free(cord->table->array); // frees the array with pointers toward bucket
        free(cord->table); // free actual hash table
    }
    free(cord); // and free cord itself
}



// Read Concordancer from File
concordancer_t *read_cord_from_text_file(const char *file_name) {
    FILE *file = fopen(file_name, "r"); // open file to read
    if (!file) return NULL; // if non existent or cannot open return null

    concordancer_t *cord = create_concordancer(); // create empty concordancer
    if (!cord) { // if null, return NULL
        fclose(file);
        return NULL;
    }

    char word[MAX_WORD_LEN];
    while (fscanf(file, "%127s", word) == 1) { // reads one word at a time with max 127 characters
        clean_word(word); // removes potential trailer
        cord_insert(cord, word); // inserts cleaned word
    }

    fclose(file);
    return cord; // final and return
}

// Write Concordancer to File
int write_cord_to_text_file(const concordancer_t *cord, const char *file_name) {
    FILE *file = fopen(file_name, "w"); // create or overwrite file to write
    if (!file) return -1; // check whether file has opened successfully

    // iterate through hash table and write each word with its count to file
    for (unsigned int i = 0; i < cord->table->length; i++) {
        list_node_t *node = cord->table->array[i];
        while (node) {
            fprintf(file, "%s %d\n", node->word, node->count);
            node = node->next;
        }
    }

    fclose(file); // closes the file
    return 0; // indicate success
}