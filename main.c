// These are like importing tools we need
// stdio.h - for printing stuff on screen and reading input
// stdlib.h - for general useful functions
// string.h - for working with text (like finding dots in filenames)
// ctype.h - for converting letters to uppercase (for Y/N questions)
// dirent.h - for looking inside folders
// sys/stat.h - for getting file information (like "is this a file or folder?")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/stat.h>

// This part handles a annoying difference between Windows and Linux
// On Windows, making a folder is _mkdir()
// On Linux, it's mkdir() with extra permissions
// So we define a macro that works on both
#ifdef _WIN32
    #include <direct.h>
    #define CREATE_DIR(path) _mkdir(path)
#else
    #define CREATE_DIR(path) mkdir(path, 0777)
#endif

// === Color Codes ===
#define RESET       "\x1b[0m"

#define RED         "\x1b[31m"
#define BOLD_RED    "\x1b[1;31m"

#define GREEN       "\x1b[32m"
#define BOLD_GREEN  "\x1b[1;32m"

#define YELLOW      "\x1b[33m"
#define BOLD_YELLOW "\x1b[1;33m"

#define BLUE        "\x1b[34m"
#define BOLD_BLUE   "\x1b[1;34m"

#define MAGENTA     "\x1b[35m"
#define BOLD_MAGENTA "\x1b[1;35m"

#define CYAN        "\x1b[36m"
#define BOLD_CYAN   "\x1b[1;36m"
// This is the name of our log file where we keep track of moves
// So we can undo them later if needed
#define LOG_FILE "organizer_log.txt"

// List of files that should NEVER be moved
// This includes all our source code files and executables
// So the program doesn't accidentally move itself!
const char *PROJECT_FILES[] = {
    "main.c", "organizer.c", "config.c", "undo.c",
    "ext_filter.c", "filter_file.c", "list_files.c",
    "file_organizer_all_in_one.c", "main.exe", "organizer.exe",
    "config.exe", "undo.exe", "ext_filter.exe", "filter_file.exe",
    "list_files.exe", "file_organizer_all_in_one.exe", LOG_FILE
};

// Calculate how many files are in the protection list
int num_project_files = sizeof(PROJECT_FILES) / sizeof(PROJECT_FILES[0]);

// This function checks if a file is on our protected list
// Returns 1 if it's protected (shouldn't be moved)
// Returns 0 if it's safe to move
int is_project_file(const char *filename) {
    for (int i = 0; i < num_project_files; i++) {
#ifdef _WIN32
        // Windows doesn't care about case - "FILE.C" and "file.c" are the same
        if (stricmp(filename, PROJECT_FILES[i]) == 0) return 1;
#else
        // Linux/Unix also doesn't care about case for this check
        if (strcasecmp(filename, PROJECT_FILES[i]) == 0) return 1;
#endif
    }
    return 0;
}

// 1. List Files - Just shows what's in a folder
// Useful to see what you're about to organize
void list_files_in_dir(const char *dir_path) {
    // Open the folder
    DIR *d = opendir(dir_path);
    struct dirent *dir;

    // If we can't open it, show error and leave
    if (!d) {
        perror("Error opening directory");
        return;
    }

    // Print header
    printf(BOLD_BLUE"\n--- FILE LISTING ---\n"RESET);
    
    // Read each file in the folder and print its name
    while ((dir = readdir(d)) != NULL) {
        // Skip "." and ".." - they're not real files
        if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0)
            continue;
        
        printf(BOLD_GREEN "%s\n" RESET, dir->d_name);
    }
    closedir(d);
}

// This saves what we moved so we can undo it later
// It writes to our log file in format: original|moved
void log_action(const char *old_path, const char *new_path) {
    FILE *f = fopen(LOG_FILE, "a");  // Open in append mode (add to end)
    if (f) {
        fprintf(f, "%s|%s\n", old_path, new_path);  // Save both paths
        fclose(f);
    }
}

// 2. Main Organizer - This does the actual work
// Organizes files into folders based on their extension
void organize_directory(const char *dir_path, int dry_run) {
    // Open the folder
    DIR *d = opendir(dir_path);
    struct dirent *dir;
    struct stat file_stat;
    char full_path[512];
    int file_count = 0;

    if (!d) {
        perror("Error opening directory");
        return;
    }

    // Tell user what mode we're in
    printf("\n--- %s ---\n", dry_run ? "DRY RUN (PREVIEW)" : "EXECUTING FILE ORGANIZATION");

    // Go through each file in the folder
    while ((dir = readdir(d)) != NULL) {
        // Skip "." and ".."
        if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0)
            continue;

        // Check if this is a protected project file
        if (is_project_file(dir->d_name)) {
            printf("[PROTECTED] Skipping project file: %s\n", dir->d_name);
            continue;
        }

        // Build the full path to the file
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, dir->d_name);

        // Check if it's a regular file (not a folder)
        if (stat(full_path, &file_stat) == 0 && S_ISREG(file_stat.st_mode)) {
            // Find the last dot in the filename
            char *ext = strrchr(dir->d_name, '.');

            // Only process files that have an extension
            if (ext != NULL && ext != dir->d_name) {
                char folder_name[256];
                char new_folder_path[512];
                char new_file_path[512];

                // Get the extension without the dot
                strcpy(folder_name, ext + 1);
                
                // Build paths for new folder and new file location
                snprintf(new_folder_path, sizeof(new_folder_path), "%s/%s", dir_path, folder_name);
                snprintf(new_file_path, sizeof(new_file_path), "%s/%s", new_folder_path, dir->d_name);

                // If dry_run is 1, just show what we WOULD do
                if (dry_run) {
                    printf("[PREVIEW] Move: %-25s ==> %s/\n", dir->d_name, folder_name);
                } else {
                    // Actually do it - create folder and move file
                    CREATE_DIR(new_folder_path);
                    if (rename(full_path, new_file_path) == 0) {
                        printf("[SUCCESS] Moved: %-25s ==> %s/\n", dir->d_name, folder_name);
                        // Save this move so we can undo it later
                        log_action(full_path, new_file_path);
                    } else {
                        perror("[ERROR] Failed to move file");
                    }
                }
                file_count++;
            }
        }
    }

    closedir(d);
    printf("\nTotal files processed: %d\n", file_count);
}

