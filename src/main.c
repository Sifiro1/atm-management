#include "header.h"

struct User currentUser;
struct Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

int main() {
    loadAccountsFromFile();
    
    while (1) {
        printHeader("ATM MANAGEMENT SYSTEM");
        printf("\n1. Login\n");
        printf("2. Register\n");
        printf("3. Exit\n");
        printf("\nSelect an option: ");
        
        int choice;
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                if (loginUser()) {
                    printf("\nLogin successful!\n");
                    sleep(1);
                    mainMenu();
                } else {
                    printf("\nLogin failed!\n");
                    sleep(1);
                }
                break;
            case 2:
                registerUser();
                break;
            case 3:
                printf("\nGoodbye!\n");
                saveAccountsToFile();
                exit(0);
            default:
                printf("\nInvalid choice!\n");
                sleep(1);
        }
    }
    
    return 0;
}