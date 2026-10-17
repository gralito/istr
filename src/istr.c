#include "../include/file.h"		// processLocalIssueFileName, trackerFileExists
#include "../include/parser.h"		// parseMode

#include <stdio.h>          		// printf


// global variables
// g_NoFile set to 0 if a tracker file is already 
// present when the command is launched.
int g_NoFile;


int main(int argc, char** argv) {

    // if no argument is provided
    // displays a message and simply leaves the program.
    if(argc < 2) {
        printf("Command requires at least one argument.\n");
        printf("See 'istr help' for further information.\n");
        return 1;
    }

	// process expected tracker file name
	char* fullPath;
	if(!processTrackerFileName(&fullPath)) {
		printf("Could not process tracker file name.\n");
		return 1;
	}
	printf("full path : %s\n", fullPath);

    // check if there is a tracker file in the current directory
	// and set global variable according to the result.
	g_NoFile = (!trackerFileExists(fullPath));

	int userMode = parseMode(argv[1]);
	switch(userMode) {
		case MODE_ERROR:	printf("error\n");
							break;
		case MODE_SHOW:		printf("show all issues\n");
							break;
		case MODE_CREATE:	printf("create a tracker\n");
							break;
	}		

    return 0;
}
