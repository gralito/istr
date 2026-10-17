#include "../include/file.h"		// processLocalIssueFileName

#include <stdio.h>          		// printf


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
	if(!trackerFileExists(fullPath)) {
		printf("Issue file does not exist.\n");
		return 1;
	}

    return 0;
}
