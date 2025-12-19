#include "header.h"

struct User users[MAX_USERS];
int userCount = 0;

int isUserExists(const char *username) {
    FILE *file = fopen("./data/users.txt", "r");
    if (file == NULL) return 0;
    
    char line[MAX_LENGTH * 3];
    while (fgets(line, sizeof(line), file)) {
        int id;
        char name[MAX_LENGTH];
        char password[MAX_LENGTH];
        sscanf(line, "%d %s %s", &id, name, password);
        
        if (strcmp(name, username) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

void registerUser() {
    printHeader("REGISTRATION");
    
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
    
    printf("Enter username: ");
    scanf("%s", username);
    clearInputBuffer();
    
    if (isUserExists(username)) {
        printf("User already exists!\n");
        sleep(1);
        return;
    }
    
    printf("Enter password: ");
    scanf("%s", password);
    clearInputBuffer();
    
    FILE *file = fopen("./data/users.txt", "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    
    int id = getNextUserId();
    fprintf(file, "%d %s %s\n", id, username, password);
    fclose(file);
    
    printf("Registration successful! You can now login.\n");
    sleep(1);
}

int loginUser() {
    printHeader("LOGIN");
    
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
    
    printf("Enter username: ");
    scanf("%s", username);
    clearInputBuffer();
    
    printf("Enter password: ");
    scanf("%s", password);
    clearInputBuffer();
    
    FILE *file = fopen("./data/users.txt", "r");
    if (file == NULL) return 0;
    
    char line[MAX_LENGTH * 3];
    while (fgets(line, sizeof(line), file)) {
        int id;
        char name[MAX_LENGTH];
        char pass[MAX_LENGTH];
        sscanf(line, "%d %s %s", &id, name, pass);
        
        if (strcmp(name, username) == 0 && strcmp(pass, password) == 0) {
            currentUser.id = id;
            strcpy(currentUser.name, username);
            strcpy(currentUser.password, password);
            fclose(file);
            return 1;
        }
    }
    
    fclose(file);
    return 0;
}