#ifndef KNAPSACK_H
#define KNAPSACK_H

#include "Item.h"
#include <vector>
#include <algorithm>

class Knapsack {
public:
    int width;
    int height;
    int maxWeight;
    float x;
    float y;
    std::vector<std::vector<bool>> occupied;
    std::vector<Item*> placedItems;
    int currentWeight;
    int currentValue;
    int fixedItemId;  // ID фиксированного предмета

    Knapsack(int w, int h, int maxWt, float posX = 50, float posY = 50)
        : width(w), height(h), maxWeight(maxWt), x(posX), y(posY),
          currentWeight(0), currentValue(0), fixedItemId(-1) {  // инициализация
        occupied.resize(height, std::vector<bool>(width, false));
    }

    bool canPlace(const Item& item, int itemX, int itemY) const {
        if (itemX < 0 || itemY < 0) return false;
        if (itemX + item.width > width) return false;
        if (itemY + item.height > height) return false;
        for (int dy = 0; dy < item.height; dy++) {
            for (int dx = 0; dx < item.width; dx++) {
                if (occupied[itemY + dy][itemX + dx]) return false;
            }
        }
        return true;
    }

    bool placeItem(Item& item) {
        if (!canPlace(item, item.x, item.y)) return false;
        for (int dy = 0; dy < item.height; dy++) {
            for (int dx = 0; dx < item.width; dx++) {
                occupied[item.y + dy][item.x + dx] = true;
            }
        }
        item.placed = true;
        placedItems.push_back(&item);
        currentWeight += item.weight;
        currentValue += item.value;
        return true;
    }

    void removeItem(Item& item) {
        if (!item.placed) return;
        for (int dy = 0; dy < item.height; dy++) {
            for (int dx = 0; dx < item.width; dx++) {
                occupied[item.y + dy][item.x + dx] = false;
            }
        }
        item.placed = false;
        auto it = std::find(placedItems.begin(), placedItems.end(), &item);
        if (it != placedItems.end()) {
            placedItems.erase(it);
        }
        currentWeight -= item.weight;
        currentValue -= item.value;
    }

    double getFillPercentage() const {
        if (width * height == 0) return 0;
        int filledCells = 0;
        for (const auto& item : placedItems) {
            filledCells += item->width * item->height;
        }
        return (double)filledCells * 100.0 / (width * height);
    }

    void clear() {
        placedItems.clear();
        currentWeight = 0;
        currentValue = 0;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                occupied[y][x] = false;
            }
        }
    }

    // методы для управления фиксированным предметом
    void setFixedItem(int itemId) {
        fixedItemId = itemId;
    }

    int getFixedItemId() const {
        return fixedItemId;
    }

    void clearFixedItem() {
        fixedItemId = -1;
    }

    bool hasFixedItem() const {
        return fixedItemId != -1;
    }
};

#endif