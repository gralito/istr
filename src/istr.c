#include "../include/file.h"		// processLocalIssueFileName, trackerFileExists
#include "../include/issue.h"
#include "../include/parser.h"

#include <stdio.h>          		// printf
#include <stdlib.h>					// malloc, free
#include <string.h>					// strlen, strcpy
#include <unistd.h>					// getcwd

// default values
#define DEFAULT_STATUS		1			// status : OPEN
#define DEFAULT_TAG			"none\0"
#define DEFAULT_PRIORITY	0			// priority : LOW

// file names
#define TRACKER_FILE		"/.istr"
#define ARCHIVE_FILE		"/.istr-archive"

#define MAX_PATH 			256

// global variables
int g_NoFile;			// set to 0 if a tracker file exists in current directory.
int g_LineCount;		// number of entries in tracker file.
char* g_FullPath;		// complete path to the tracker file.


int main(int argc, char** argv) {	

	// if no argument is provided
    // displays a message and simply leaves the program.
    if(argc < 2) {
        printf("Command requires at least one argument.\n");
        printf("See 'istr help' for further information.\n");
        return 1;
    }

	// process expected tracker file name
	if(!processFullFileName(&g_FullPath, TRACKER_FILE)) {
		printf("Could not process tracker file name.\n");
		return 1;
	}

    // check if there is a tracker file in the current directory
	// and set global variable according to the result.
	g_NoFile = (!fileExists(g_FullPath));
	g_LineCount = countLinesInFile(g_FullPath);
    

	int userMode = parseMode(argv[1]);
	switch(userMode) {
		// no mode valid mode was returned
		case MODE_ERROR:	printf("Unknown command : %s\n", argv[1]);
							break;

		// show all issues in the current repo.
		case MODE_SHOW:		
			if(g_NoFile) {
				printf("A tracker must be initialized.\n");
				printf("Use 'istr init' to create a tracker file.\n");
				return 1;
			}

            // check show archive mode
            if(argc > 2 && !strcmp(argv[2], "archive")) {

                // build archive file name
			    char archivePath[MAX_PATH];
			    strcpy(archivePath, getcwd(NULL, 0));
			    strcat(archivePath, ARCHIVE_FILE);

                // check file existence
			    if(!fileExists(archivePath)) {
				    printf("no archive file\n");
				    printf("implement creation\n");
				    return 1;
			    }

                // count lines in file
                int archiveLineCount = countLinesInFile(archivePath);

                // display archived issues
                showIssues(archivePath, archiveLineCount);
                break;
            }
            else if(argv[2]) {
                int idParsed = parseIssueId(argv[2]);    
                if(!idParsed || idParsed > g_LineCount) {
                    printf("Could not parse issue number");
                    return 1;
                }
                
                // TODO: implement function to read a specific line in the file
                FILE* file = fopen(g_FullPath, "r");
                if(!file) {
                    printf("Could not open tracker file");
                    return 1;
                }
                
                char lineToShow[MAX_SIZE_LINE];
                getLineById(file, idParsed, &lineToShow[0]);
                printf("Line : %s\n", lineToShow);

                // HACK: test display directly from line => works OK

                displayIssueFromLine(lineToShow, 0);

                /*
                // BUG: memory error to fix
                if(strcmp(lineToShow, "\n")) {
                    Issue tempIssue = {0};
                    lineToIssue(lineToShow, &tempIssue);
                    displayIssue(tempIssue, 0);
                }
                */
                return 0;

            }
			showIssues(g_FullPath, g_LineCount);
			break;

		// initialize a tracker
		case MODE_TRACK:		
			// the repos must be tracker free.
			if(!g_NoFile) {
				printf("The directory already has a tracker.\n");
				return 1;
			}

			// create a tracker file
			if(!createTrackerFile(g_FullPath)) {
				printf("Could not create tracker file.\n");
				return 1;
			}

			printf("Tracker file created.\n");
			printf("Use 'istr add' to add an issue to the tracker.\n");
			printf("To remove tracker, enter 'istr untrack'\n");
			break;

        // remove tracker file
        case MODE_UNTRACK:

            // TODO: prompt user's confirmation ?
            printf("Warning : tracker and archive files will be permanently deleted.\n");


            // remove tracker & archive file
            if(remove(g_FullPath))  printf("Could not remove tracker file.\n");
            else printf("Tracker file removed.\n");

            char* archivedPath;
            if(!processFullFileName(&archivedPath, ARCHIVE_FILE)) {
                printf("Could not process archive file name.\n");
                return 1;
            }
            if(remove(archivedPath)) printf("Could not remove archive file.\n");
            else printf("Archive file removed.\n");
            
            break;

		// add a new issue to the tracker.
		case MODE_ADD:
			// the repo must contain a tracker file
			if(g_NoFile) {
				printf("A tracker must be initialized.\n");
				printf("Use 'istr init' to create a tracker file.\n");
				return 1;
			}
			
			// check if a second argument (issue content) was provided
			if(!argv[2]) {
				printf("You must provide a content.\n");
				printf("Format is 'istr add \"<issue content>\".");
				return 1;
			}
			
			// set default values
			int status = DEFAULT_STATUS;
			int priority = DEFAULT_PRIORITY;
			char tag[16] = DEFAULT_TAG;

			// process optional args
			// -p priority 	(L/M/H)
			// -t tag		"<tag>"
			// parse optional flags -> flag + value
			if(argc > 3) {		// means a flag and a value
				if(argv[3][0] != '-') {
					printf("%s is not a valid flag.\n", argv[3]);
					return 1;
				}
				if(!parseOptionalArgs(argv[3][1], argv[4], &priority, &tag[0])) {
					printf("Could not parse optional argument.\n");
					return 1;
				}
			}

			if(argc > 5) {		// means a second pair flag/value
				if(argv[5][0] != '-') {
					printf("%s is not a valid flag.\n", argv[5]);
					return 1;
				}
				if(!parseOptionalArgs(argv[5][1], argv[6], &priority, &tag[0])) {
					printf("Could not parse optional argument.\n");
					return 1;
				}
			}

			// the user input is directly parsed into a line to append to the file.
			char line[MAX_SIZE_LINE];
			snprintf(line, MAX_SIZE_LINE, "%d %d (%s) %s\n", status, priority, tag, argv[2]);
			
			// add the processed line to the tracker
			if(!addLineToFile(g_FullPath, line)) {
				printf("Could not add issue to tracker file.\n");
				return 1;
			}
			printf("New issue successfully added to tracker.\n");
			// displayIssue(newIssue, 0);
			g_LineCount += 1;
			showIssues(g_FullPath, g_LineCount);
			break;

		case MODE_CLOSE:	
			// parse the issur number
			long int issueNumber = atol(argv[2]);
			if(!issueNumber) {
				printf("Could not parse issue number.\n");
				return 1;
			}

			if(!closeIssue(g_FullPath, issueNumber)) {
				printf("Could not close issue.\n");
				return 1;
			}

			printf("Issue #%ld closed.\n", issueNumber);
			break;

		case MODE_MANAGE:
			// change a field of the issue
			// istr manage <issueId> -<c/p/t> <newValue>
			// one field at a time
			printf("mode manage\n");

			long issueId = atol(argv[2]);
			if(!issueId) {
				printf("Issue Id must be an integer.\n");
				return 1;
			}

			// test if the issue id is valid
			if(	issueId > g_LineCount || issueId < 1) {
				printf("Issue #%ld does not exist.\n", issueId);
				return 1;
			}
			
			// parse flag
			long flag = parseFlag(argv[3]);
			if(flag == -1) {
				printf("Could not parse flag.\n");
				return 1;
			}
			if(!argv[4]) {
				printf("Missing argument.\n");
				return 1;
			}
			
			// build updated issue
			char value[MAX_SIZE_LINE];
			switch(flag) {
				case FLAG_MANAGE_CONTENT:
					// check input length
					// including the null termination
					if(strlen(argv[4]) >= MAX_SIZE_CONTENT) {
						printf("Issue content must be %d characters max.\n", MAX_SIZE_CONTENT - 1);
						return 1;
					}
					snprintf(&value[0], MAX_SIZE_CONTENT, "%s", argv[4]);
					break;

				case FLAG_MANAGE_PRIORITY:
					int newPriority = parsePriority(argv[4]);

					if(newPriority == -1) {
						printf("Could not parse priority.\n");
						return 1;
					}
					snprintf(&value[0], 2, "%d", newPriority);
					
					break;

				case FLAG_MANAGE_TAG:
					// check input length
					// including the null termination
					if(strlen(argv[4]) >= MAX_SIZE_TAG) {
						printf("Tag must be %d characters max.\n", MAX_SIZE_TAG -1);
						return 1;
					}
					snprintf(&value[0], MAX_SIZE_TAG, "%s", argv[4]);
					break;
				
				default:
					printf("Could not parse flag.\n");
					return -1;
			}
			if(!manageIssue(g_FullPath, g_LineCount, flag, &value[0], issueId)) {
				printf("Could not manage issue.\n");
				return 1;
			}

			// modify issue

			// change line
			// copy file to array
			// replace issue by updated one
			// copy array to file

			
			break;
		case MODE_CLEAN:
			// clean the issue tracker
			// file is emptied without possible way back.
			if(argc > 2) {
				printf("Too many arguments.\n");
				return 1;
			}
			
			if(!emptyFile(g_FullPath)) {
				printf("Could not reset tracker file.\n");
				return 1;
			}
			printf("Tracker was successfully cleaned.");
			break;

		case MODE_ARCHIVE:
			// copy closed issues into .istr-archive file in the same directory
			// 2 options : 	istr archive			=> archive all
			// 				istr archive <issueId>	=> archive a single issue

			// process archive file name and check file existence
			char archivePath[MAX_PATH];
			strcpy(archivePath, getcwd(NULL, 0));
			strcat(archivePath, ARCHIVE_FILE);

			if(!fileExists(archivePath)) {
				printf("no archive file\n");
				printf("implement creation\n");
				return 1;
			}

			// allocate memory for an array of strings to store issues
			char** tempArray = (char**)malloc(g_LineCount * sizeof(*tempArray));
			if(!tempArray) return 1;
			for(int i = 0; i < g_LineCount; i++) {
				tempArray[i] = malloc(MAX_SIZE_LINE * sizeof(tempArray[i]));
				if(!tempArray[i]) {
					free(tempArray);
					return 1;
				}
			}

			// open tracker file and store issues
			FILE* file = fopen(g_FullPath, "r");
			copyFileToArray(file, tempArray, g_LineCount);
			fclose(file);

			// reset tracker file before copying
			file = fopen(g_FullPath, "w");
			if(!file) return 1;
			fclose(file);

			if(argc == 2) {
				// copy all closed issues into .istr-archive
				// and open issues in .istr file (this file is reset)
				for(int i = 0; i < g_LineCount; i++) {
					if(tempArray[i][0] == '0') {
						printf("closed\n");
						if(!addLineToFile(archivePath, tempArray[i])) return 1;
					}
					else if(tempArray[i][0] == '1') {
						printf("open\n");
						if(!addLineToFile(g_FullPath, tempArray[i])) return 1;
					}
					printf("array[%d] : %s", i, tempArray[i]);
				}
			}
			else if(argc > 2) {
				long issueNum = atol(argv[2]);
				if(!issueNum) {
					printf("Issue number must be an integer");
					return 1;
				}
				for(int i = 0; i < g_LineCount; i++) {
					if(i == issueNum - 1) {
						if(!addLineToFile(archivePath, tempArray[i])) return 1;
					}
					else {
						if(!addLineToFile(g_FullPath, tempArray[i])) return 1;
					}
				}
			}

			// deallocate memory
			for(int i = 0; i < g_LineCount; i++) free(tempArray[i]);
			free(tempArray);
			break;
		
		case MODE_REMOVE:
			printf("mode remove\n");

			// istr remove <issueId>
			// additionnal args will be ignored
			// parse issue number
			long issueId1 = atol(argv[2]);
			if(!issueId1) {
				printf("Issue Id must be an integer.\n");
				return 1;
			}

			// get issues into array
			// allocate memory for an array of strings to store issues
			char** tempArray1 = (char**)malloc(g_LineCount * sizeof(*tempArray1));
			if(!tempArray1) return 1;
			for(int i = 0; i < g_LineCount; i++) {
				tempArray1[i] = malloc(MAX_SIZE_LINE * sizeof(tempArray1[i]));
				if(!tempArray1[i]) {
					free(tempArray1);
					return 1;
				}
			}

			// open tracker file and store issues
			file = fopen(g_FullPath, "r");
			copyFileToArray(file, tempArray1, g_LineCount);
			fclose(file);	

            // TODO: implement reset file
			// reset tracker file
			file = fopen(g_FullPath, "w");
			if(!file) return 1;
			fclose(file);

			// recopy array into file by skipping issue #issueId
			for(int i = 0; i < g_LineCount; i++) {
				if(i != issueId1 - 1) {
					if(!addLineToFile(g_FullPath, tempArray1[i])) return 1;
				}
			}

			// deallocate memory
			for(int i = 0; i < g_LineCount; i++) free(tempArray1[i]);
			free(tempArray1);

			break;
	}			

    return 0;
}
