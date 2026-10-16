#include <stdio.h>


int main(int argc, char** argv) {

    // if no argument is provided
    // displays a message and simply leaves the program.
    if(argc < 2) {
        printf("Command requires at least one argument.");
        printf("See 'istr help' for further information.");
        return 0;
    }

    

    return 0;
}