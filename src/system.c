#include "header.h"

void mainMenu() {
    while (1) {
        printHeader("MAIN MENU");
        printf("Welcome, %s!\n\n", currentUser.name);
        
        printf("1. Create New Account\n");
        printf("2. Update Account Information\n");
        printf("3. Check Account Details\n");
        printf("4. Make Transaction\n");
        printf("5. Delete Account\n");
        printf("6. Transfer Ownership\n");
        printf("7. Check All Accounts\n");
        printf("8. Logout\n");
        printf("\nSelect an option: ");
        
        int choice;
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                createNewAccount();
                break;
            case 2:
                updateAccountInfo();
                break;
            case 3:
                checkAccountDetails();
                break;
            case 4:
                makeTransaction();
                break;
            case 5:
                deleteAccount();
                break;
            case 6:
                transferOwnership();
                break;
            case 7:
                checkAllAccounts();
                break;
            case 8:
                printf("\nLogging out...\n");
                sleep(1);
                return;
            default:
                printf("\nInvalid choice!\n");
                sleep(1);
        }
    }
}

void createNewAccount() {
    printHeader("CREATE NEW ACCOUNT");
    
    struct Account newAcc;
    newAcc.id = getNextAccountId();
    newAcc.userId = currentUser.id;
    strcpy(newAcc.userName, currentUser.name);
    
    printf("Enter Account ID (unique number): ");
    scanf("%d", &newAcc.accountId);
    clearInputBuffer();
    
    // Проверка уникальности accountId
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountId == newAcc.accountId) {
            printf("Account ID already exists!\n");
            sleep(1);
            return;
        }
    }
    
    // Получение текущей даты
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(newAcc.date, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    
    printf("Enter country: ");
    scanf("%s", newAcc.country);
    clearInputBuffer();
    
    printf("Enter phone number: ");
    scanf("%s", newAcc.phone);
    clearInputBuffer();
    
    printf("Enter initial balance: ");
    scanf("%lf", &newAcc.balance);
    clearInputBuffer();
    
    printf("Select account type:\n");
    printf("1. Current\n");
    printf("2. Savings\n");
    printf("3. Fixed01 (1 year)\n");
    printf("4. Fixed02 (2 years)\n");
    printf("5. Fixed03 (3 years)\n");
    printf("Choice: ");
    
    int typeChoice;
    scanf("%d", &typeChoice);
    clearInputBuffer();
    
    switch (typeChoice) {
        case 1: strcpy(newAcc.type, "current"); break;
        case 2: strcpy(newAcc.type, "savings"); break;
        case 3: strcpy(newAcc.type, "fixed01"); break;
        case 4: strcpy(newAcc.type, "fixed02"); break;
        case 5: strcpy(newAcc.type, "fixed03"); break;
        default: strcpy(newAcc.type, "current"); break;
    }
    
    accounts[accountCount++] = newAcc;
    saveAccountsToFile();
    
    printf("\nAccount created successfully!\n");
    sleep(1);
}

void checkAllAccounts() {
    printHeader("ALL ACCOUNTS");
    
    int found = 0;
    printf("\n%-10s %-15s %-15s %-15s %-10s %-15s\n", 
           "Acc ID", "Type", "Balance", "Country", "Phone", "Date");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].userId == currentUser.id) {
            printf("%-10d %-15s $%-14.2f %-15s %-15s %-15s\n",
                   accounts[i].accountId,
                   accounts[i].type,
                   accounts[i].balance,
                   accounts[i].country,
                   accounts[i].phone,
                   accounts[i].date);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No accounts found!\n");
    }
    
    printf("\nPress Enter to continue...");
    getchar();
}