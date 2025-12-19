#include "header.h"

int getNextUserId() {
    FILE *file = fopen("./data/users.txt", "r");
    if (file == NULL) return 0;
    
    int maxId = -1;
    char line[MAX_LENGTH * 3];
    
    while (fgets(line, sizeof(line), file)) {
        int id;
        char name[MAX_LENGTH];
        char password[MAX_LENGTH];
        sscanf(line, "%d %s %s", &id, name, password);
        if (id > maxId) maxId = id;
    }
    
    fclose(file);
    return maxId + 1;
}

int getNextAccountId() {
    int maxId = -1;
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].id > maxId) maxId = accounts[i].id;
    }
    return maxId + 1;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void printHeader(const char *title) {
    system("clear || cls");
    printf("========================================\n");
    printf("    ATM MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    if (title) {
        printf("    %s\n", title);
        printf("----------------------------------------\n");
    }
}

double calculateInterest(struct Account acc) {
    double rate = 0.0;
    
    if (strcmp(acc.type, "savings") == 0) {
        rate = 0.07; // 7%
    } else if (strcmp(acc.type, "fixed01") == 0) {
        rate = 0.04; // 4%
    } else if (strcmp(acc.type, "fixed02") == 0) {
        rate = 0.05; // 5%
    } else if (strcmp(acc.type, "fixed03") == 0) {
        rate = 0.08; // 8%
    }
    
    return acc.balance * rate / 12; // Месячный процент
}