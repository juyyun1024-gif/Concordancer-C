#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "concordancer.h"

#define MAX_CMD_LEN 128

// a helper function to run a concordance on a specific file
// 'file_name': Name of the file to spell check
// 'cord': A concordancer containing valid words
int concordance_file(const char *file_name, concordancer_t *cord) {
    FILE *file = fopen(file_name, "r");
    if (!file) return -1; // indicates failure

    char word[MAX_WORD_LEN];
    int ch; // used to read characters from the file one at a time

    while ((ch = fgetc(file)) != EOF) { // loop until reaching end of file, fgetc will read next character and stores in ch, and returns EOF indicating the end of file
        if (isalpha(ch)) { // checks if ch is alphabetic letter
            ungetc(ch, file); // puts the character back to the file stream because fscanf will handle
            fscanf(file, "%127s", word); // reads full word and stores in word
            int len = strlen(word);
            while (len > 0 && (isspace(word[len - 1]) || word[len - 1] == '\r')) {
                len--;
            }
            word[len] = '\0';

            if (cord_query(cord, word) == -1) { // check if words exist in the concordancer
                printf("%s[X]", word);
            } else {
                printf("%s", word);
            }
        } else {
            putchar(ch); // handles non alphabetic letters
        }
    }

    fclose(file);
    return 0; // final and return
}    
/*
 * This is in general *very* similar to the list_main file seen in lab
 */
// Main Function
int main(int argc, char *argv[]) {
    concordancer_t *cord = create_concordancer();

    if (argc > 1) { // checks if filename is provided 
        concordancer_t *loaded_cord = read_cord_from_text_file(argv[1]); // attempts to load the concordancer data from the file
        if (loaded_cord) {
            cord_free(cord); // prevents memory leaks
            cord = loaded_cord; // replaces old one
        } else {
            printf("Failed to read word list from text file\n");
            cord_free(cord);
            return -1;
        }
    }
    
    if (argc > 2) {
      printf("Word list successfully loaded from text file\n");
      if (concordance_file(argv[2], cord) != 0){ // spell check/concordancer check on second file
        printf("Concordance check failed\n");
      }
      
      cord_free(cord);
      return 0; // free memory and return
    }

    char cmd[MAX_CMD_LEN];
    printf("CSCI 2021 Concordancer System\n");
    printf("Commands:\n");
    printf("  add <word>:              adds a new word to concordancer\n");
    printf("  query <word>:            queries for a word\n");
    printf("  print:                   shows all words currently in the concordancer\n");
    printf("  reset:                   resets all word counts to 0 in the concordancer\n");
    printf("  load <file_name>:        reads in word list from a file\n");
    printf("  save <file_name>:        writes concordancer to a file\n");
    printf("  concordance <file_name>: runs a concordance and spell check on the specified file\n");
    printf("  exit:                    exits the program\n");

    while (1) {
        printf("concordance_check> ");
        if (fgets(cmd, MAX_CMD_LEN, stdin) == NULL) { // reads user input and if detects EOF break and return
            break;
        }

        if (strncmp(cmd, "add", 3) == 0) {
            char word[MAX_WORD_LEN];
            sscanf(cmd + 4, "%s", word);
            cord_insert(cord, word);
        } 
        
        else if (strncmp(cmd, "query", 5) == 0) {
            char word[MAX_WORD_LEN];
            sscanf(cmd + 6, "%s", word);
            if (cord_query(cord, word) == 0) {
                printf("'%s' present in concordancer\n", word);
            } else {
                printf("'%s' not found\n", word);
            }
        } 
        
        else if (strncmp(cmd, "print", 5) == 0) {
            cord_print(cord);
        } 
        
        else if (strncmp(cmd, "reset", 5) == 0) {
            cord_reset(cord);
        } 
        
        else if (strncmp(cmd, "load", 4) == 0) {
            char file_name[MAX_CMD_LEN];
            sscanf(cmd + 5, "%s", file_name);
            concordancer_t *new_cord = read_cord_from_text_file(file_name);
            if (new_cord) {
                cord_free(cord);
                cord = new_cord;
                printf("Word list successfully read from text file\n");
            } else {
                printf("Failed to read word list from text file\n");
            }
        } 
        
        else if (strncmp(cmd, "save", 4) == 0) {
            char file_name[MAX_CMD_LEN];
            sscanf(cmd + 5, "%s", file_name);
            if (write_cord_to_text_file(cord, file_name) == 0) {
                printf("Concordance successfully written to text file\n");
            } else {
                printf("Failed to write to text file\n");
            }
        } 
        
        else if (strncmp(cmd, "concordance", 11) == 0) {
            char file_name[MAX_CMD_LEN];
            sscanf(cmd + 12, "%s", file_name);
            if (concordance_file(file_name, cord) != 0) {
                printf("Concordance check failed\n");
            }
        } 
        
        else if (strncmp(cmd, "exit", 4) == 0) {
            break;
        } 
        
        else {
            printf("Unknown command %s\n", cmd);
        }
    }

    cord_free(cord);
    return 0;
}