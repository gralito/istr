#ifndef __UTILS_H__

    #define __UTILS_H__

    #include <stdlib.h>         // malloc, free
    #include <stdbool.h>        // bool, true, false
    #include <stddef.h>

    // functions
    char** createStringArray(int rows, int cols);
    void deleteStringArray(char** array, int rows);
    bool userConfirm();

#endif // __UTILS_H__
