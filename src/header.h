#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_LENGTH 100
#define MAX_USERS 100
#define MAX_ACCOUNTS 100

// Структура для пользователя
struct User {
    int id;
    char name[MAX_LENGTH];
    char password[MAX_LENGTH];
};

// Структура для банковского аккаунта
struct Account {
    int id;
    int userId;
    char userName[MAX_LENGTH];
    int accountId;
    char date[MAX_LENGTH];
    char country[MAX_LENGTH];
    char phone[MAX_LENGTH];
    double balance;
    char type[MAX_LENGTH];
};

// Глобальные переменные
extern struct User currentUser;
extern struct Account accounts[MAX_ACCOUNTS];
extern int accountCount;

// Прототипы функций из auth.c
void registerUser();
int loginUser();
int isUserExists(const char *username);

// Прототипы функций из system.c
void mainMenu();
void createNewAccount();
void checkAllAccounts();

// Прототипы функций из account.c
void updateAccountInfo();
void checkAccountDetails();
void deleteAccount();
void transferOwnership();
void saveAccountsToFile();
void loadAccountsFromFile();
void loadUsersFromFile();
void saveUsersToFile();

// Прототипы функций из transaction.c
void makeTransaction();

// Прототипы функций из utils.c
int getNextUserId();
int getNextAccountId();
void clearInputBuffer();
void printHeader(const char *title);
double calculateInterest(struct Account acc);

#endif