// 3. Undo - Reverses everything we did
// Reads the log file and moves files back to their original locations
void undo_last_organization() {
    // Try to open the log file
    FILE *f = fopen(LOG_FILE, "r");
    if (!f) {
        printf("\nNo log file found. Nothing to undo!\n");
        return;
    }

    char line[1024];
    int restored = 0;
    printf("\n--- UNDOING LAST OPERATION ---\n");

    // Read each line in the log file
    while (fgets(line, sizeof(line), f)) {
        // Remove any newline characters
        line[strcspn(line, "\r\n")] = 0;
        
        // Find the separator '|' between the two paths
        char *separator = strchr(line, '|');
        if (separator) {
            // Split the line into original and moved paths
            *separator = '\0';
            char *orig_path = line;
            char *moved_path = separator + 1;

            // Move the file back to its original location
            if (rename(moved_path, orig_path) == 0) {
                printf("[RESTORED] %s ==> %s\n", moved_path, orig_path);
                restored++;
            }
        }
    }
    fclose(f);

    // Delete the log file so we don't undo twice
    remove(LOG_FILE);
    printf("\nUndo complete. Total files restored: %d\n", restored);
}

// The main function - where everything starts
int main() {
    char target_path[256];
    int choice;
    char repeat;

    // Fancy welcome banner - just for looks
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                                                              ║\n");
    printf("║         ██╗  ██╗███████╗██╗     ██╗      ██████╗             ║\n");
    printf("║         ██║  ██║██╔════╝██║     ██║     ██╔═══██╗            ║\n");
    printf("║         ███████║█████╗  ██║     ██║     ██║   ██║            ║\n");
    printf("║         ██╔══██║██╔══╝  ██║     ██║     ██║   ██║            ║\n");
    printf("║         ██║  ██║███████╗███████╗███████╗╚██████╔╝            ║\n");
    printf("║         ╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝ ╚═════╝             ║\n");
    printf("║                                                              ║\n");
    printf("║     ✿═══✿═══✿═══✿═══✿═══✿═══✿═══✿═══✿═══✿═══✿═══✿═══✿        ║\n");
    printf("║                                                              ║\n");
    printf("║           Welcome to File Organizer Utility!                 ║\n");
    printf("║                                                              ║\n");
    printf("║ Developer: Mandar                                            ║\n");
    printf("║ Version: 1.00                                                ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    
    printf("\n" BOLD_RED "⚠ WARNING: Do NOT run this in your code folder!\n" RESET);
    printf("   Create a separate test folder and organize that.\n\n");

    printf("\n"BOLD_RED"NOTE:"RESET);
    printf("\n"BOLD_MAGENTA"YOU CAN EXIT THIS ALSO BY PRESSING " BOLD_RED"  CTRL+C "RESET BOLD_MAGENTA"  IN YOUR KEYBOARD \n " RESET);
    
    // Main menu loop - keeps running until user exits
    do {
        // Show the main menu
      printf(BOLD_YELLOW
        "\n=========================================\n"
        "      ALL-IN-ONE C FILE ORGANIZER        \n"
        "=========================================\n"
        "1. List Files in Directory\n"
        "2. Dry Run (Preview Organization)\n"
        "3. Execute Organization (Move Files)\n"
        "4. Undo Last Organization\n"
        "5. Exit\n"
        "Select an option (1-5): " RESET);
        // Get user's choice
        if (scanf("%d", &choice) != 1) break;

        // If they chose exit, break out of the loop
        if (choice == 5) break;

        // If they chose undo, just run undo (doesn't need a folder path)
        if (choice == 4) {
            undo_last_organization();
        } else {
            // For all other options, ask which folder to work with
            printf("\nEnter target directory path (use '.' for current): ");
            scanf("%255s", target_path);

            // Call the appropriate function based on choice
            switch (choice) {
                case 1:
                    list_files_in_dir(target_path);
                    break;
                case 2:
                    organize_directory(target_path, 1);  // Dry run
                    break;
                case 3:
                    organize_directory(target_path, 0);  // Execute
                    break;
                default:
                    printf("Invalid option.\n");
            }
        }

        // Ask if they want to do more
        printf("\nWould you like to perform another operation? (Y/N): ");
        scanf(" %c", &repeat);
        repeat = toupper(repeat);

    } while (repeat == 'Y');  // Keep going if they said yes

    // Goodbye message with social links
    printf("\n" BOLD_BLUE "--------------------------------------------------\n");
    printf(BOLD_YELLOW "\nExiting program. Have a great day!\n" RESET);
    printf(BOLD_CYAN "\n  [ Connect with me on ]\n" RESET);
    printf(BOLD_BLUE "  -> GitHub   : " RESET "https://github.com/Mandar099\n");
    printf(BOLD_BLUE "  -> LinkedIn : " RESET "https://www.linkedin.com/in/mandar099/\n");
    printf(BOLD_BLUE "\n--------------------------------------------------\n" RESET);


  printf(BOLD_GREEN"\nPress Enter to close this window..."RESET);
    
  int c;
    while ((c = getchar()) != '\n' && c != EOF);

    // 2. Wait specifically for the user to press ENTER
    getchar();

    return 0;
}