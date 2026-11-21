#include <stdbool.h>
#include <stdio.h>          		// printf
#include <string.h>					// strlen, strcpy
#include <unistd.h>					// getcwd

#include "../include/file.h"
#include "../include/issue.h"
#include "../include/parser.h"
#include "../include/utils.h"
#include "../include/defs.h"


// global variables
bool g_NoFile;			// set to 0 if a tracker file exists in current directory.
int g_LineCount;		// number of entries in tracker file.


int main(int argc, char** argv) {	

    // if no argument is provided
    // displays a message and leaves the program.
    if(argc < 2) {
        printf("Command requires at least one argument.\n");
        printf("See 'istr help' for further information.\n");
        return 1;
    }

    // process paths (tracker file)
    char* g_TrackerPath = getcwd(NULL, 0);
    strcat(g_TrackerPath, TRACKER_FILE);
    printf("tracker path : %s\n", g_TrackerPath);

    // check if a tracker file already exists
    g_NoFile = !fileExists(g_TrackerPath);
    // count actual number of issues
    g_LineCount = countLinesInFile(g_TrackerPath);

    /*
    // archive file (save for later)
    char* g_ArchivePath = getcwd(NULL, 0);
    strcat(g_ArchivePath, ARCHIVE_FILE);
    printf("archive path : %s\n", g_ArchivePath);
    */

    switch(parseMode(argv[1])) {
		// no mode valid mode was returned
		case MODE_ERROR:	printf("Unknown command : %s\n", argv[1]);
							break;

		// show all issues in the current repo.
		case MODE_SHOW:		
			if(g_NoFile) {
				printf("A tracker must be initialized.\n");
				printf("Use 'istr track' to create a tracker file.\n");
				return 1;
			}

            // show a specific issue
            // an issue id may have been provided
            if(argc > 2) {
                int idParsed = parseIssueId(argv[2]);    
                if(!idParsed || idParsed > g_LineCount) {
                    printf("Could not parse issue number");
                    return 1;
                }
                
                FILE* file = fopen(&g_TrackerPath[0], "r");
                if(!file) {
                    printf("Could not open tracker file");
                    return 1;
                }
                
                char lineToShow[MAX_SIZE_LINE];
                getLineById(file, idParsed, &lineToShow[0]);
                displayIssueFromLine(lineToShow, 0);

                return 0;
            }

            // 'istr show' displays all current issues.
			if(!showIssues(g_TrackerPath, g_LineCount)) {
                printf("Could not display issues.\n");
                return 1;
            }
			break;

		// initialize a tracker
		case MODE_TRACK:		
			// the repos must be tracker free.
			if(!g_NoFile) {
				printf("The directory already has a tracker.\n");
				return 1;
			}
            
			// create a tracker file
			if(!createFile(&g_TrackerPath[0])) {
				printf("Could not create tracker file.\n");
				return 1;
			}
			printf("Tracker file created.\n");
			printf("Use 'istr add' to add an issue to the tracker.\n");
			break;

        // tracker file is removed.
        // user is prompted because files removal cannot be undone.
        case MODE_UNTRACK:

            // TODO: prompt user's confirmation ?
            printf("Warning : tracker and archive files will be permanently deleted.\n");

            // remove tracker file
            if(remove(&g_TrackerPath[0]))  printf("Could not remove tracker file.\n");
            else printf("Tracker file removed.\n");

            break;

		// add a new issue to the tracker.
		case MODE_ADD:
			// the repo must contain a tracker file
			if(g_NoFile) {
				printf("A tracker must be initialized.\n");
				printf("Use 'istr init' to create a tracker file.\n");
				return 1;
			}

            // new version of issue adding
            // command is 'istr add' then user is prompted
            // for tag, priority and content
            
            int status = DEFAULT_STATUS;
            int priority = DEFAULT_PRIORITY;
            char* tag = malloc(MAX_SIZE_TAG * sizeof(char));
            char* content = malloc(MAX_SIZE_CONTENT * sizeof(char));

            // prompt priority (high, medium, low)
            printf("Priority : \n(high, medium, low)\n >> ");
            char* priorityInput = malloc(7 * sizeof priorityInput);
            if(!fgets(priorityInput, 7, stdin)) {
                printf("Could not read priority");
                return 1;
            }
            priorityInput[strlen(priorityInput) - 1] = '\0';    // remove the '\n' at the end of the input
            priority = parsePriority(priorityInput);

            // prompt tag
            printf("Tag :\n >> ");

            if(!fgets(tag, MAX_SIZE_TAG, stdin)) {
                printf("Could not read tag.\n");
                return 1;
            }
            tag[strlen(tag) - 1] = '\0';
            printf("size : %zu\n", strlen(tag));
            puts("Content :");
            if(!fgets(content, MAX_SIZE_CONTENT, stdin)) {
                printf("Could not read content.\n");
                return 1;
            }
            content[strlen(content) - 1] = '\0';
            printf("Content : %s\n", content);
			/*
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
            */

			// the user input is directly parsed into a line to append to the file.
			char line[MAX_SIZE_LINE];
			snprintf(line, MAX_SIZE_LINE, "%d %d (%s) %s\n", status, priority, tag, content);
			printf("Line : %s\n", line);

            
			// add the processed line to the tracker
			if(!addLineToFile(&g_TrackerPath[0], line)) {
				printf("Could not add issue to tracker file.\n");
				return 1;
			}
            
			printf("New issue successfully added to tracker.\n");
			// displayIssue(newIssue, 0);
			g_LineCount += 1;
			// showIssues(&g_TrackerPath[0], g_LineCount);
			
            free(tag);
            free(content);
            break;

		case MODE_CLOSE:	
			// parse the issur number
			long int issueNumber = atol(argv[2]);
			if(!issueNumber) {
				printf("Could not parse issue number.\n");
				return 1;
			}

			if(!closeIssue(&g_TrackerPath[0], issueNumber)) {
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
			if(!manageIssue(&g_TrackerPath[0], g_LineCount, flag, &value[0], issueId)) {
				printf("Could not manage issue.\n");
				return 1;
			}
			break;

		case MODE_CLEAN:
			// clean the issue tracker
			// file is emptied without possible way back.
			if(argc > 2) {
				printf("Too many arguments.\n");
				return 1;
			}
			
			if(!emptyFile(&g_TrackerPath[0])) {
				printf("Could not reset tracker file.\n");
				return 1;
			}
			printf("Tracker was successfully cleaned.");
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
            char** tempArray1 = createStringArray(g_LineCount, MAX_SIZE_LINE);
            if(!tempArray1) {
                printf("Could not create array");
                return 1;
            }

			// open tracker file and store issues
			FILE* file = fopen(&g_TrackerPath[0], "r");
			copyFileToArray(file, tempArray1);
			fclose(file);	

            // TODO: implement reset file
			// reset tracker file
			file = fopen(&g_TrackerPath[0], "w");
			if(!file) return 1;
			fclose(file);

			// recopy array into file by skipping issue #issueId
			for(int i = 0; i < g_LineCount; i++) {
				if(i != issueId1 - 1) {
					if(!addLineToFile(&g_TrackerPath[0], tempArray1[i])) return 1;
				}
			}

			// deallocate memory
            deleteStringArray(tempArray1, g_LineCount);
			break;
	}			

    return 0;
}
