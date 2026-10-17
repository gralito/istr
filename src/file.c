#include "../include/file.h"

#include <stdio.h>			// printf
#include <string.h>			// strcat
#include <unistd.h>			// getcwd


bool processTrackerFileName(char** fullPathOut) {
	// tracker file is an hidden file in the repository
	*fullPathOut = getcwd(NULL, 0);
	
	if(*fullPathOut == NULL) return false;
	
	// append filename to working directory
	strcat(*fullPathOut, "/.istr");

	return true;
}

bool trackerFileExists(char* path) {

	FILE* istrFile = fopen(path, "r");
	if(!istrFile) return false;
	fclose(istrFile);
	return true;
}

bool createTrackerFile(char* path) {

	FILE* trackerFile = fopen(path, "w");
	if(!trackerFile) return false;
	fclose(trackerFile);
	return true;
}

bool addLineToFile(char* path, char* line) {

	FILE* file = fopen(path, "a");
	if(!file) return false;
	
	if(fputs(line, file) == EOF) {
		fclose(file);
		return false;
	}
	return true;
}
