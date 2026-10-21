#ifndef __PARSER_H__

	#define __PARSER_H__

	#define MODE_ERROR		0
	#define MODE_SHOW		1
	#define MODE_INIT		2
	#define MODE_ADD		3

	int parseMode(char* userInput);
	bool parseOptionalArgs(char flag, char* userInput, int* priorityOut, char* tagOut);

#endif	// __PARSER_H__
