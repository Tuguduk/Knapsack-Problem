#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
public:
    int id;
    int width;
    int height;
    int weight;
    int value;
    std::string name;
    int x;
    int y;
    bool placed;
    bool isFixed;  // ← ДОБАВЛЕНО: флаг фиксированного предмета

    Item() : id(0), width(0), height(0), weight(0), value(0),
             x(0), y(0), placed(false), isFixed(false) {}

    Item(int id, int w, int h, int wt, int val, std::string nm = "")
        : id(id), width(w), height(h), weight(wt), value(val), name(nm),
          x(0), y(0), placed(false), isFixed(false) {
        if (name.empty()) name = "Item_" + std::to_string(id);
    }

    double getRatio() const {
        return weight > 0 ? (double)value / weight : 0.0;
    }
};

#endif // ITEM_H