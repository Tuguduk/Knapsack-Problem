@echo off
echo ============================================
echo Сборка проекта "Задача о 2D Рюкзаке"
echo ============================================
echo.

if not exist build mkdir build
cd build

echo Настройка проекта...
cmake .. -G "MinGW Makefiles"

if %errorlevel% neq 0 (
    echo Ошибка при настройке проекта!
    pause
    exit /b 1
)

echo.
echo Компиляция...
cmake --build .

if %errorlevel% neq 0 (
    echo Ошибка при компиляции!
    pause
    exit /b 1
)

echo.
echo ============================================
echo Проект успешно собран!
echo Исполняемый файл: build/Knapsack2D.exe
echo ============================================
echo.

pause
