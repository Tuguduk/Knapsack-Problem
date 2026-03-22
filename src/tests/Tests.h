#ifndef TESTS_H
#define TESTS_H

#include "AVLTree.h"
#include "TreeDictionary.h"
#include "Item.h"
#include "Knapsack.h"
#include <iostream>
#include <cassert>

class Tests {
public:
    // Тест AVL-дерева
    static void testAVLTree() {
        std::cout << "Тест AVL-дерева..." << std::endl;

        AVLTree<int, std::string> tree;

        // Тест вставки
        tree.insert(10, "десять");
        tree.insert(5, "пять");
        tree.insert(15, "пятнадцать");
        tree.insert(3, "три");
        tree.insert(7, "семь");

        assert(tree.getSize() == 5);
        assert(tree.contains(10));
        assert(tree.contains(5));
        assert(!tree.contains(100));

        // Тест поиска
        std::string* val = tree.find(10);
        assert(val != nullptr);
        assert(*val == "десять");

        // Тест удаления
        tree.remove(5);
        assert(!tree.contains(5));
        assert(tree.getSize() == 4);

        std::cout << "  ✓ AVL-дерево работает корректно" << std::endl;
    }

    // Тест словаря
    static void testDictionary() {
        std::cout << "Тест словаря..." << std::endl;

        TreeDictionary<int, int> dict;

        dict.add(1, 100);
        dict.add(2, 200);
        dict.add(3, 300);

        assert(dict.containsKey(1));
        assert(dict.get(1) == 100);
        assert(dict.getCount() == 3);

        dict.remove(2);
        assert(!dict.containsKey(2));
        assert(dict.getCount() == 2);

        std::cout << "  ✓ Словарь работает корректно" << std::endl;
    }

    // Тест предмета и рюкзака
    static void testKnapsack() {
        std::cout << "Тест рюкзака..." << std::endl;

        Knapsack knapsack(100, 100, 50);

        Item item1(0, 20, 20, 10, 30);
        Item item2(1, 30, 30, 15, 50);
        Item item3(2, 60, 60, 40, 100);  // Слишком тяжелый

        // Тест размещения
        item1.x = knapsack.x;
        item1.y = knapsack.y;
        assert(knapsack.canPlaceAtCurrentPos(item1));
        assert(knapsack.placeItem(item1));
        assert(knapsack.currentWeight == 10);
        assert(knapsack.currentValue == 30);

        // Тест пересечения
        item2.x = knapsack.x;
        item2.y = knapsack.y;
        assert(!knapsack.canPlaceAtCurrentPos(item2));  // Пересекается с item1

        // Размещаем рядом
        item2.x = knapsack.x + 20;
        item2.y = knapsack.y;
        assert(knapsack.placeItem(item2));
        assert(knapsack.currentWeight == 25);

        // Тест превышения веса
        item3.x = knapsack.x + 50;
        item3.y = knapsack.y;
        assert(!knapsack.canPlaceAtCurrentPos(item3));  // Слишком тяжелый

        std::cout << "  ✓ Рюкзак работает корректно" << std::endl;
    }

    // Запустить все тесты
    static void runAll() {
        std::cout << "\n========================================" << std::endl;
        std::cout << "ЗАПУСК ТЕСТОВ" << std::endl;
        std::cout << "========================================\n" << std::endl;

        testAVLTree();
        testDictionary();
        testKnapsack();

        std::cout << "\n========================================" << std::endl;
        std::cout << "ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО! ✓" << std::endl;
        std::cout << "========================================\n" << std::endl;
    }
};

#endif // TESTS_H
