#ifndef VISUALIZER_H
#define VISUALIZER_H

#include "raylib.h"
#include "Knapsack.h"
#include "Item.h"
#include <vector>
#include <string>

// Visualization class
class Visualizer {
private:
    int selectedItem;
    Vector2 dragOffset;
    bool isDragging;

public:
    Visualizer() : selectedItem(-1), isDragging(false) {}

    // Handle input
    void handleInput(std::vector<Item>& items, Knapsack& knapsack) {
        Vector2 mousePos = GetMousePosition();

        // Start dragging
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            selectedItem = -1;
            for (int i = items.size() - 1; i >= 0; i--) {
                if (items[i].isMouseOver(mousePos) && !items[i].placed) {
                    selectedItem = i;
                    isDragging = true;
                    dragOffset = items[i].getDragOffset(mousePos);
                    break;
                }
            }
        }

        // Dragging
        if (isDragging && selectedItem >= 0) {
            items[selectedItem].setPosition(
                mousePos.x - dragOffset.x,
                mousePos.y - dragOffset.y
            );
        }

        // Release
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && isDragging) {
            if (selectedItem >= 0) {
                Item& item = items[selectedItem];
                if (knapsack.canPlaceAtCurrentPos(item)) {
                    knapsack.placeItem(item);
                } else {
                    item.returnToOriginal();
                }
            }
            isDragging = false;
            selectedItem = -1;
        }
    }

    // Draw knapsack
    void drawKnapsack(const Knapsack& knapsack) {
        Rectangle rect = knapsack.getRect();

        // Background
        DrawRectangleRec(rect, Fade(LIGHTGRAY, 0.3f));

        // Grid
        const int gridSize = 20;
        for (int x = 0; x <= knapsack.width; x += gridSize) {
            DrawLine(rect.x + x, rect.y,
                    rect.x + x, rect.y + knapsack.height,
                    Fade(GRAY, 0.2f));
        }

        for (int y = 0; y <= knapsack.height; y += gridSize) {
            DrawLine(rect.x, rect.y + y,
                    rect.x + knapsack.width, rect.y + y,
                    Fade(GRAY, 0.2f));
        }

        // Border
        DrawRectangleLinesEx(rect, 3, BLACK);

        // Title
        DrawText("BACKPACK", rect.x + 10, rect.y + 10, 20, DARKGRAY);

        // Dimensions
        const char* sizeText = TextFormat("%dx%d", knapsack.width, knapsack.height);
        DrawText(sizeText, rect.x + 10, rect.y + 35, 16, DARKGRAY);
    }

    // Draw items
    void drawItems(const std::vector<Item>& items) {
        for (int i = 0; i < items.size(); i++) {
            bool isSelected = (i == selectedItem);
            items[i].draw(isSelected, isDragging);
        }
    }

    // Draw UI panel
    void drawUI(const Knapsack& knapsack, const std::vector<Item>& items, int screenWidth) {
        int uiX = screenWidth - 280;
        int uiY = 50;

        // Statistics panel
        DrawRectangle(uiX - 10, uiY - 10, 280, 500, Fade(WHITE, 0.95f));
        DrawRectangleLinesEx(Rectangle{(float)uiX - 10, (float)uiY - 10, 280, 500}, 2, BLACK);

        // Title
        DrawText("STATISTICS", uiX + 40, uiY, 24, BLACK);
        uiY += 40;
        DrawLine(uiX, uiY, uiX + 260, uiY, GRAY);
        uiY += 15;

        // Backpack size
        DrawText(TextFormat("Size: %d x %d", knapsack.width, knapsack.height),
                uiX, uiY, 18, DARKGRAY);
        uiY += 30;

        // Weight
        int currentWeight = knapsack.currentWeight;
        int maxWeight = knapsack.maxWeight;
        DrawText(TextFormat("Weight: %d / %d kg", currentWeight, maxWeight),
                uiX, uiY, 18, DARKGRAY);
        uiY += 25;

        // Weight progress bar
        float weightProgress = (float)currentWeight / maxWeight;
        Color barColor = weightProgress > 0.9f ? RED :
                        weightProgress > 0.7f ? ORANGE : GREEN;
        DrawRectangle(uiX, uiY, 220 * weightProgress, 24, barColor);
        DrawRectangleLinesEx(Rectangle{(float)uiX, (float)uiY, 220, 24}, 2, BLACK);
        DrawText(TextFormat("%.0f%%", weightProgress * 100), uiX + 80, uiY + 3, 18, WHITE);
        uiY += 35;

        // Value
        DrawText(TextFormat("Value: %d", knapsack.currentValue),
                uiX, uiY, 18, DARKGRAY);
        uiY += 30;

        // Item count
        int placedCount = knapsack.placedItems.size();
        DrawText(TextFormat("Items: %d / %d", placedCount, (int)items.size()),
                uiX, uiY, 18, DARKGRAY);
        uiY += 30;

        // Fill percentage
        float fillPercent = knapsack.getFillPercentage();
        DrawText(TextFormat("Fill: %.1f%%", fillPercent),
                uiX, uiY, 18, DARKGRAY);
        uiY += 40;

        DrawLine(uiX, uiY, uiX + 260, uiY, GRAY);
        uiY += 20;

        // Instructions
        DrawText("Drag items", uiX + 5, uiY, 16, DARKGRAY);
        uiY += 22;
        DrawText("into backpack", uiX + 20, uiY, 16, DARKGRAY);
    }

    // Draw button
    bool drawButton(Rectangle rect, const char* text, Color color) {
        Vector2 mousePos = GetMousePosition();
        bool hovered = CheckCollisionPointRec(mousePos, rect);
        bool clicked = hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        Color btnColor = hovered ? Fade(color, 0.8f) : Fade(color, 0.6f);
        DrawRectangleRec(rect, btnColor);
        DrawRectangleLinesEx(rect, 2, BLACK);

        int textWidth = MeasureText(text, 20);
        DrawText(text,
                rect.x + (rect.width - textWidth) / 2,
                rect.y + 10,
                20, WHITE);

        return clicked;
    }
};

#endif // VISUALIZER_H
