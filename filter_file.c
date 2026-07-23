#include <sys/stat.h>  // Needed for stat() - this gets info about files
 /* 
 by this we can see that which type of file is this  
 by this we can is this an doc, or a pdf like that . 
 */
#include <stdio.h>
#include <dirent.h>

int main() {
    DIR *d;                    // This will hold the folder we want to open
    struct dirent *dir;        // This will hold each file/folder name as we read
    struct stat file_stat;     // This will store all the info about a file (size, type, etc.) 

    d = opendir(".");          // Open the current folder (where the program is)
    
    if (d) {                   // If folder opened successfully
        while ((dir = readdir(d)) != NULL) {  // Keep reading files one by one until none left
            
            // stat() gets all the details of the file (like is it a file or folder?)
            // dir->d_name is the name of the current file
            // &file_stat is where we store all that info
            // If stat returns 0, it means it worked
            if (stat(dir->d_name, &file_stat) == 0) {
                
                // S_ISREG checks if it's a regular file (not a folder, not a shortcut)
                // file_stat.st_mode holds the type of the file
                if (S_ISREG(file_stat.st_mode)) {
                    printf("File: %s\n", dir->d_name);  // Print only if it's a real file
                }
            }
        }
        closedir(d);   // Close the folder when done reading
    }
    return 0;  // All done
} 