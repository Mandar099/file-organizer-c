#include <stdio.h>      // For printf(), fopen(), fprintf() - to print and write files
#include <stdlib.h>     // For standard functions
#include <string.h>     // For strcmp(), strcasecmp() - to work with text
#include <dirent.h>     // For opendir(), readdir() - to read folders
#include <sys/stat.h>   // For stat(), S_ISREG - to get file info

// This part makes it work on Windows and Linux
#ifdef _WIN32           // If you're on Windows
    #include <direct.h> // Windows needs this
    #define CREATE_DIR(path) _mkdir(path)  // Windows way to make folder
#else                   // If you're on Linux/Mac
    #define CREATE_DIR(path) mkdir(path, 0777)  // Linux way to make folder
#endif

// Define a structure that pairs an extension with a category
// Think of it like a dictionary: extension → category
typedef struct {
    const char *extension;  // File extension like "pdf"
    const char *category;   // Category name like "Documents"
} ExtensionMapping;

// Create a list of rules - what extension goes to what folder
ExtensionMapping rules[] = {
    // Documents - all these go into "Documents" folder
    {"pdf",  "Documents"},
    {"docx", "Documents"},
    {"doc",  "Documents"},
    {"txt",  "Documents"},
    {"pptx", "Documents"},
    
    // Images - all these go into "Images" folder
    {"jpg",  "Images"},
    {"jpeg", "Images"},
    {"png",  "Images"},
    {"gif",  "Images"},

    // Audio - all these go into "Audio" folder
    {"mp3",  "Audio"},
    {"wav",  "Audio"},
    
    // Videos - all these go into "Videos" folder
    {"mp4",  "Videos"},
    {"mkv",  "Videos"},

    // Archives - all these go into "Archives" folder
    {"zip",  "Archives"},
    {"rar",  "Archives"},
    
    // Code files - all these go into "Code" folder
    {"c",    "Code"},
    {"cpp",  "Code"},
    {"py",   "Code"}
};

// Calculate how many rules we have
int num_rules = sizeof(rules) / sizeof(rules[0]);

// Helper function: Finds what category an extension belongs to
// Input: "pdf" → Returns "Documents"
// Input: "mp3" → Returns "Audio"
// Input: "xyz" → Returns "Others" (if not found)
const char* get_category(const char *ext) {
    for (int i = 0; i < num_rules; i++) {
        // strcasecmp ignores case - so "PDF" and "pdf" are the same
        if (strcasecmp(ext, rules[i].extension) == 0) {
            return rules[i].category;  // Found it! Return the category
        }
    }
    return "Others"; // Default folder for extensions we don't know
}

int main() {
    DIR *d = opendir(".");  // Open the current folder
    struct dirent *dir;     // Will hold one file name at a time
    struct stat file_stat;  // Will hold file details

    if (!d) {               // If folder didn't open
        perror("Unable to open directory");
        return 1;
    }

    // Print a nice title
    printf("=========================================\n");
    printf("   CATEGORY-BASED FILE ORGANIZER         \n");
    printf("=========================================\n\n");

    // Loop through every file in the folder
    while ((dir = readdir(d)) != NULL) {
        
        // Skip: current folder, parent folder, our own files, and log file
        if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0 ||
            strcmp(dir->d_name, "config.c") == 0 || strcmp(dir->d_name, "config.exe") == 0 ||
            strcmp(dir->d_name, "organizer_log.txt") == 0) {
            continue;  // Skip these, go to next file
        }

        // Get file info and check if it's a regular file
        if (stat(dir->d_name, &file_stat) == 0 && S_ISREG(file_stat.st_mode)) {
            
            // Find the last dot in the filename
            char *ext = strrchr(dir->d_name, '.');

            // Only process files with extensions (not .gitignore)
            if (ext != NULL && ext != dir->d_name) {
                
                // Get extension without the dot: "pdf" from ".pdf"
                const char *ext_name = ext + 1;
                
                // Find what category this extension belongs to
                // Example: "pdf" → "Documents", "mp3" → "Audio"
                const char *category = get_category(ext_name);

                char new_path[512];  // Will hold the new file location
                
                // Create the category folder (if it doesn't exist)
                CREATE_DIR(category);

                // Build new path: "Documents/resume.pdf"
                snprintf(new_path, sizeof(new_path), "%s/%s", category, dir->d_name);

                // Move the file to its category folder
                if (rename(dir->d_name, new_path) == 0) {
                    printf("Moved: %-20s ==> %s/\n", dir->d_name, category);

                    // Log the move for undo support
                    FILE *log_file = fopen("organizer_log.txt", "a");
                    if (log_file) {
                        fprintf(log_file, "%s|%s\n", new_path, dir->d_name);
                        fclose(log_file);
                    }
                } else {
                    perror("Error moving file");
                }
            }
        }
    }

    closedir(d);  // Close the folder
    return 0;     // Program finished
}