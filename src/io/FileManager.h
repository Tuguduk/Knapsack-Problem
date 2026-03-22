#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Item.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>

class FileManager {
public:
    // Загрузить предметы из файла
    static std::vector<Item> loadItems(const std::string& filename) {
        std::vector<Item> items;
        std::ifstream file(filename);

        if (!file.is_open()) {
            std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
            return items;
        }

        int count;
        file >> count;
        file.ignore();  // Пропускаем перевод строки

        for (int i = 0; i < count; i++) {
            std::string line;
            if (!std::getline(file, line)) break;

            std::istringstream iss(line);
            int w, h, wt, val;
            std::string name;

            iss >> w >> h >> wt >> val;
            std::getline(iss, name);

            // Убираем пробелы в начале
            if (!name.empty() && name[0] == ' ') {
                name = name.substr(1);
            }

            // Заменяем подчеркивания на пробелы
            for (char& c : name) {
                if (c == '_') c = ' ';
            }

            items.push_back(Item(i, w, h, wt, val, name));
        }

        file.close();
        return items;
    }

    // Сохранить результат в файл
    static bool saveResult(const std::string& filename, 
                          const std::vector<Item>& items,
                          const Knapsack& knapsack) {
        std::ofstream file(filename);

        if (!file.is_open()) {
            std::cerr << "Ошибка: не удалось создать файл " << filename << std::endl;
            return false;
        }

        file << "=== РЕЗУЛЬТАТ РЕШЕНИЯ ЗАДАЧИ О РЮКЗАКЕ ===" << std::endl;
        file << std::endl;
        file << "Размер рюкзака: " << knapsack.width << " x " << knapsack.height << std::endl;
        file << "Максимальный вес: " << knapsack.maxWeight << " кг" << std::endl;
        file << std::endl;
        file << "Текущий вес: " << knapsack.currentWeight << " кг" << std::endl;
        file << "Общая стоимость: " << knapsack.currentValue << " руб" << std::endl;
        file << "Заполненность: " << knapsack.getFillPercentage() << "%" << std::endl;
        file << std::endl;
        file << "Размещенные предметы:" << std::endl;
        file << "----------------------------------------" << std::endl;

        for (const Item* item : knapsack.placedItems) {
            file << "ID: " << item->id 
                 << ", Название: " << item->name
                 << ", Размер: " << item->width << "x" << item->height
                 << ", Вес: " << item->weight << " кг"
                 << ", Стоимость: " << item->value << " руб"
                 << ", Позиция: (" << (item->x - knapsack.x) 
                 << ", " << (item->y - knapsack.y) << ")"
                 << std::endl;
        }

        file.close();
        return true;
    }
};

#endif // FILEMANAGER_H
