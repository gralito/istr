#include "../include/parser.h"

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
	else if (!strcmp(userInput, "archive"))	return MODE_ARCHIVE;
	else if (!strcmp(userInput, "manage")) 	return MODE_MANAGE;
	else	return MODE_ERROR;
}

bool parseOptionalArgs(char flag, char* userInput, int* priorityOut, char* tagOut) {
	if(flag == 't') {
		strncpy(tagOut, userInput, MAX_SIZE_TAG);	
		printf("ok tag");
	}
	else if(flag == 'p') {
		printf("userInput : %s\n", userInput);
		if(!strcmp(userInput, "low"))			*priorityOut = 0;
		else if(!strcmp(userInput, "medium"))	*priorityOut = 1;
		else if(!strcmp(userInput, "high"))		*priorityOut = 2;
	}
	return true;
}

long int parseManageFlag(char* userInput) {


	return 0;
}
