#include <stdio.h>      // for printf() - to print on screen
#include <dirent.h>     // for directory functions - to read folders
#define GREEN       "\x1b[32m"
#define BOLD_GREEN  "\x1b[1;32m"
#define RESET       "\x1b[0m"
int main() {

    
    DIR *d;              // DIR is like a "folder reader" type
                         // d will store the folder we want to read
    struct dirent *dir;  // dirent stores one file/folder name at a time
    
    // opendir(".") opens the current folder (.) 
    // "." means "this folder where program is running"
    d = opendir(".");
    
    if (d) {  // if folder opened successfully (d is not NULL)
        
        // readdir(d) reads one file/folder from the folder
        // It returns NULL when there are no more files to read
        // So this loop keeps reading until all files are read
        while ((dir = readdir(d)) != NULL) {
            
            // dir->d_name contains the name of the current file/folder
            // printf prints it on screen
      printf(BOLD_GREEN "%s\n" RESET, dir->d_name);
        }
        
        // closedir(d) closes the folder when done
        // We pass 'd' (the folder we opened)
      
        closedir(d);  // FIXED: pass the folder pointer 'd'
    }
    
    return 0;  
}