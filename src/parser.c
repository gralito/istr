#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../include/parser.h"
#include "../include/issue.h"

// move to another file
#define MAX_SIZE_TAG	16


int parseMode(char* userInput) {
	
	// get the mode from the first argument of the command line
	// return 0 (MODE_ERROR) if no mode matches
	if		(!strcmp(userInput, "show")) 	    return MODE_SHOW;		// show all issues
	else if (!strcmp(userInput, "track")) 	    return MODE_TRACK;		// initialize a tracker
    else if (!strcmp(userInput, "untrack"))     return MODE_UNTRACK;    // delete tracker
	else if (!strcmp(userInput, "add")) 	    return MODE_ADD;		// add an issue to the tracker
	else if (!strcmp(userInput, "close")) 	    return MODE_CLOSE;		// close an issue
    else if (!strcmp(userInput, "scope"))       return MODE_SCOPE;      // focus on an issue
    else if (!strcmp(userInput, "unscope"))     return MODE_UNSCOPE;    // remove issue from focus
	else if (!strcmp(userInput, "clear"))	    return MODE_CLEAR;		// remove all issues from current tracker
	else if (!strcmp(userInput, "manage")) 	    return MODE_MANAGE;		// modify an issue
	else if (!strcmp(userInput, "remove")) 	    return MODE_REMOVE;		// remove an issue
	else if (!strcmp(userInput, "help")) 	    return MODE_HELP;		// remove an issue
    // TODO: add MODE_DROP
	else									    return MODE_ERROR;		// no relevant mode was parsed
}

bool parseValue(long int flag, char* userInput, char* dataOut) {

    switch (flag) {
        case FLAG_TAG:
            if (strlen(userInput) >= MAX_SIZE_TAG)
                printf("Warning, tag is too long and will be truncated.\n");
            strncpy(dataOut, userInput, MAX_SIZE_TAG);
            break;

        case FLAG_PRIORITY:
            int priority = parsePriority(userInput);
            if (priority == -1) {
                printf("Invalid value\n");
                return false;
            }
            snprintf(dataOut, 2 * sizeof(char), "%d", priority);
            break;

        case FLAG_CONTENT:
            if (strlen(userInput) >= MAX_SIZE_CONTENT)
                printf("Warning, content is too long and will be truncated.\n");
            memcpy(dataOut, userInput, MAX_SIZE_CONTENT);
            break;
        default:
            return false;
    }
    return true;
}

long int parseFlag(char* userInput) {
	
	// parse flag from a user input
	if 		(!strcmp(userInput, "-t"))	return FLAG_TAG;
	else if	(!strcmp(userInput, "-p"))	return FLAG_PRIORITY;
	else if (!strcmp(userInput, "-c"))	return FLAG_CONTENT;
	return -1;
}

int parsePriority(char* userInput) {
	
	// priority can be low, medium or high
	if		(!strcmp(userInput, "low"))		return PRIORITY_LOW;
	else if	(!strcmp(userInput, "medium"))	return PRIORITY_MEDIUM;
	else if	(!strcmp(userInput, "high"))	return PRIORITY_HIGH;
	return -1;
}

int parseIssueId(char* userInput) {
    
    // using atoi fuction
    int result = atoi(userInput);
    if (!result) return 0;
    if (result < 1) return 0;
    
    return result;
}

int parseShowMode(char* userInput) {
    // show modes :
    //  - istr show         => show all open issues (status OPEN or SCOPED).
    //  - istr show scoped  => show only scoped issues.
    //  - istr show closed  => show all closed issues.
    int mode;

    if      (!strcmp(userInput, "closed"))       mode = SHOW_MODE_CLOSED;
    else if (!strcmp(userInput, "scoped"))       mode = SHOW_MODE_SCOPED;
    else                                         mode = SHOW_MODE_ERROR;

    return mode;
}
