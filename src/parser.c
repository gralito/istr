#include "../include/parser.h"

#include <string.h>


int parseMode(char* userInput) {
	
	// get the mode from the first argument of the command line
	// return 0 (MODE_ERROR) if no mode matches
	if		(!strcmp(userInput, "show")) return MODE_SHOW;
	else if	(!strcmp(userInput, "init")) return MODE_INIT;
	else	return MODE_ERROR;
}
