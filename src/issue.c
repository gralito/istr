#include "../include/issue.h"
#include "../include/ansi_colors.h"

#include <stdio.h>
#include <time.h>
#include <string.h>


bool createIssue(char* userInput, Issue* dataOut) {
	
	// process id -> <date-time> ? <timestamp> ?
	// time_t timestamp = time(NULL);
	// dataOut->id = (long)timestamp;
	
	// process status (default value)
	dataOut->status = STATUS_OPEN;

	// process content -> argv[2]
	dataOut->content = userInput;

	// process priority (default value)
	dataOut->priority = PRIORITY_LOW;
	
	// process tag (prompt user)
	dataOut->tag = "no-tag";

	return true;
}

bool manageIssue(char* flag, char* value, int index) {
	

	return true;
}

bool issueToLine(Issue issue, char* dataOut, size_t size) {
	int count = snprintf(dataOut, size, "%d %d %s %s\n", issue.status, issue.priority, issue.tag, issue.content);
	if(count == -1)		return false;
	if(count >= size)	printf("Warning : content is too long, will be truncated");
	return true;
}

void displayIssue(Issue issue, int line) {
    char* state = (issue.status == STATUS_OPEN) ? RED " OPEN " : GRN "CLOSED";
	char priority[24];
	
	// get priority string
	// include color
	switch(issue.priority) {
		case PRIORITY_LOW:		snprintf(priority, sizeof(priority), "%s", CYN "LOW");
								break;
		case PRIORITY_MEDIUM:	snprintf(priority, sizeof(priority), "%s", YEL "MEDIUM");
								break;
		case PRIORITY_HIGH:		snprintf(priority, sizeof(priority), "%s", RED "HIGH");
								break;
	}
	
	if(line > 0)
	    printf("[%s" CRESET "] %16s " CRESET " (%s) %s\n", state, priority, issue.tag, issue.content);
	else {
		printf("\tStatus : %s" CRESET "\n", state);
		printf("\tPriority : %s" CRESET "\n", priority);
		printf("\tTag : %s\n", issue.tag);
		printf("Content : %s\n", issue.content);
	}
}
