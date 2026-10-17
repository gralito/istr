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

    // check if there is a tracker file in the current directory
	// and set global variable according to the result.
	g_NoFile = (!trackerFileExists(fullPath));

	int userMode = parseMode(argv[1]);
	switch(userMode) {
		// no mode valid mode was returned
		case MODE_ERROR:	printf("error\n");
							break;

		// show all issues in the current repo.
		case MODE_SHOW:		printf("show all issues\n");
							break;

		// initialize a tracker
		case MODE_INIT:		
			// the repos must be tracker free.
			if(!g_NoFile) {
				printf("The directory already has a tracker.\n");
				return 1;
			}

			// create a tracker file
			if(!createTrackerFile(fullPath)) {
				printf("Could not create tracker file.\n");
				return 1;
			}

			printf("Tracker file created.\n");
			printf("Use 'istr add' to add an issue to the tracker.\n");
			break;

		// add a new issue to the tracker.
		case MODE_ADD:
			// the repo must contain a tracker file
			if(g_NoFile) {
				printf("A tracker must be initialized.\n");
				printf("Use 'istr init' to create a tracker file.\n");
				return 1;
			}
			printf("Create an issue");
			break;

	}			

    return 0;
}
