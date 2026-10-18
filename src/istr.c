#include "../include/file.h"		// processLocalIssueFileName, trackerFileExists
#include "../include/parser.h"		// parseMode
#include "../include/issue.h"		// createIssue

#include <stdio.h>          		// printf
#include <stdlib.h>					// malloc, free

// to move in another file
#define MAX_SIZE_LINE	256

// global variables
int g_NoFile;		// set to 0 if a tracker file exists in current directory.
int g_LineCount;	// number of entries in tracker file.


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
	g_LineCount = countLinesInFile(fullPath);

	int userMode = parseMode(argv[1]);
	switch(userMode) {
		// no mode valid mode was returned
		case MODE_ERROR:	printf("error\n");
							break;

		// show all issues in the current repo.
		case MODE_SHOW:		
			if(g_NoFile) {
				printf("A tracker must be initialized.\n");
				printf("Use 'istr init' to create a tracker file.\n");
				return 1;
			}
			showIssues(fullPath, g_LineCount);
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
			printf("Create an issue.\n");
			
			// check if a second argument (issue content) was provided
			if(!argv[2]) {
				printf("You must provide a content.\n");
				printf("Format is 'istr add \"<issue content>\".");
				return 1;
			}
			
			Issue newIssue = {0};
			if(!createIssue(argv[2], &newIssue)) {
				printf("Could not create issue");
				return 1;
			}

			// process issue into a string
			// hardcoded
			char line[256];
			if(!issueToLine(newIssue, &line[0], sizeof(line))) {
				printf("Could not build line.\n");
				return 1;
			}
			
			// add the processed line to the tracker
			if(!addLineToFile(fullPath, line)) {
				printf("Could not add issue to tracker file.\n");
				return 1;
			}
			printf("New issue successfully added to tracker.\n");
			displayIssue(newIssue, 0);
			g_LineCount += 1;
			showIssues(fullPath, g_LineCount);
			break;
	}			

    return 0;
}
