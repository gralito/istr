#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#include "../include/issue.h"
#include "../include/ansi_colors.h"
#include "../include/file.h"
#include "../include/parser.h"


bool issueToLine(Issue issue, char* dataOut, size_t size) {

    // removed '\n' at the end of the string to fix manage bug
	int count = snprintf(dataOut, size, "%d %d (%s) %s", issue.status, issue.priority, issue.tag, issue.content);
	if (count == -1)	return false;
	if (count >= size)	printf("Warning : content is too long, will be truncated.\n");
	return true;
}

bool lineToIssue(char* line, Issue* dataOut) {
	
	// process issue status
    if      (line[0] == '0')    dataOut->status = 0;
    else if (line[0] == '1')    dataOut->status = 1;
    else if (line[0] == '2')    dataOut->status = 2;

	// process issue priority
	dataOut->priority = line[2] - '0';

	// process issue tag
	line += 5;
	char* tag;	
	int i = 0;

	while (1) {
		if (line[i] == ')') break;
		tag[i] = line[i];
		i += 1;
	}
	tag[i] = '\0';

	strcpy(dataOut->tag, tag);
	
	// process issue content
	line += i + 2;					// jump over ") ".
	char content[strlen(line)];
	
	strncpy(content, line, strlen(line));
	content[strlen(line)] = '\0';
	strcpy(dataOut->content, content);

	return true;
}

bool createIssue(char* userInput, int priority, char* tag, Issue* dataOut) {
	
	// process status (default value)
	dataOut->status = STATUS_OPEN;

	// process content -> argv[2]
	userInput[strlen(userInput) - 1] = '\0';
	strcpy(dataOut->content, userInput);

	// process priority (default value)
	dataOut->priority = priority;
	
	// process tag
	strcpy(dataOut->tag, tag);

	return true;
}

bool manageIssue(char* path, int nbLines, int flag, char* value, int index) {	
	
	FILE* file = fopen(path, "r+");
	if (!file)	return false;

	long position = getPositionInFile(file, index);
	if (position < 0) {
		fclose(file);
		return false;
	}

	switch (flag) {
		case FLAG_PRIORITY:
			position += 2;
			if (!changeLineCharacter(file, position, *value)) {
				fclose(file);
				return false;
			}
			break;

        // managing the tag and the content work the same
		case FLAG_TAG:
		case FLAG_CONTENT:
			rewind(file);
			
			// memory allocations
			// issuesArray => an array of strings containing the issues
			char** issuesArray = malloc(nbLines * sizeof(char*));
			if (!issuesArray) return false;
			
			for (int i = 0; i < nbLines; i++) {
				issuesArray[i] = malloc(MAX_SIZE_LINE * sizeof(char));
				if (!issuesArray[i]) {
					free(issuesArray);
					break;
				}
			}

			rewind(file);
			
			for (int i = 0; i < nbLines; i++) {
				readOneLine(file, issuesArray[i]);

				if (i == index - 1) {
					Issue issue = {0};
					lineToIssue(issuesArray[i], &issue);
					if          (flag == FLAG_TAG)      strcpy(issue.tag, value);
					else if     (flag == FLAG_CONTENT) {
                        strcpy(issue.content, value);
                        strcat(issue.content, "\n");
                    }
					if (!issueToLine(issue, issuesArray[i], MAX_SIZE_LINE)) return false;
				}
			}

			fclose(file);
			
			file = fopen(path, "w");
			if (!file) return false;
			
			for (int i = 0; i < nbLines; i++) {
				if(!addLineToFile(path, issuesArray[i])) return false;
			}

			// deallocate the data array.
			for (int i = 0; i < nbLines; i++) free(issuesArray[i]);
			free(issuesArray);
			break;
		
		default:
			fclose(file);
			return false;
	}
	fclose(file);
	return true;
}


void displayIssue(Issue issue, int line) {
    char* state = malloc(16 * sizeof(state));
    switch (issue.status) {
        case STATUS_OPEN:       strcpy(state, RED " OPEN ");
                                break;
        case STATUS_CLOSED:     strcpy(state, GRN "CLOSED");
                                break;
        case STATUS_SCOPED:     strcpy(state, MAG "SCOPED");
                                break;
    }

	char priority[24];
	// get priority string
	// include color
	switch (issue.priority) {
		case PRIORITY_LOW:		snprintf(priority, sizeof(priority), "%s", CYN "LOW");
								break;
		case PRIORITY_MEDIUM:	snprintf(priority, sizeof(priority), "%s", YEL "MEDIUM");
								break;
		case PRIORITY_HIGH:		snprintf(priority, sizeof(priority), "%s", RED "HIGH");
								break;
	}
	printf("% 3d [%s" CRESET "] => %16s" CRESET " : %-15s %s",line, state, priority, issue.tag, issue.content);
    free(state);
}

// TODO: move this function into file.c
bool readOneLine(FILE* file, char* buffer) {
	
	if (fgets(buffer, MAX_SIZE_LINE * sizeof(*buffer), file))    return true;
	return false;
}

bool showIssues(char* path, int count, int showMode) {
	int lineCount = 1;
	FILE* file = fopen(path, "r");
	if (!file) return false;

    // count displayed issues
    // if the counter stays at 0, a message is displayed.
    size_t issueCounter = 0;

    while (1) {
		char issueLine[MAX_SIZE_LINE];
		Issue tempIssue = {};

        if (count == 0) {
            printf("[INFO] No issue to show\n\n");
            return true;
        }

		if (!readOneLine(file, &issueLine[0])) return false;
		lineToIssue(issueLine, &tempIssue);
		
        switch (showMode) {
            case SHOW_MODE_DEFAULT:
                if (tempIssue.status != STATUS_CLOSED) {
                    displayIssue(tempIssue, lineCount);
                    issueCounter += 1;
                }                   
                break;
            case SHOW_MODE_SCOPED:
                if (tempIssue.status == STATUS_SCOPED) {
                    displayIssue(tempIssue, lineCount);
                    issueCounter += 1;
                }
                break;
            case SHOW_MODE_CLOSED:
                if (tempIssue.status == STATUS_CLOSED) {
                    displayIssue(tempIssue, lineCount);
                    issueCounter += 1;
                }
                break;
            default: break;
        }
        lineCount++;
		if (lineCount == count + 1) {
            if (issueCounter == 0) printf("[INFO] no issue to show\n");
            break;
        }
	}
    printf("\n");
	return true;
}

// manage issues status :
// istr close
// istr scope
// istr unscope
bool closeIssue(char* path, long issueId) {

	FILE* file = fopen(path, "r+");
	if (!file) return false;

	long position = getPositionInFile(file, issueId);
	if (position < 0) return false;

	rewind(file);
	if (!changeLineCharacter(file, position, '0')) return false;

	fclose(file);
	return true;
}

bool scopeIssue(char* path, long issueId) {
    FILE* file = fopen(path, "r+");
    if (!file) return false;

    long position = getPositionInFile(file, issueId);
    if (position < 0) return false;

    rewind(file);
    if (!changeLineCharacter(file, position, '2')) return false;

    fclose(file);
    return true;
}

bool unscopeIssue(char* path, long issueId) {
    FILE* file = fopen(path, "r+");
    if (!file) return false;

    long position = getPositionInFile(file, issueId);
    if (position < 0) return false;

    rewind(file);
    if (!changeLineCharacter(file, position, '1')) return false;

    fclose(file);
    return true;
}
