#ifndef __ISSUE_H__

	#define __ISSUE_H__

	#include <stddef.h>
	#include <stdio.h>
    #include <stdbool.h>

	// priority levels
	#define PRIORITY_LOW		0
	#define PRIORITY_MEDIUM		1
	#define PRIORITY_HIGH		2

	// issue status
	#define STATUS_CLOSED		0
	#define STATUS_OPEN			1

	// archive mode
	#define ARCHIVE_ALL			0
	#define ARCHIVE_SINGLE		1

	// max values
	#define MAX_SIZE_LINE		256
	#define MAX_SIZE_CONTENT	240
	#define MAX_SIZE_TAG		16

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
	bool showIssues(char* path, int count);
	bool readOneLine(FILE* file, char* buffer);
	bool closeIssue(char* path, long issueId);
    bool lineToIssue(char* line, Issue* issueOut);
	void displayIssueFromLine(char* line, int lineNumber);

#endif	// __ISSUE_H__
