# Создайте необходимые директории
mkdir -p obj bin data
# Скомпилируйте проект
make
# или
gcc -Wall -Wextra -std=c11 src/*.c -o bin/atm

Запуск программы
./bin/atm

Для перекомпиляции:
make clean
make
# или
make rebuild

=======================================
    ATM MANAGEMENT SYSTEM
========================================
    ATM MANAGEMENT SYSTEM
----------------------------------------

1. Login
2. Register
3. Exit

Select an option: 3

Goodbye!

========================================
    ATM MANAGEMENT SYSTEM
========================================
    MAIN MENU
----------------------------------------
Welcome, testuser2!

1. Create New Account
2. Update Account Information
3. Check Account Details
4. Make Transaction
5. Delete Account
6. Transfer Ownership
7. Check All Accounts
8. Logout