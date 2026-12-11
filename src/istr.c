#include <stdbool.h>
#include <stdio.h>          		
#include <string.h>
#include <unistd.h>

#include "../include/file.h"
#include "../include/issue.h"
#include "../include/parser.h"
#include "../include/utils.h"
#include "../include/defs.h"


// global variables
bool g_NoFile;			// set to 0 if a tracker file exists in current directory.
int g_LineCount = 0;	// number of entries in tracker file.


int main(int argc, char** argv) {	
    // >> 'istr'
    // no argument is provided. display an error message and leaves the program
    // with exit code 1.
    if(argc < 2) {
        printf("Command requires at least one argument.\n");
        printf("See 'istr help' for further information.\n");
        return 1;
    }

    // process path (tracker file)
    // TODO: implement archive file path
    char* g_TrackerPath = getcwd(NULL, 0);
    strcat(g_TrackerPath, TRACKER_FILE);
    printf("tracker path : %s\n", g_TrackerPath);

    // check if a tracker file already exists
    g_NoFile = !fileExists(g_TrackerPath);

    // count actual number of issues
    if(!g_NoFile)
        g_LineCount = countLinesInFile(g_TrackerPath);

    // TODO: implement arrays : all, open(open + scoped), scoped, closed 
    // default => open + scoped
    // istr show, show all, show closed, show scoped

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
			printf("Use 'istr add \"<issue>\"' to add an issue to the tracker.\n");
			break;

        // tracker file is removed.
        // user is prompted because files removal cannot be undone.
        case MODE_UNTRACK:

            printf("Warning : tracker file will be permanently deleted.\n");
            printf("Proceed ? ([y]es / [n]o)\n >> ");
            
            char* userConfirmation = malloc(4 * sizeof(*userConfirmation));
            if(!fgets(userConfirmation, 4, stdin)) {
                return 1;
            }
            if(!strcmp(userConfirmation, "n\n")) {
                printf("Aborted.\n");
                return 1;
            }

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

            // command is 'istr add' then user is prompted
            // for tag, priority and content
            
            int status = DEFAULT_STATUS;
            int priority = DEFAULT_PRIORITY;
            char* tag = malloc(MAX_SIZE_TAG * sizeof(char));
            char* content = malloc(MAX_SIZE_CONTENT * sizeof(char));

            // prompt priority (high, medium, low)
            printf("Priority : \n(high, medium, low)\n >> ");
            char* priorityInput = malloc(8 * sizeof priorityInput);
            if(!fgets(priorityInput, 8, stdin)) {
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
            tag[strcspn(tag, "\n")] = '\0';
            
            // prompt content
            puts("Content :");
            if(!fgets(content, MAX_SIZE_CONTENT, stdin)) {
                printf("Could not read content.\n");
                return 1;
            }
            content[strcspn(content, "\n")] = '\0';

			// the user input is directly parsed into a line and append to the file.
			char line[MAX_SIZE_LINE];
			snprintf(line, MAX_SIZE_LINE, "%d %d (%s) %s\n", status, priority, tag, content);
            
			// add the processed line to the tracker
			if(!addLineToFile(&g_TrackerPath[0], line)) {
				printf("Could not add issue to tracker file.\n");
				return 1;
			}
            
			printf("New issue successfully added to tracker.\n");
			g_LineCount += 1;
			showIssues(&g_TrackerPath[0], g_LineCount);
			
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

        case MODE_SCOPE:
            // parse the issue number
            if(!argv[2]) {
                printf("istr scope requires an issue id\n");
                return 1;
            }
            long int scopedIssue = atol(argv[2]);
            printf("scoped issue : %ld\n", scopedIssue);
            if(scopedIssue > g_LineCount || scopedIssue <= 0) {
                printf("Invalid issue number\n");
                return 1;
            }
            if(!scopedIssue) {
                printf("Could not parse issue number.\n");
                return 1;
            }
            if(!scopeIssue(&g_TrackerPath[0], scopedIssue)) {
                printf("Could not scope issue.\n");
                return 1;
            }
            printf("Issue #%ld scoped.\n", scopedIssue);
            break;

        case MODE_UNSCOPE:
            // parse the issue number
            if(!argv[2]) {
                printf("istr scope requires an issue id\n");
                return 1;
            }
            long int unscopedIssue = atol(argv[2]);
            if(unscopedIssue > g_LineCount || unscopedIssue <= 0) {
                printf("Invalid issue number\n");
                return 1;
            }
            if(!unscopedIssue) {
                printf("Could not parse issue number\n");
                return 1;
            }
            if(!unscopeIssue(&g_TrackerPath[0], unscopedIssue)) {
                printf("Could not unscope issue\n");
                return 1;
            }
            printf("Issue #%ld unscoped", unscopedIssue);
            break;

		case MODE_MANAGE:
            // refactor :   one property at a time
            //              nb of arguments => 5 (istr manage <id> <flag> <value>)
            //
			// change a field of the issue
			// istr manage <issueId> -<c/p/t> <newValue>
			// one field at a time

            if(argc != 5) {
                printf("Wrong number of arguments\n");
                return 1;
            }

            // check if the id is valid
            // note : id only depends on the line number in tracker file.
            // it obviously must be a positive integer.
			long issueId = atol(argv[2]);
			if(!issueId) {
				printf("Issue Id must be an integer.\n");
				return 1;
			}
			if(	issueId > g_LineCount || issueId < 1) {
				printf("Issue #%ld does not exist.\n", issueId);
				return 1;
			}
			
			// parse flag
            // -t   : tag,
            // -p   : priority,
            // -c   : content
			long flag = parseFlag(argv[3]);
			if(flag == -1) {
				printf("Could not parse flag.\n");
				return 1;
			}
			
            // parse value
            // should i keep priority in letters and convert it in number later ?
            char value[MAX_SIZE_CONTENT];
            
            if(!parseValue(flag, argv[4], &value[0])) {
                printf("Could not parse new value\n");
                return 1;
}


	/*		switch(flag) {
				case FLAG_CONTENT:
					// check input length
					// including the null termination
					if(strlen(argv[4]) >= MAX_SIZE_CONTENT) {
						printf("Issue content must be %d characters max.\n", MAX_SIZE_CONTENT - 1);
						return 1;
					}
					snprintf(&value[0], MAX_SIZE_CONTENT, "%s", argv[4]);
					break;

				case FLAG_PRIORITY:
					int newPriority = parsePriority(argv[4]);

					if(newPriority == -1) {
						printf("Could not parse priority.\n");
						return 1;
					}
					snprintf(&value[0], 2, "%d", newPriority);
					
					break;

				case FLAG_TAG:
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
*/
			if(!manageIssue(&g_TrackerPath[0], g_LineCount, flag, &value[0], issueId)) {
				printf("Could not manage issue.\n");
				return 1;
			}
            break;

		case MODE_CLEAN:
			// clean the issue tracker
			// file is emptied without possible way back.
            // user confirmation is required
			if(argc > 2) {
				printf("Too many arguments.\n");
				return 1;
			}
            printf("Tracker file content will be permanently deleted.\n");
            if(!userConfirm())  return 1;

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
