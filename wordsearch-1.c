#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declarations of the two functions you will implement
// Feel free to declare any helper functions or global variables
void printPuzzle(char** arr);
void searchPuzzle(char** arr, char* word);
int bSize;

char toUpper(char c);
int inBounds(int row, int col);
int searchFrom(char** arr, int** path, char* word, int row, int col, int k);


// Main function, DO NOT MODIFY 	
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <puzzle file name>\n", argv[0]);
        return 2;
    }
    int i, j;
    FILE *fptr;

    // Open file for reading puzzle
    fptr = fopen(argv[1], "r");
    if (fptr == NULL) {
        printf("Cannot Open Puzzle File!\n");
        return 0;
    }

    // Read the size of the puzzle block
    fscanf(fptr, "%d\n", &bSize);
    
    // Allocate space for the puzzle block and the word to be searched
    char **block = (char**)malloc(bSize * sizeof(char*));
    char *word = (char*)malloc(20 * sizeof(char));

    // Read puzzle block into 2D arrays
    for(i = 0; i < bSize; i++) {
        *(block + i) = (char*)malloc(bSize * sizeof(char));
        for (j = 0; j < bSize - 1; ++j) {
            fscanf(fptr, "%c ", *(block + i) + j);            
        }
        fscanf(fptr, "%c \n", *(block + i) + j);
    }
    fclose(fptr);

    printf("Enter the word to search: ");
    scanf("%19s", word);
    
    // Print out original puzzle grid
    printf("\nPrinting puzzle before search:\n");
    printPuzzle(block);
    
    // Call searchPuzzle to the word in the puzzle
    searchPuzzle(block, word);
    
     // Free allocated memory
    for (i = 0; i < bSize; i++)
        free(*(block + i));
    free(block);
    free(word);

    return 0;
}

void printPuzzle(char** arr) {
	// This function will print out the complete puzzle grid (arr). 
    // It must produce the output in the SAME format as the samples 
    // in the instructions.
    // Your implementation here...
    for (int i = 0; i < bSize; i++){
        for (int k = 0; k < bSize; k++){
            printf("%c ", *(*(arr + i) + k));
        }
        printf("\n");
    }
    printf("\n");
}

void searchPuzzle(char** arr, char* word) {
    // This function checks if arr contains the search word. If the 
    // word appears in arr, it will print out a message and the path 
    // as shown in the sample runs. If not found, it will print a 
    // different message as shown in the sample runs.
    // Your implementation here...
    int **path = (int**)malloc(bSize * sizeof(int*));
    for (int i = 0; i < bSize; i++){
        *(path + i) = (int*)malloc(bSize * sizeof(int));
        for (int k = 0; k < bSize; k++){
            *(*(path + i) + k) = 0;
        }
    }

    int found = 0;
    for (int i = 0; i < bSize; i++) {
        for (int j = 0; j < bSize; j++){
            if (searchFrom(arr, path, word, i, j, 0)){
                found = 1;
            }
        }
    }

    if (found == 1){
        printf("Word found!\n");
        printf("Printing the search path:\n");

        for (int i = 0; i < bSize; i++) {
            for (int j = 0; j < bSize; j++) {
                printf("%d\t", *(*(path + i) + j));
            }
            printf("\n");
        }
    } else {
        printf("Word not found!\n");
    }

     for (int i = 0; i < bSize; i++) {
        free(*(path + i));
    }
    free(path);
}

char toUpper(char c){
    if (c >= 'a' && c <= 'z'){
        return c - ('a' - 'A');
    }
    return c;
}

int inBounds(int row, int col) {
    return row >= 0 && row < bSize && col >= 0 && col < bSize;
}

int searchFrom(char** arr, int** path, char* word, int row, int col, int k) {
    if (!inBounds(row, col)) {
        return 0;
    }
    if (toUpper(*(*(arr + row) + col)) != toUpper(*(word + k))) {
        return 0;
    }
    if (*(word + k + 1) == '\0') {
        int *cell = *(path + row) + col;
        *cell = *cell * 10 + (k + 1);
        return 1;
    }

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) {
                continue;   
            }
            if (searchFrom(arr, path, word, row + dr, col + dc, k + 1)) {
                int *cell = *(path + row) + col;
                *cell = *cell * 10 + (k + 1);
                return 1;
            }
        }
    }
    return 0;

}
