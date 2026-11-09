// this file contains all the configurable values
// and the flags used in the program
//
// default values
#define DEFAULT_STATUS		1			        // default status
#define DEFAULT_TAG			"none\0"            // default tag name
#define DEFAULT_PRIORITY	0			        // default priority

// file names
#define TRACKER_FILE		"/.istr"            // default name of the tracker file
#define ARCHIVE_FILE		"/.istr-archive"    // default name of the archive file

// limit values (those values include the '\0' termination)
#define MAX_PATH 			256         // max length of a file path
#define MAX_SIZE_LINE		256         // max length of an issue as written in tracker file
#define MAX_SIZE_CONTENT	240         // max length of an issue content
#define MAX_SIZE_TAG		16          // max length of issue's tag

// priority levels
#define PRIORITY_LOW		0
#define PRIORITY_MEDIUM		1
#define PRIORITY_HIGH		2

// issue status
#define STATUS_CLOSED		0
#define STATUS_OPEN			1

// archive mode
#define ARCHIVE_ALL			0
#define ARCHIVE_SINGLE		1
