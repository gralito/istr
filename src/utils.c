#include "../include/utils.h"


// create and retunr an array of <rows> strings.
// each string is <cols-1> characters long.
char** createStringArray(int rows, int cols) {

	char** array = (char**)malloc(rows * sizeof(*array));
	if(!array) return NULL;
	for(int i = 0; i < rows; i++) {
	    array[i] = malloc(cols * sizeof(array[i]));
		if(!array[i]) {
			free(array);
			return NULL;
        }
	}
    return array;
}

// delete an array of string created with createStringArray.
void deleteStringArray(char** array, int rows) {

	for(int i = 0; i < rows; i++) free(array[i]);
	free(array);
    return;
}
