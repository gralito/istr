#ifndef __PARSER_H__

	#define __PARSER_H__

	#define MODE_ERROR		0
	#define MODE_SHOW		1
	#define MODE_INIT		2
	#define MODE_ADD		3
	#define MODE_CLOSE		4
	#define MODE_ARCHIVE	5
	#define MODE_MANAGE		6

	int parseMode(char* userInput);
	bool parseOptionalArgs(char flag, char* userInput, int* priorityOut, char* tagOut);

#endif	// __PARSER_H__
