#ifndef __PARSER_H__

	#define __PARSER_H__

	#define MODE_ERROR		0
	#define MODE_SHOW		1
	#define MODE_TRACK		2
	#define MODE_UNTRACK	3
	#define MODE_ADD		4
	#define MODE_CLOSE  	5
	#define MODE_SCOPE  	6
    #define MODE_UNSCOPE    7
	#define MODE_MANAGE		8
	#define MODE_CLEAR      9
    #define MODE_REMOVE     10
    #define MODE_HELP       11
    // TODO: add MODE_DROP

    #define SHOW_MODE_ERROR     -1
    #define SHOW_MODE_DEFAULT   0
    #define SHOW_MODE_SCOPED    1
    #define SHOW_MODE_CLOSED    2
    // #define SHOW_MODE_ID        3

	#define FLAG_CONTENT		0
	#define FLAG_PRIORITY	    1
	#define FLAG_TAG			2


	int parseMode(char* userInput);
    bool parseValue(long int flag, char* userInput, char* dataOut);
	long int parseFlag(char* userInput);
	int parsePriority(char* userInput);
    int parseIssueId(char* userInput);
    int parseShowMode(char* userInput);
	
#endif	// __PARSER_H__
