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
    if (argc < 2) {
        printf("\n[ERROR] Command requires at least one argument.\n");
        printf("[INFO] See 'istr help' for further information.\n\n");
        return 1;
    }

    // process path (tracker file)
    // the path is basically the current working folder + .istr
    char* g_TrackerPath = getcwd(NULL, 0);
    strcat(g_TrackerPath, TRACKER_FILE);

    // check if a tracker file already exists
    g_NoFile = !fileExists(g_TrackerPath);

    // count actual number of issues if a tracker exists
    if (!g_NoFile)
        g_LineCount = countLinesInFile(g_TrackerPath);

    // parse first argument : mode
    switch (parseMode(argv[1])) {

		case MODE_ERROR:
		    // no valid mode mode was returned
            printf("\n[ERROR] Unknown command : %s\n\n", argv[1]);
            break;

		case MODE_SHOW:		
            // istr show        : show open and scoped issues (closed issues are skipped)
            //                  : called when an issue is removed
            //                  : this is default mode
            // istr show closed : show closed issues
            //                  : called when closing an issue
            // istr show scoped : show scoped issues
            //                  : called when an issue is scoped

            // tracker file must exist.
			if (g_NoFile) {
				printf("\n[ERROR] A tracker must be initialized.\n");
				printf("[INFO]  Use 'istr track' to create a tracker file.\n\n");
				return 1;
			}

            int mode = SHOW_MODE_DEFAULT;
            if (argc > 2)    mode = parseShowMode(argv[2]);

            if (mode == SHOW_MODE_ERROR) {
                printf("\n[ERROR] \"istr show %s\" is not a valid command\n\n", argv[2]);
                return 1;
            }
            printf("\n");
			if (!showIssues(g_TrackerPath, g_LineCount, mode)) {
                printf("\n[ERROR] Could not display issues.\n\n");
                return 1;
            }
			break;

		case MODE_TRACK:		
		    // initialize a tracker
            // creates a ".istr" file in the working directory
			
            // the repos must be tracker free.
			if (!g_NoFile) {
				printf("\n[ERROR] The directory already has a tracker.\n\n");
				return 1;
			}
            
			// create a tracker file
			if (!createFile(&g_TrackerPath[0])) {
				printf("\n[ERROR] Could not create tracker file.\n\n");
				return 1;
			}
			printf("\n[INFO] Tracker file created.\n");
			printf("[INFO] Use 'istr add \"<issue>\"' to add an issue to the tracker.\n\n");
			break;

        case MODE_UNTRACK:
            // tracker file is removed.
            // user is prompted because files removal cannot be undone.
            printf("\n[WARNING] tracker file will be permanently deleted.\n");
            printf("Proceed ? ([y]es / [n]o)\n >> ");
            
            char* userConfirmation = malloc(4 * sizeof(*userConfirmation));
            if (!fgets(userConfirmation, 4, stdin)) {
                return 1;
            }
            if (!strcmp(userConfirmation, "n\n")) {
                printf("\n[INFO] Aborted.\n\n");
                return 1;
            }

            // remove tracker file
            if (remove(&g_TrackerPath[0]))  printf("\n[ERROR] Could not remove tracker file.\n");
            else printf("\n[INFO] Tracker file removed.\n\n");

            break;

		case MODE_ADD:
		    // add a new issue to the tracker.
            // istr add "<issue content>"
            // create an issue with priority set to low
            // and tagged as "default"
			
            // the repo must contain a tracker file
			if (g_NoFile) {
				printf("\n[ERROR] A tracker must be initialized.\n");
				printf("[INFO]  Use 'istr init' to create a tracker file.\n\n");
				return 1;
			}

            // there must be only 3 arguments
            if (argc != 3) {
                printf("\n[ERROR] Wrong number of arguments\n\n");
                return 1;
            }

            // command is 'istr add <issue content>'           
            char* content = malloc(MAX_SIZE_CONTENT * sizeof(char));
            if (!parseValue(FLAG_CONTENT, argv[2], content)) {
                printf("\n[ERROR] Could not parse issue content\n\n");
                return 1;
            }

			// the user input is directly parsed into a line and append to the file.
			char line[MAX_SIZE_LINE];
			snprintf(line, MAX_SIZE_LINE, "%d %d (%s) %s\n", DEFAULT_STATUS, DEFAULT_PRIORITY, DEFAULT_TAG, content);
            
			// add the processed line to the tracker
			if (!addLineToFile(&g_TrackerPath[0], line)) {
				printf("\n[ERROR] Could not add issue to tracker file.\n");
				return 1;
			}
            
			printf("\n[INFO] New issue successfully added to tracker.\n");
            printf("[INFO] Issue is created with default tag and priority.\n");
            printf("[INFO] Feel free to adjust them using \'istr manage <issueId> -<flag> <newValue>\n\n");
			g_LineCount += 1;
			showIssues(&g_TrackerPath[0], g_LineCount, SHOW_MODE_DEFAULT);
            
            free(content);
            break;

		case MODE_CLOSE:	
			// parse the issur number
			long int issueNumber = atol(argv[2]);
			if (!issueNumber) {
				printf("\n[ERROR] Could not parse issue number.\n\n");
				return 1;
			}
            if (issueNumber > g_LineCount || issueNumber < 1) {
				printf("\n[ERROR] Issue #%ld does not exist.\n\n", issueNumber);
				return 1;
			}

			if (!closeIssue(&g_TrackerPath[0], issueNumber)) {
				printf("\n[ERROR] Could not close issue.\n\n");
				return 1;
			}

			printf("\n[INFO] Issue #%ld closed.\n\n", issueNumber);
			showIssues(&g_TrackerPath[0], g_LineCount, SHOW_MODE_CLOSED);
			break;

        case MODE_SCOPE:
            // parse the issue number
            if (!argv[2]) {
                printf("\n[ERROR] istr scope requires an issue id\n\n");
                return 1;
            }
            long int scopedIssue = atol(argv[2]);
            if (scopedIssue > g_LineCount || scopedIssue <= 0) {
                printf("\n[ERROR] Invalid issue number\n\n");
                return 1;
            }
            if (!scopedIssue) {
                printf("\n[ERROR] Could not parse issue number.\n\n");
                return 1;
            }
            if (!scopeIssue(&g_TrackerPath[0], scopedIssue)) {
                printf("\n[ERROR] Could not scope issue.\n\n");
                return 1;
            }
            printf("\n[INFO] Issue #%ld scoped.\n\n", scopedIssue);
			showIssues(&g_TrackerPath[0], g_LineCount, SHOW_MODE_SCOPED);
            break;

        case MODE_UNSCOPE:
            // parse the issue number
            if (!argv[2]) {
                printf("\n[ERROR] istr unscope requires an issue id\n\n");
                return 1;
            }
            long int unscopedIssue = atol(argv[2]);
            if (unscopedIssue > g_LineCount || unscopedIssue <= 0) {
                printf("\n[ERROR] Invalid issue number\n\n");
                return 1;
            }
            if (!unscopedIssue) {
                printf("\n[ERROR] Could not parse issue number\n\n");
                return 1;
            }
            if (!unscopeIssue(&g_TrackerPath[0], unscopedIssue)) {
                printf("\n[ERROR] Could not unscope issue\n\n");
                return 1;
            }
            printf("\n[INFO] Issue #%ld unscoped\n\n", unscopedIssue);
			showIssues(&g_TrackerPath[0], g_LineCount, SHOW_MODE_DEFAULT);
            break;

		case MODE_MANAGE:
			// change a field of the issue
			// istr manage <issueId> -<c/p/t> <newValue>
			// one field at a time
            if (argc != 5) {
                printf("\n[ERROR] Wrong number of arguments\n\n");
                return 1;
            }

            // check if the id is valid
            // note : id only depends on the line number in tracker file.
            // it obviously must be a positive integer.
			long issueId = atol(argv[2]);
			if (!issueId) {
				printf("\n[ERROR] Issue Id must be an integer.\n\n");
				return 1;
			}
			if (issueId > g_LineCount || issueId < 1) {
				printf("\n[ERROR] Issue #%ld does not exist.\n\n", issueId);
				return 1;
			}
			
			// parse flag
            // -t   : tag,
            // -p   : priority,
            // -c   : content
			long flag = parseFlag(argv[3]);
			if (flag == -1) {
				printf("\n[ERROR] Could not parse flag.\n\n");
				return 1;
			}
			
            // parse value
            char value[MAX_SIZE_CONTENT];
            if (!parseValue(flag, argv[4], &value[0])) {
                printf("\n[ERROR] Could not parse new value\n\n");
                return 1;
            }

			if (!manageIssue(&g_TrackerPath[0], g_LineCount, flag, &value[0], issueId)) {
				printf("\n[ERROR] Could not manage issue.\n\n");
				return 1;
			}
            printf("\n[INFO] Issue #%ld successfully modified.\n\n", issueId);
			showIssues(&g_TrackerPath[0], g_LineCount, SHOW_MODE_DEFAULT);

            break;

		case MODE_CLEAR:
			// clean the issue tracker
			// file is emptied without possible way back.
            // user confirmation is required
			if (argc > 2) {
				printf("\n[ERROR] Too many arguments.\n\n");
				return 1;
			}
            printf("\n[INFO] Tracker file content will be permanently deleted.\n");
            if (!userConfirm())  return 1;

			if (!emptyFile(&g_TrackerPath[0])) {
				printf("\n[ERROR] Could not reset tracker file.\n\n");
				return 1;
			}
			printf("\n[INFO] Tracker was successfully cleaned.\n\n");
			break;

		case MODE_REMOVE:
			// istr remove <issueId>
			// additionnal args will be ignored
			// parse issue number
			long issueId1 = atol(argv[2]);
			if (!issueId1) {
				printf("\n[ERROR] Issue Id must be an integer.\n\n");
				return 1;
			}
            
            if (issueId1 > g_LineCount || issueId1 < 1) {
				printf("\n[ERROR] Issue #%ld does not exist.\n\n", issueId1);
				return 1;
			}
			// get issues into array
			// allocate memory for an array of strings to store issues
            char** tempArray1 = createStringArray(g_LineCount, MAX_SIZE_LINE);
            if (!tempArray1) {
                printf("\n[ERROR] Could not create array.\n\n");
                return 1;
            }

			// open tracker file and store issues
			FILE* file = fopen(&g_TrackerPath[0], "r");
			copyFileToArray(file, tempArray1);
			fclose(file);	

			// reset tracker file
			file = fopen(&g_TrackerPath[0], "w");
			if (!file) return 1;
			fclose(file);

			// recopy array into file by skipping issue #issueId
			for(int i = 0; i < g_LineCount; i++) {
				if (i != issueId1 - 1) {
					if (!addLineToFile(&g_TrackerPath[0], tempArray1[i])) return 1;
				}
			}

			// deallocate memory
            deleteStringArray(tempArray1, g_LineCount);
            printf("\n[INFO] Issue successfully removed.\n\n");
			break;

        case MODE_HELP:
            // show help page
            printf("\n----- HELP PAGE -----\n");
            printf("\n");
            printf("USAGE :\n");
            printf("\tistr track\t\t\t=> initialize a tracker\n");
            printf("\tistr untrack\t\t\t=> remove a tracker\n");
            printf("\n");
            printf("\tistr show\t\t\t=> display open and scoped issues\n");
            printf("\tistr show scoped\t\t=> display scoped issues\n");
            printf("\tistr show closed\t\t=> display closed issues\n");
            printf("\n");
            printf("\tistr add \"<ISSUE>\"\t\t=> create an issue\n");
            printf("\tistr clear\t\t\t=> remove all issues\n");
            printf("\tistr remove <ID>\t\t=> remove an issue\n");
            printf("\n");
            printf("\tistr scope <ID>\t\t\t=> set status to SCOPED\n");
            printf("\tistr unscope <ID>\t\t=> set status back to OPEN\n");
            printf("\tistr close <ID>\t\t\t=> set status to CLOSED\n");
            printf("\n");
            printf("\tistr manage <ID> <FLAG> <VALUE>\t=> modify an issue\n");
            printf("\tFLAGS\t-p manage priority\n");
            printf("\t\t-t manage tag\n");
            printf("\t\t-c manage content\n");
            printf("\n");
            break;
	}			
    return 0;
}
