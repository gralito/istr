#ifndef __FILE_C__

	#define __FILE_C__

	bool processTrackerFileName(char** fullPathOut);
	bool trackerFileExists(char* path);
	bool createTrackerFile(char* path);
	bool addLineToFile(char* path, char* line);
	int countLinesInFile(char* path);

#endif	// __FILE_C__

