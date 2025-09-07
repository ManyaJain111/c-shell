// prompt.c
// functions for displaying the shell prompt

#include "shell.h"

// displays the shell prompt
void display_prompt() {
    char hostname[HOST_NAME_MAX + 1];
    char current_folder[PATH_MAX];
    char *username_str = NULL;
    struct passwd *pw = getpwuid(getuid());

    if (pw != NULL) {
        username_str = pw->pw_name;
    } else {
        username_str = "unknown";
    }

    if (gethostname(hostname, sizeof(hostname)) == -1) {
        perror("msh: gethostname failed");
        strcpy(hostname, "unknown_host");
    }
    hostname[HOST_NAME_MAX] = '\0';

    if (getcwd(current_folder, sizeof(current_folder)) == NULL) {
        perror("msh: getcwd failed");
        strcpy(current_folder, "error_folder");
    }

    char display_folder[PATH_MAX];
    // support ~
    if (home_folder != NULL && strncmp(current_folder, home_folder, strlen(home_folder)) == 0) {
        if (strlen(current_folder) == strlen(home_folder)) {
            strcpy(display_folder, "~");
        } else {
            snprintf(display_folder, sizeof(display_folder), "~%s", current_folder + strlen(home_folder));
        }
    } else {
        strcpy(display_folder, current_folder);
    }

    printf("\033[1;36m<\033[1;32m%s@%s:\033[1;35m\033[1;33m %s\033[1;36m>\033[0m ",
           username_str,
           hostname,
           display_folder);

    // printf("<%s@%s:%s> ", username_str, hostname, display_folder);
    fflush(stdout); // ensure prompt is displayed immediately
}
