#include "types.h" // modified for xv6
#include "stat.h"
#include "user.h"

void inspect_file(char* filepath) {
	struct stat file_stat;

	printf(1, "\nInspecting: %s\n", filepath);

	// 1. Call stat() and check if it returns -1
	if (stat(filepath, &file_stat) < 0) {
		printf(1, "Error: Could not stat file %s\n", filepath);
		return;
	}

	// 2. Print the size
	printf(1, " - Size: %d bytes\n", file_stat.size);

	// 3. Check the type
	if (file_stat.type == T_DIR) {
		printf(1, " - Type: Directory\n");
	} else if (file_stat.type == T_FILE) {
		printf(1, " - Type: Regular File\n");
	} else if (file_stat.type == T_DEV) {
		printf(1, " - Type: Device\n");
	} else {
		printf(1, " - Type: Unknown\n");
	}
}

int main(int argc, char *argv[]) {
	// Create a dummy file for testing purposes in xv6
	int fd = open("test.txt", 0x200 | 0x002); // O_CREATE | O_RDWR; modifications for xv6
	if(fd >= 0) { 
		write(fd, "Hello File System!", 18); 
		close(fd); 
	}

	inspect_file("test.txt");
	inspect_file("."); // Inspect the current directory
	inspect_file("non_existent");

	exit();
}