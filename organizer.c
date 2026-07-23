#include <stdio.h>      // For printf(), fopen(), fprintf() - to print and write files
#include <stdlib.h>     // For standard functions
#include <string.h>     // For strcmp(), strcpy(), strrchr() - to work with text
#include <dirent.h>     // For opendir(), readdir() - to read folders
#include <sys/stat.h>   // For stat(), S_ISREG - to get file info

// This part makes it work on Windows and Linux
#ifdef _WIN32           // If you're on Windows
    #include <direct.h> // Windows needs this
    #define CREATE_DIR(path) _mkdir(path)  // Windows way to make folder
#else                   // If you're on Linux/Mac
    #define CREATE_DIR(path) mkdir(path, 0777)  // Linux way to make folder
#endif

int main() {
    DIR *d;                    // Folder reader - will hold our folder
    struct dirent *dir;        // File holder - one file at a time
    struct stat file_stat;     // Info holder - details about each file

    d = opendir(".");          // Open the current folder
    
    if (!d) {                  // If folder didn't open (d is empty)
        perror("Unable to open directory");  // Print error message
        return 1;              // Stop program with error code
    }

    // Keep reading files until there are no more
    while ((dir = readdir(d)) != NULL) {
        
        // 1. Skip the current folder "." and parent folder ".."
        // We don't want to move these!
        if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0)
            continue;  // Skip this one, go to next file

        // 2. Skip THIS program's files so they don't get moved
        // This prevents the organizer from moving itself!
        if (strcmp(dir->d_name, "organizer.c") == 0 || 
            strcmp(dir->d_name, "organizer.exe") == 0 || 
            strcmp(dir->d_name, "organizer_log.txt") == 0) {
            continue;  // Skip these files
        }

        // Get all info about this file
        if (stat(dir->d_name, &file_stat) == 0) {
            
            // Check if it's a real file (not a folder)
            if (S_ISREG(file_stat.st_mode)) {
                
                // Find the LAST dot in the filename
                // Example: "document.pdf" → ext points to ".pdf"
                char *ext = strrchr(dir->d_name, '.');

                // Only process files that HAVE an extension
                // AND aren't hidden files like ".gitignore"
                // (ext != dir->d_name means the dot isn't at the start)
                if (ext != NULL && ext != dir->d_name) {
                    
                    char folder_name[256];  // Will hold folder name (like "pdf")
                    char new_path[512];     // Will hold new file location

                    // Copy the extension WITHOUT the dot
                    // "pdf" from ".pdf", "txt" from ".txt"
                    strcpy(folder_name, ext + 1);

                    // Create a folder with that name (if it doesn't exist)
                    CREATE_DIR(folder_name);

                    // Build the new path: "pdf/document.pdf"
                    snprintf(new_path, sizeof(new_path), "%s/%s", folder_name, dir->d_name);

                    // Move the file into its new folder
                    if (rename(dir->d_name, new_path) == 0) {
                        printf("Moved: %s -> %s/\n", dir->d_name, folder_name);

                        // 3. Save this move to a LOG FILE so we can undo it later
                        FILE *log_file = fopen("organizer_log.txt", "a");  // Open log file in APPEND mode
                        if (log_file) {  // If file opened successfully
                            // Save the move as: new_location|original_location
                            // Example: "pdf/document.pdf|document.pdf"
                            fprintf(log_file, "%s|%s\n", new_path, dir->d_name);
                            fclose(log_file);  // Close the log file
                        }
                    } else {
                        perror("Error moving file");  // Print if move failed
                    }
                }
            }
        }
    }

    closedir(d);   // Close the folder when done
    return 0;      // Program finished successfully
}