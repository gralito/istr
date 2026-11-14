#ifndef __FILE_C__

	#define __FILE_C__

	#include <stdio.h>

// TODO: function must retrurn a char*
	bool processFileName(char* fileName, char** pathOut);
	bool fileExists(char* path);
	bool createFile(char* path);
	bool addLineToFile(char* path, char* line);
	int countLinesInFile(char* path);
	long getPositionInFile(FILE* file, int issueId);
	bool changeLineCharacter(FILE* file, long position, char c);
	bool copyFileToArray(FILE* file, char** arrayOut);
	// bool copyArrayToFile(char* path, char** array);
	bool emptyFile(char* path);
    bool getLineById(FILE* file, int lineNumber, char* lineOut);

#endif	// __FILE_C__

