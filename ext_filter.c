#include <sys/stat.h>   // Gives us stat() - to get file details like size, type, etc.
#include <stdio.h>      // Gives us printf() - to print things on screen
#include <dirent.h>     // Gives us folder functions - opendir(), readdir(), closedir()
#include <string.h>     // Gives us string functions - strrchr() to find dots in names

int main() {
    DIR *d;                    // This will hold our folder (like a folder handle)
    struct dirent *dir;        // This will hold one file/folder name at a time
    struct stat file_stat;     // This will store all info about a file

    d = opendir(".");          // Open the current folder (where program is running)
    
    if (d) {                   // If folder opened successfully (d is not empty)
        
        while ((dir = readdir(d)) != NULL) {   // Keep reading files one by one
                                               // Stop when there are no more files
            
            if (stat(dir->d_name, &file_stat) == 0) {  // Get all info about this file
                                                       // If success (returns 0)
                
                if (S_ISREG(file_stat.st_mode)) {      // Check if it's a real file (is this a normal file .txt or .ext or .pdf )
                                                       // (not a folder, not a shortcut)
                    
                    // strrchr() finds the LAST dot '.' in the file name
                    // It returns a pointer to where the dot is
                    // Example: "myfile.txt" → strrchr finds the dot before "txt"
                    char *ext = strrchr(dir->d_name, '.');
                    
                    if (ext != NULL) {   // If we found a dot (file has extension)
                        // ext points to the dot, ext+1 points to the character AFTER the dot
                        // So if ext points to ".txt", ext+1 points to "txt"
                        printf("File: %s | Extension: %s\n", dir->d_name, ext + 1);
                    } else {             // If no dot found (no extension)
                        printf("File: %s | No extension\n", dir->d_name);
                    }
                }
            }
        }
        closedir(d);    // Close the folder when done reading
    }
    return 0;   // Program finished successfully
}