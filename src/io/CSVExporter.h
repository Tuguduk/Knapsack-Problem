#ifndef CSVEXPORTER_H
#define CSVEXPORTER_H

#include "Item.h"
#include "Knapsack.h"
#include <fstream>
#include <vector>
#include <string>

class CSVExporter {
public:
    // Экспорт результата в CSV
    static bool exportToCSV(const std::string& filename,
                           const std::vector<Item>& items,
                           const Knapsack& knapsack,
                           int nodesVisited,
                           long long timeMs) {
        std::ofstream file(filename);

        if (!file.is_open()) return false;

        // Заголовки
        file << "ID,Название,Ширина,Высота,Вес,Стоимость,Размещен,ПозицияX,ПозицияY" << std::endl;

        // Данные предметов
        for (const auto& item : items) {
            file << item.id << ","
                 << item.name << ","
                 << item.width << ","
                 << item.height << ","
                 << item.weight << ","
                 << item.value << ","
                 << (item.placed ? "Да" : "Нет") << ","
                 << (item.placed ? std::to_string(item.x - knapsack.x) : "") << ","
                 << (item.placed ? std::to_string(item.y - knapsack.y) : "")
                 << std::endl;
        }

        file << std::endl;
        file << "=== СТАТИСТИКА ===" << std::endl;
        file << "Размер рюкзака," << knapsack.width << "x" << knapsack.height << std::endl;
        file << "Максимальный вес (кг)," << knapsack.maxWeight << std::endl;
        file << "Текущий вес (кг)," << knapsack.currentWeight << std::endl;
        file << "Общая стоимость (руб)," << knapsack.currentValue << std::endl;
        file << "Заполненность (%)," << knapsack.getFillPercentage() << std::endl;
        file << "Количество предметов," << knapsack.placedItems.size() << std::endl;
        file << "Узлов посещено," << nodesVisited << std::endl;
        file << "Время выполнения (мс)," << timeMs << std::endl;

        file.close();
        return true;
    }

    // Экспорт истории тестирования
    static bool exportBenchmark(const std::string& filename,
                               const std::vector<std::tuple<int, int, long long>>& results) {
        std::ofstream file(filename);

        if (!file.is_open()) return false;

        file << "КоличествоПредметов,УзловПосещено,ВремяМс" << std::endl;

        for (const auto& [items, nodes, time] : results) {
            file << items << "," << nodes << "," << time << std::endl;
        }

        file.close();
        return true;
    }
};

#endif // CSVEXPORTER_H
