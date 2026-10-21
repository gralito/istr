#ifndef __ISSUE_H__

	#define __ISSUE_H__

	#include <stddef.h>
	#include <stdio.h>

	// priority levels
	#define PRIORITY_LOW		0
	#define PRIORITY_MEDIUM		1
	#define PRIORITY_HIGH		2

	// issue status
	#define STATUS_CLOSED		0
	#define STATUS_OPEN			1


	#define MAX_SIZE_LINE		256


	typedef struct {
		// long id;
		int status;
		char* content;
		int priority;
		char* tag;
	} Issue;
	
	bool createIssue(char* userInput, int priority, char* tag, Issue* dataOut);
	bool manageIssue(char* flag, char* value, int index);
	bool issueToLine(Issue issue, char* dataOut, size_t size);
	void displayIssue(Issue issue, int line);
	bool showIssues(char* path, int count);
	char* readOneLine(FILE* file, char* buffer);
	
#endif	// __ISSUE_H__
