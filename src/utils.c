#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/utils.h"


// create and retunr an array of <rows> strings.
// each string is <cols-1> characters long.
char** createStringArray(int rows, int cols) {

	char** array = (char**)malloc(rows * sizeof(*array));
	if (!array) return NULL;
	for (int i = 0; i < rows; i++) {
	    array[i] = malloc(cols * sizeof(array[i]));
		if (!array[i]) {
			free(array);
			return NULL;
        }
	}
    return array;
}

// delete an array of string created with createStringArray.
void deleteStringArray(char** array, int rows) {

	for (int i = 0; i < rows; i++) free(array[i]);
	free(array);
    return;
}

// get the user confirmation
bool userConfirm() {
    
    // the caller asks the question.
    printf("Proceed ? [y]es / [n]o\n >> ");
    
    char* answer = malloc(2 * sizeof(answer));
    if (!answer) {
        printf("Could not allocate memory.\nAborted\n");
        return false;
    }
    if (!fgets(answer, 2, stdin)) {
        printf("Could not get answer.\nAborted.\n");
        free(answer);
        return false;
    }
    if (!strcmp(answer, "y")) {
        free(answer);
        return true;
    }
    printf("Aborted.\n");
    free(answer);
    return false;
}
