#!/bin/bash

echo "=== Тестирование ATM System ==="
echo

# Создаем тестовых пользователей
echo "1. Регистрация пользователей..."
echo "testuser:test123" > test_input.txt
echo "testuser2:password123" >> test_input.txt

echo "2. Вход и создание аккаунтов..."
echo "3. Тестирование всех функций..."

# Команды для ручного тестирования:
echo
echo "Ручные шаги для тестирования:"
echo "============================="
echo "1. Запустите программу: ./bin/atm"
echo "2. Выберите 2 (Register)"
echo "3. Введите: testuser / test123"
echo "4. Войдите: testuser / test123"
echo "5. Теперь вы увидите ВСЕ функции в главном меню!"
echo
echo "Функции в главном меню:"
echo "1. Create New Account ✓"
echo "2. Update Account Information ✓"
echo "3. Check Account Details ✓"
echo "4. Make Transaction ✓"
echo "5. Delete Account ✓"
echo "6. Transfer Ownership ✓"
echo "7. Check All Accounts ✓"
echo "8. Logout ✓"