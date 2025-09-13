#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include <string.h>

int main() {
    // Array of commands to execute
    char *commands[][3] = {
        {"ls", "-l", NULL},
        {"date", NULL, NULL},
        {"whoami", NULL, NULL},
        {"pwd", NULL, NULL},
        {"ps", "aux", NULL}
    };
    
    int num_commands = 5;
    pid_t child_pids[num_commands];
    
    // Your implementation here
    for (int i = 0; i < num_commands; i++) {
    pid_t rc = fork();
    
    if (rc < 0) {
        // Handle fork failure
        fprintf(stderr, "Fork failed for command %d\n", i);
        exit(1);
    } else if (rc == 0) {
        // Child process
        printf("Child %d (PID: %d) executing: %s\n", 
               i, getpid(), commands[i][0]);
        
        // Execute command
        execvp(commands[i][0], commands[i]);
        
        // If execvp returns, it failed
        fprintf(stderr, "Exec failed for command: %s\n", commands[i][0]);
        exit(1);
    } else {
        // Parent process
        child_pids[i] = rc;
        printf("Parent created child %d with PID: %d\n", i, rc);
        }
    }
    // Wait for all children and collect exit statuses
    for (int i = 0; i < num_commands; i++) {
        int status;
        pid_t wc = wait(&status);
        
        if (wc == -1) {
            fprintf(stderr, "Wait failed\n");
            continue;
        }
        
        // Find which child this was
        int child_index = -1;
        for (int j = 0; j < num_commands; j++) {
            if (child_pids[j] == wc) {
                child_index = j;
                break;
            }
        }
    
    // Display results
    if (WIFEXITED(status)) {
        printf("Child %d (PID: %d) completed with exit code: %d\n",
               child_index, wc, WEXITSTATUS(status));
    } else {
        printf("Child %d (PID: %d) terminated abnormally\n",
               child_index, wc);
    }
}
    return 0;
}
