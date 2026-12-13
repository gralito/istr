#ifndef __ISSUE_H__

	#define __ISSUE_H__

	#include <stddef.h>
	#include <stdio.h>
    #include <stdbool.h>

    #include "./defs.h"

	typedef struct {
		// long id;
		int status;
		char content[MAX_SIZE_CONTENT];
		int priority;
		char tag[MAX_SIZE_TAG];
	} Issue;
	
	bool createIssue(char* userInput, int priority, char* tag, Issue* dataOut);
	bool manageIssue(char* path, int nbLiens, int flag, char* value, int index);
	bool issueToLine(Issue issue, char* dataOut, size_t size);
	void displayIssue(Issue issue, int line);
	bool showIssues(char* path, int count, int showMode);
	bool readOneLine(FILE* file, char* buffer);
	bool closeIssue(char* path, long issueId);
    bool scopeIssue(char* path, long issueId);
    bool unscopeIssue(char* path, long issueId);
    bool lineToIssue(char* line, Issue* issueOut);
	void displayIssueFromLine(char* line, int lineNumber);

#endif	// __ISSUE_H__
