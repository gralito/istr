#ifndef __PARSER_H__

	#define __PARSER_H__

	#define MODE_ERROR		0
	#define MODE_SHOW		1
	#define MODE_INIT		2
	#define MODE_ADD		3
	#define MODE_CLOSE		4
	#define MODE_ARCHIVE	5
	#define MODE_MANAGE		6
	#define MODE_CLEAN		7
	#define MODE_REMOVE		8

	#define FLAG_MANAGE_CONTENT		0
	#define FLAG_MANAGE_PRIORITY	1
	#define FLAG_MANAGE_TAG			2


	int parseMode(char* userInput);
	bool parseOptionalArgs(char flag, char* userInput, int* priorityOut, char* tagOut);
	long int parseFlag(char* userInput);
	int parsePriority(char* userInput);
    int parseIssueId(char* userInput);
	
#endif	// __PARSER_H__
