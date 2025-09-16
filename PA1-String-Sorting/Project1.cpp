// ECE 312(H) PA1
// Pranav Krishnan
// PK23377
// Spring 2025
// Speight 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
    Wring a function to sort the words in 'words[]' and then print them to the console.
    Should check if any of the inputs are whitespaces ever, those shouldnt count into the comparison
    first check if first characters are white spaces then traverse to the first char, after that keep iterating till reach null or whitespace
*/
int my_isspace(int x) {
    return(x == ' ' || x == '\t' || x == '\n' || x == '\v');

}

int compare(const void *a, const void *b) {
    const char **word1 = (const char **)a;
    const char **word2 = (const char **)b;
    return strcmp(*word1, *word2); // Lexicographic order
}
void printSortedWords(char words[]) {

    int count = 0 ;
    char *copy_words = strdup(words);
    if (!copy_words) {
    fprintf(stderr, "Memory allocation failed\n");
    return;
    }

    char *ptr1 = copy_words; 
    char** word_array = (char**)malloc(100 * sizeof(char*));
    
    if (!word_array) {
    fprintf(stderr, "Malloc failed\n");
    free(copy_words); //Free memory
    return;
    }
    while(*ptr1 != '\0' ){ //while the value at the words pointer is !0 aka not null we keep grabbing values
        while(my_isspace(*ptr1) != 0 && *ptr1 != '\0'){ //checks between start/first word and next word to skip all the spaces till we find a non space and non null
               ptr1++;
            }// made it to a word
            if (*ptr1 == '\0'){

                break;// break we have hit the end
            }

            
            // saving the top of this string
            word_array[count] = ptr1; // Store address of the word
            count++;
            while(*ptr1 != '\0' && !my_isspace(*ptr1)) {//continue looping while we have characters
            
            ptr1++;
            
            
            }
            if (*ptr1 == '\0'){
                
                break;// break we have hit the end
            }else{
            // its a space so insert a null then continue checking for another word
            
            *ptr1 = '\0';// setting in a null char 
            ptr1++;   // incrementing going back up to check for next word
        }
    }

//need to increment words then set ptr1 to words again

    
    // now we have address of each word till null stored in word_array
    // must take this array and sort it


    qsort(word_array, count, sizeof(char*), compare);// size is of a ptr
    
    for(int i= 0; i < count; i++){
 
        printf("%s \n", word_array[i]);

    }
    free(copy_words);
    free(word_array);
    
}
