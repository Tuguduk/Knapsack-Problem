# ⚡ БЫСТРАЯ ШПАРГАЛКА - ЗАПУСК В 5 ШАГОВ

## 1️⃣ СКОПИРУЙТЕ ФАЙЛЫ

**Откройте Проводник:**
```
C:\Users\Павел\Downloads\lab2_inf_Лера\lab2_inf\
```

**Замените файлы (Ctrl+C → Ctrl+V → Yes):**
```
server_CLEAN.cpp                    →   src\web\server.cpp
Knapsack_WORKING.h                  →   src\knapsack\Knapsack.h
KnapsackSolver_WORKING.h            →   src\knapsack\KnapsackSolver.h
```

---

## 2️⃣ ОТКРОЙТЕ POWERSHELL

```
Win + X  →  Выберите "Windows PowerShell"
```

---

## 3️⃣ ПЕРЕЙДИТЕ В ПАПКУ

```powershell
cd C:\Users\Павел\Downloads\lab2_inf_Лера\lab2_inf
```

Проверьте, что вы там:
```powershell
ls
```

Должны увидеть: `CMakeLists.txt`, `src`, `data` и т.д.

---

## 4️⃣ СКОМПИЛИРУЙТЕ (одна строка)

```powershell
g++ -std=c++17 -O2 -I./src -I./src/knapsack -I./src/data_structures -I./src/io -I./src/web src/web/server.cpp -o knapsack_server.exe -lws2_32
```

**Ждите 5-10 секунд.**

Если компилировалось успешно → **ничего не выведется** (это нормально)

---

## 5️⃣ ЗАПУСТИТЕ

```powershell
./knapsack_server.exe
```

**Должно вывести:**
```
=== 2D Knapsack Web Server ===
Open: http://localhost:8080
Items: 15
Press Ctrl+C to stop
```

**Консоль ОСТАНЕТСЯ открыта** - это нормально!

---

## 🌐 ОТКРОЙТЕ В БРАУЗЕРЕ

**Любой браузер (Chrome, Firefox, Edge):**

```
http://localhost:8080
```

**Готово!** 🎉 Программа работает!

---

## 📝 КАК ИСПОЛЬЗОВАТЬ

| Что делать | Как |
|-----------|-----|
| **Выбрать предмет** | Откройте dropdown → выберите предмет |
| **Решить** | Нажмите "🎯 Solve" |
| **Очистить** | Нажмите "🗑️ Clear" |
| **Отменить фиксирование** | Выберите "--- None (Normal Mode) ---" |
| **Закрыть программу** | В PowerShell нажмите `Ctrl+C` |

---

## 🆘 ЕСЛИ ОШИБКА

### "Port 8080 in use"
```powershell
netstat -ano | findstr :8080
taskkill /PID <число> /F
```

### "Cannot find -lws2_32"
```powershell
g++ -std=c++17 -O2 -I./src src/web/server.cpp -o knapsack_server.exe -lws2_32 -static
```

### "Предметы не видно"
1. Обновите браузер (F5)
2. Откройте `http://localhost:8080` (без https://)
3. Проверьте консоль (F12)

---

**ВСЕ! Программа готова к использованию!** ✅
