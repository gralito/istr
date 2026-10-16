#include <stdio.h>          // printf
#include <unistd.h>			// getcwd
#include <string.h>         // strrchr


int main(int argc, char** argv) {

    // if no argument is provided
    // displays a message and simply leaves the program.
    if(argc < 2) {
        printf("Command requires at least one argument.\n");
        printf("See 'istr help' for further information.\n");
        return 0;
    }

    // process working directory and .tsk filename
	char* workingDirectory = getcwd(NULL, 0);
	if(workingDirectory == NULL) {
		printf("Could not get working directory.\n");
		return -2;		// -2	: file error
	}
	char* dirName = strrchr(workingDirectory, '/');
	dirName = dirName ? dirName + 1 : workingDirectory;
	printf("name : %s\n", dirName);

    // tracker file -> .<repo_name>_istr
    
    // check if there is a tracker file in the current directory




    return 0;
}