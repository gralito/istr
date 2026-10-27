#include <stdlib.h>
#include <stdio.h>
#include <string.h>


char** buildStringArray(int nbLines, int lineSize) {
	
	char** array = (char**) malloc(nbLines * sizeof(char*));
	if(!array)	return NULL;

	for(int i = 0; i < nbLines; i++) {
		array[i] = (char*) malloc(lineSize * sizeof(char));
		if(!array[i]) {
			free(array);
			return NULL;
		}
	}
	return array;
}

void freeStringArray(char** array) {

	for(int i = 0; i < strlen(array[0]); i++) free(array[i]);
	free(array);
}

