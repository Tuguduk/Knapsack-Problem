#ifndef KNAPSACKSOLVER_H
#define KNAPSACKSOLVER_H

#include "Knapsack.h"
#include "Item.h"
#include "TreeDictionary.h"
#include <vector>
#include <sstream>

#include <algorithm>
#include <iostream>

struct State {
    std::vector<int> itemIds;
    int totalValue;
    int totalWeight;
    State() : totalValue(0), totalWeight(0) {}
};

class KnapsackSolver {
private:
    Knapsack* knapsack;
    std::vector<Item>* items;
    State bestState;
    long long nodesVisited;
    TreeDictionary<std::string, int> cache;
    int fixedItemId;
    int fixedItemWeight;

    int dpRec(int itemIdx, int remainingWeight) {
        nodesVisited++;
        
        if (itemIdx >= (int)items->size() || remainingWeight <= 0) {
            return 0;
        }

        Item& item = (*items)[itemIdx];

        // пропускаем фиксированный предмет!
        if (item.id == fixedItemId) {
            std::cout << "  [DP] Skipping fixed item: " << item.name << " (already placed)" << std::endl;
            return dpRec(itemIdx + 1, remainingWeight);
        }

        std::ostringstream oss;
        oss << itemIdx << "," << remainingWeight;
        std::string key = oss.str();

        if (cache.containsKey(key)) {
            return cache.get(key);
        }

        int notTake = dpRec(itemIdx + 1, remainingWeight);
        int take = 0;

        if (item.weight <= remainingWeight) {
            take = item.value + dpRec(itemIdx + 1, remainingWeight - item.weight);
        }

        int result = std::max(notTake, take);
        cache.add(key, result);
        return result;
    }

    void reconstructSolution(int itemIdx, int remainingWeight, std::vector<int>& chosenItems) {
        if (itemIdx >= (int)items->size() || remainingWeight <= 0) {
            return;
        }

        Item& item = (*items)[itemIdx];

        // Пропускаем фиксированный предмет при восстановлении
        if (item.id == fixedItemId) {
            reconstructSolution(itemIdx + 1, remainingWeight, chosenItems);
            return;
        }

        std::ostringstream oss;
        oss << itemIdx + 1 << "," << remainingWeight;
        std::string keyNext = oss.str();
        int valueWithout = cache.containsKey(keyNext) ? cache.get(keyNext) : 0;

        int valueWith = 0;
        if (item.weight <= remainingWeight) {
            std::ostringstream oss2;
            oss2 << itemIdx + 1 << "," << (remainingWeight - item.weight);
            std::string keyWithItem = oss2.str();
            int nextValue = cache.containsKey(keyWithItem) ? cache.get(keyWithItem) : 0;
            valueWith = item.value + nextValue;
        }

        if (valueWith > valueWithout && item.weight <= remainingWeight) {
            chosenItems.push_back(itemIdx);
            reconstructSolution(itemIdx + 1, remainingWeight - item.weight, chosenItems);
        } else {
            reconstructSolution(itemIdx + 1, remainingWeight, chosenItems);
        }
    }

    bool tryPlaceItem(Item& item) {
        for (int y = 0; y <= knapsack->height - item.height; y += 5) {
            for (int x = 0; x <= knapsack->width - item.width; x += 5) {
                if (knapsack->canPlace(item, x, y)) {
                    item.x = x;
                    item.y = y;
                    if (knapsack->placeItem(item)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

public:
    KnapsackSolver(Knapsack* k, std::vector<Item>* it)
        : knapsack(k), items(it), nodesVisited(0), fixedItemId(-1), fixedItemWeight(0) {}

    // правильная логика в solve()
    State solve() {
        nodesVisited = 0;
        bestState = State();
        cache.clear();

        fixedItemId = knapsack->getFixedItemId();
        fixedItemWeight = 0;
        int fixedItemIdx = -1;

        std::cout << "[SOLVE] Starting knapsack solver" << std::endl;
        std::cout << "[SOLVE] Fixed item ID: " << fixedItemId << std::endl;

        // обработка фиксированного предмета
        if (fixedItemId != -1) {
            std::cout << "[SOLVE] Processing fixed item..." << std::endl;
            
            for (int i = 0; i < (int)items->size(); i++) {
                if ((*items)[i].id == fixedItemId) {
                    fixedItemIdx = i;
                    fixedItemWeight = (*items)[i].weight;
                    
                    std::cout << "[SOLVE] Found fixed item: " << (*items)[i].name 
                              << " (weight: " << fixedItemWeight << "kg)" << std::endl;
                    
                    if (fixedItemWeight > knapsack->maxWeight) {
                        std::cout << "[ERROR] Fixed item too heavy!" << std::endl;
                        fixedItemId = -1;
                        fixedItemWeight = 0;
                        break;
                    }
                    
                    if (tryPlaceItem((*items)[i])) {
                        bestState.itemIds.push_back((*items)[i].id);
                        bestState.totalWeight += (*items)[i].weight;
                        bestState.totalValue += (*items)[i].value;
                        std::cout << "[SOLVE] ✓ Fixed item placed successfully" << std::endl;
                    } else {
                        std::cout << "[ERROR] Could not place fixed item!" << std::endl;
                    }
                    break;
                }
            }
        }

        //DP с оставшимся весом
        int remainingWeight = knapsack->maxWeight - fixedItemWeight;
        std::cout << "[SOLVE] Remaining weight for DP: " << remainingWeight << "kg" << std::endl;
        
        int maxValue = dpRec(0, remainingWeight);
        std::cout << "[SOLVE] DP calculated max value: " << maxValue << std::endl;

        // восстановление решения
        std::vector<int> chosenItemIndices;
        reconstructSolution(0, remainingWeight, chosenItemIndices);
        std::cout << "[SOLVE] Reconstructed " << chosenItemIndices.size() << " additional items" << std::endl;

        // размещение дополнительных предметов
        for (int idx : chosenItemIndices) {
            Item& item = (*items)[idx];
            if (tryPlaceItem(item)) {
                bestState.itemIds.push_back(item.id);
                bestState.totalValue += item.value;
                bestState.totalWeight += item.weight;
                std::cout << "[SOLVE]   + Placed: " << item.name << std::endl;
            }
        }

        std::cout << "[SOLVE] Final result: " << bestState.itemIds.size() << " items, "
                  << "weight: " << bestState.totalWeight << "kg, "
                  << "value: $" << bestState.totalValue << std::endl;

        return bestState;
    }

    void applySolution(const State& solution) {
        // предметы уже размещены в solve()
    }

    long long getNodesVisited() const {
        return nodesVisited;
    }
};

#endif