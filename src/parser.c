#include "../include/parser.h"
#include "../include/issue.h"

#include <stdio.h>
#include <string.h>

// move to another file
#define MAX_SIZE_TAG	16


int parseMode(char* userInput) {
	
	// get the mode from the first argument of the command line
	// return 0 (MODE_ERROR) if no mode matches
	if		(!strcmp(userInput, "show")) 	return MODE_SHOW;
	else if	(!strcmp(userInput, "init")) 	return MODE_INIT;
	else if	(!strcmp(userInput, "add")) 	return MODE_ADD;
	else if (!strcmp(userInput, "close")) 	return MODE_CLOSE;
	else if (!strcmp(userInput, "clean"))	return MODE_CLEAN;
	else if (!strcmp(userInput, "archive"))	return MODE_ARCHIVE;
	else if (!strcmp(userInput, "manage")) 	return MODE_MANAGE;
	else									return MODE_ERROR;
}

bool parseOptionalArgs(char flag, char* userInput, int* priorityOut, char* tagOut) {
	if(flag == 't') strncpy(tagOut, userInput, MAX_SIZE_TAG);	
	else if(flag == 'p') {
		*priorityOut = parsePriority(userInput);
		if(*priorityOut == -1)	return false;
	}
	return true;
}

long int parseFlag(char* userInput) {
	
	// parse the flag in manage mode
	if 		(!strcmp(userInput, "-t"))	return FLAG_MANAGE_TAG;
	else if	(!strcmp(userInput, "-p"))	return FLAG_MANAGE_PRIORITY;
	else if (!strcmp(userInput, "-c"))	return FLAG_MANAGE_CONTENT;
	return -1;
}

int parsePriority(char* userInput) {
	
	// priority can be low, medium or high
	if		(!strcmp(userInput, "low"))		return PRIORITY_LOW;
	else if	(!strcmp(userInput, "medium"))	return PRIORITY_MEDIUM;
	else if	(!strcmp(userInput, "high"))	return PRIORITY_HIGH;
	return -1;
}

