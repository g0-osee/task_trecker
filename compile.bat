@echo off
gcc -Wall -Wextra -std=c99 -O2 main.c storage.c calendar.c stats.c -o task_tracker
chcp 65001
if %errorlevel% equ 0 (
    echo Сборка успешна!
    echo Запуск программы...
    task_tracker.exe
) else (
    echo Ошибка компиляции!
    pause
)