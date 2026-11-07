// file.c
// contains tool functions to operate on files.

// includes
#include <stdbool.h>
#include <stdio.h>			// printf
#include <string.h>			// strcat
#include <unistd.h>			// getcwd

#include "../include/file.h"

// definitions
// TODO: move to a separate file containing all constants and config values
#define MAX_SIZE_LINE		256

// functions

bool processFileName(char** pathOut, char* fileName) {
	
    // process working directory
    *pathOut = getcwd(NULL, 0);
	if(pathOut == NULL) return false;

    // append specific filename to working directory
	strcat(*pathOut, fileName);

	return true;
}

bool fileExists(char* path) {

	FILE* istrFile = fopen(path, "r");
	if(!istrFile) return false;
	fclose(istrFile);
	return true;
}

// TODO: rename as createFile - must also create archive file
bool createTrackerFile(char* path) {

	FILE* trackerFile = fopen(path, "w");
	if(!trackerFile) return false;
	fclose(trackerFile);
	return true;
}

bool addLineToFile(char* path, char* line) {

	FILE* file = fopen(path, "a");
	if(!file) return false;
	
	if(fputs(line, file) == EOF) {
		fclose(file);
		return false;
	}
	fclose(file);
	return true;
}

int countLinesInFile(char* path) {

	FILE* file = fopen(path, "r");
	if(!file) return 0;
	int counter = 0;
	char buffer[MAX_SIZE_LINE];

	while(fgets(buffer, sizeof(buffer), file) != NULL)
		counter += 1;
	return counter;
}

long getPositionInFile(FILE* file, int issueId) {
	
	long position = 0;

	for(int i = 0; i < issueId; i++) {
		char buffer[MAX_SIZE_LINE];
		position = ftell(file);
		fgets(buffer, sizeof(buffer), file);
	}
	return position;
}

bool changeLineCharacter(FILE* file, long position, char c) {
	
	rewind(file);
	fseek(file, position, SEEK_SET);
	if(fputc(c, file) == EOF) return false;
	
	return true;
}

bool copyFileToArray(FILE* file, char** arrayOut) {
	
	char buffer[MAX_SIZE_LINE];
	int counter = 0;

	while(fgets(buffer, sizeof(buffer), file) != NULL) {
		snprintf(arrayOut[counter], MAX_SIZE_LINE, "%s", buffer);
		counter += 1;
	}
	return true;
}

/*
bool copyArrayToFile(char* path, char** array) {
    // TODO: to implement
	return true;
}
*/

// reset a file content
bool emptyFile(char* path) {

	FILE* file = fopen(path, "w");
	if(!file) return false;
	if(fclose(file) == EOF) return false;
	return true;
}

// store a line with a specific id in lineOut variable
bool getLineById(FILE* file, int lineNumber, char* lineOut) {
    char buffer[MAX_SIZE_LINE];
    int counter = 0;
    while(fgets(buffer, sizeof(buffer), file) != NULL) {
        if(++counter == lineNumber) {
            snprintf(lineOut, MAX_SIZE_LINE, "%s", buffer);
            return true;
        }
    }
    return false;
}
