#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>

#include "data_structures/AVLTree.h"
#include "data_structures/TreeDictionary.h"
#include "knapsack/Item.h"
#include "knapsack/Knapsack.h"
#include "knapsack/KnapsackSolver.h"

Knapsack* g_knapsack = nullptr;
std::vector<Item>* g_items = nullptr;

std::vector<Item> loadItemsFromFile(const std::string& filename) {
    std::vector<Item> items;
    std::ifstream file(filename);
    if (!file.is_open()) {
        return items;
    }
    
    int count;
    file >> count;
    for (int i = 0; i < count; i++) {
        int w, h, wt, val;
        std::string name;
        file >> w >> h >> wt >> val;
        std::getline(file, name);
        if (!name.empty() && name[0] == ' ') name = name.substr(1);
        if (name.empty()) name = "Item_" + std::to_string(i);
        items.emplace_back(i, w, h, wt, val, name);
    }
    
    return items;
}

std::string buildJsonStatus() {
    if (!g_knapsack) return "{}";
    std::ostringstream oss;
    oss << "{"
        << "\"width\":" << g_knapsack->width << ","
        << "\"height\":" << g_knapsack->height << ","
        << "\"maxWeight\":" << g_knapsack->maxWeight << ","
        << "\"currentWeight\":" << g_knapsack->currentWeight << ","
        << "\"currentValue\":" << g_knapsack->currentValue << ","
        << "\"itemsPlaced\":" << g_knapsack->placedItems.size() << ","
        << "\"fixedItemId\":" << g_knapsack->getFixedItemId() << ","
        << "\"fillPercentage\":" << g_knapsack->getFillPercentage()
        << "}";
    return oss.str();
}

std::string buildJsonItems() {
    if (!g_items) return "[]";
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < g_items->size(); ++i) {
        const auto& it = (*g_items)[i];
        oss << "{"
            << "\"id\":" << it.id << ","
            << "\"name\":\"" << it.name << "\","
            << "\"width\":" << it.width << ","
            << "\"height\":" << it.height << ","
            << "\"weight\":" << it.weight << ","
            << "\"value\":" << it.value << ","
            << "\"placed\":" << (it.placed ? "true" : "false") << ","
            << "\"x\":" << it.x << ","
            << "\"y\":" << it.y
            << "}";
        if (i < g_items->size() - 1) oss << ",";
    }
    oss << "]";
    return oss.str();
}

std::string getHtml() {
    return ""
    "<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>"
    "<title>2D Knapsack</title><style>"
    "body{font-family:Arial,sans-serif;margin:0;padding:20px;background:#f5f5f5}"
    ".container{max-width:1200px;margin:0 auto;background:white;padding:20px;border-radius:8px;box-shadow:0 2px 10px rgba(0,0,0,0.1)}"
    "h1{color:#333;text-align:center}h2{color:#666;margin-top:20px}"
    ".stats{display:grid;grid-template-columns:repeat(4,1fr);gap:15px;margin:20px 0}"
    ".stat-box{background:#e3f2fd;padding:15px;border-radius:6px;text-align:center}"
    ".stat-label{font-size:12px;color:#666;margin-bottom:5px}"
    ".stat-value{font-size:24px;font-weight:bold;color:#1976d2}"
    ".controls{display:flex;gap:10px;margin:20px 0;flex-wrap:wrap}"
    ".btn{padding:10px 20px;border:none;border-radius:4px;font-size:14px;font-weight:bold;cursor:pointer;transition:all 0.3s}"
    ".btn-solve{background:#4CAF50;color:white}.btn-solve:hover{background:#45a049}"
    ".btn-clear{background:#f44336;color:white}.btn-clear:hover{background:#da190b}"
    ".fixed-panel{background:#fff3cd;border:2px solid #ffc107;padding:15px;border-radius:6px;margin:15px 0}"
    ".fixed-label{font-weight:bold;display:block;margin-bottom:10px}"
    ".fixed-select{width:100%;padding:10px;font-size:14px;border:1px solid #ddd;border-radius:4px}"
    ".fixed-info{margin-top:10px;font-size:13px;color:#666;padding:10px;background:rgba(255,255,255,0.7);border-radius:4px}"
    ".canvas-container{border:2px solid #ccc;background:#f9f9f9;margin:20px 0;border-radius:4px;overflow-x:auto}"
    ".canvas{display:block;margin:0 auto;background:white}"
    ".items-list{margin-top:20px;display:grid;grid-template-columns:repeat(auto-fill,minmax(200px,1fr));gap:10px}"
    ".item-box{background:#f0f0f0;padding:10px;border-radius:4px;border-left:4px solid #1976d2}"
    ".item-name{font-weight:bold}.item-props{font-size:12px;color:#666;margin-top:5px}"
    "</style></head><body>"
    "<div class='container'><h1>📦 2D Knapsack Solver</h1>"
    "<div class='stats'>"
    "<div class='stat-box'><div class='stat-label'>Weight</div><div class='stat-value' id='weight'>0/150</div></div>"
    "<div class='stat-box'><div class='stat-label'>Value</div><div class='stat-value' id='value'>$0</div></div>"
    "<div class='stat-box'><div class='stat-label'>Items Placed</div><div class='stat-value' id='itemsCount'>0/0</div></div>"
    "<div class='stat-box'><div class='stat-label'>Fill %</div><div class='stat-value' id='fillPercent'>0%</div></div>"
    "</div>"
    "<div class='controls'>"
    "<button class='btn btn-solve' onclick='solveKnapsack()'>🎯 Solve</button>"
    "<button class='btn btn-clear' onclick='clearKnapsack()'>🗑️ Clear</button>"
    "</div>"
    "<div class='fixed-panel'>"
    "<label class='fixed-label'>📌 Fix Item in Knapsack (stays during solve):</label>"
    "<select id='fixedItemSelect' onchange='setFixedItem(this.value)' class='fixed-select'>"
    "<option value='-1'>--- None (Normal Mode) ---</option>"
    "</select>"
    "<div id='fixedItemInfo' class='fixed-info'>Mode: Normal (no fixed item)</div>"
    "</div>"
    "<h2>Knapsack Canvas (1000x500)</h2>"
    "<div class='canvas-container'>"
    "<svg id='knapsackCanvas' class='canvas' width='1000' height='500' style='border:1px solid #ddd'>"
    "<rect x='0' y='0' width='1000' height='500' fill='#fafafa' stroke='#333' stroke-width='2'/>"
    "</svg></div>"
    "<h2>📋 Items List</h2>"
    "<div class='items-list' id='itemsList'></div>"
    "</div>"
    "<script>"
    "let currentItems=[];let fixedItemId=-1;"
    "function drawCanvas(){const canvas=document.getElementById('knapsackCanvas');while(canvas.children.length>1)canvas.removeChild(canvas.lastChild);"
    "const colors=['#FF6B6B','#4ECDC4','#45B7D1','#FFA07A','#98D8C8','#F7DC6F','#BB8FCE','#85C1E2'];const placedItems=currentItems.filter(i=>i.placed);"
    "placedItems.sort((a,b)=>{if(a.id===fixedItemId)return 1;if(b.id===fixedItemId)return -1;return 0;});"
    "placedItems.forEach((item,idx)=>{const g=document.createElementNS('http://www.w3.org/2000/svg','g');g.id='item_'+item.id;"
    "const isFixed=(item.id===fixedItemId);"
    "const rect=document.createElementNS('http://www.w3.org/2000/svg','rect');rect.setAttribute('x',item.x);rect.setAttribute('y',item.y);"
    "rect.setAttribute('width',item.width);rect.setAttribute('height',item.height);rect.setAttribute('fill',colors[idx%colors.length]);"
    "rect.setAttribute('stroke',isFixed?'#FFD700':'#333');rect.setAttribute('stroke-width',isFixed?'4':'2');rect.setAttribute('opacity','0.8');"
    "g.appendChild(rect);"
    "const text=document.createElementNS('http://www.w3.org/2000/svg','text');text.setAttribute('x',item.x+item.width/2);"
    "text.setAttribute('y',item.y+item.height/2+5);text.setAttribute('text-anchor','middle');text.setAttribute('font-size',isFixed?'14':'12');"
    "text.setAttribute('font-weight','bold');text.setAttribute('fill','#000');text.textContent=item.name+(isFixed?' 📌':'');g.appendChild(text);"
    "if(isFixed){const label=document.createElementNS('http://www.w3.org/2000/svg','text');label.setAttribute('x',item.x+item.width/2);"
    "label.setAttribute('y',item.y-5);label.setAttribute('text-anchor','middle');label.setAttribute('font-size','10');"
    "label.setAttribute('fill','#FFD700');label.setAttribute('font-weight','bold');label.textContent='FIXED';g.appendChild(label);}"
    "canvas.appendChild(g);});}"
    "function loadItems(){fetch('/i').then(r=>r.json()).then(items=>{currentItems=items;const select=document.getElementById('fixedItemSelect');"
    "const itemsList=document.getElementById('itemsList');items.forEach(item=>{const opt=document.createElement('option');opt.value=item.id;"
    "opt.textContent=item.name+' ('+item.weight+'kg, $'+item.value+')';select.appendChild(opt);"
    "const box=document.createElement('div');box.className='item-box';box.innerHTML='<div class=\"item-name\">'+item.name+'</div><div class=\"item-props\">W: '+item.weight+'kg | V: $'+item.value+' | Size: '+item.width+'x'+item.height+'</div>';"
    "itemsList.appendChild(box);});drawCanvas();});}"
    "function setFixedItem(itemId){const id=parseInt(itemId);fixedItemId=id;const infoDiv=document.getElementById('fixedItemInfo');"
    "if(id===-1){infoDiv.textContent='✓ Mode: Normal (no fixed item)';fetch('/api/clearFixed',{method:'POST'}).then(r=>r.json()).then(data=>{drawCanvas();});return;}"
    "const item=currentItems.find(i=>i.id===id);if(item){infoDiv.textContent='✓ Fixed: '+item.name+' ('+item.weight+'kg, $'+item.value+') - Will always be included';"
    "fetch('/api/fixItem',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({id:id})}).then(r=>r.json()).then(data=>{drawCanvas();});}}"
    "function solveKnapsack(){fetch('/solve',{method:'POST'}).then(r=>r.json()).then(data=>{updateUI();})}"
    "function clearKnapsack(){fetch('/clear',{method:'POST'}).then(r=>r.json()).then(()=>{updateUI();})}"
    "function updateUI(){fetch('/s').then(r=>r.json()).then(status=>{document.getElementById('weight').textContent=status.currentWeight+'/'+status.maxWeight;"
    "document.getElementById('value').textContent='$'+status.currentValue;document.getElementById('itemsCount').textContent=status.itemsPlaced+'/'+currentItems.length;"
    "document.getElementById('fillPercent').textContent=status.fillPercentage.toFixed(1)+'%';});"
    "fetch('/i').then(r=>r.json()).then(items=>{currentItems=items;drawCanvas();});}"
    "document.addEventListener('DOMContentLoaded',()=>{loadItems();updateUI();setInterval(updateUI,1000);});"
    "</script></body></html>"
    "";
}

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#define SOCK_CLOSE closesocket
typedef int socklen_t;
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#define SOCKET int
#define SOCK_CLOSE close
#define INVALID_SOCKET -1
#endif

int main() {
    try {
        std::cout << "\n=== 2D Knapsack Web Server ===" << std::endl;
        
        Knapsack knapsack(1000, 500, 150);
        std::vector<Item> items = loadItemsFromFile("data/items_large.txt");
        
        if (items.empty()) {
            std::cout << "Creating test items..." << std::endl;
            items = {
                Item(0, 80, 60, 15, 50, "Tent"),
                Item(1, 100, 80, 25, 80, "Laptop"),
                Item(2, 60, 60, 10, 40, "Thermos"),
                Item(3, 120, 40, 20, 60, "Yoga"),
                Item(4, 70, 90, 18, 55, "Sleeping")
            };
        }
        
        g_knapsack = &knapsack;
        g_items = &items;
        
#ifdef _WIN32
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
        
        SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (sock == INVALID_SOCKET) {
            std::cerr << "Socket error" << std::endl;
            return 1;
        }
        
        struct sockaddr_in addr;
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        addr.sin_port = htons(8080);
        
        int reuse = 1;
        setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));
        
        if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
            std::cerr << "Port 8080 in use" << std::endl;
            SOCK_CLOSE(sock);
            return 1;
        }
        
        listen(sock, SOMAXCONN);
        std::cout << "Open: http://localhost:8080" << std::endl;
        std::cout << "Items: " << items.size() << std::endl;
        std::cout << "Press Ctrl+C to stop\n" << std::endl;
        
        while (true) {
            struct sockaddr_in client_addr;
            socklen_t addr_len = sizeof(client_addr);
            SOCKET client = accept(sock, (struct sockaddr*)&client_addr, &addr_len);
            if (client == INVALID_SOCKET) continue;
            
            char buffer[4096] = {0};
            recv(client, buffer, sizeof(buffer) - 1, 0);
            std::string request(buffer);
            
            std::string response;
            std::string body;
            
            if (request.find("GET / ") != std::string::npos) {
                body = getHtml();
                response = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: " +
                    std::to_string(body.size()) + "\r\nConnection: close\r\n\r\n" + body;
            }
            
            else if (request.find("GET /s ") != std::string::npos) {
                body = buildJsonStatus();
                response = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: " +
                    std::to_string(body.size()) + "\r\nConnection: close\r\n\r\n" + body;
            }
            
            else if (request.find("GET /i ") != std::string::npos) {
                body = buildJsonItems();
                response = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: " +
                    std::to_string(body.size()) + "\r\nConnection: close\r\n\r\n" + body;
            }
            
            else if (request.find("POST /api/fixItem") != std::string::npos) {
                std::cout << "[API] POST /api/fixItem called" << std::endl;
                size_t jsonStart = request.find("{");
                if (jsonStart != std::string::npos) {
                    std::string jsonBody = request.substr(jsonStart);
                    size_t jsonEnd = jsonBody.find("}");
                    jsonBody = jsonBody.substr(0, jsonEnd + 1);
                    std::cout << "[API] JSON body: " << jsonBody << std::endl;
                    size_t idPos = jsonBody.find("\"id\":");
                    if (idPos != std::string::npos) {
                        try {
                            int itemId = std::stoi(jsonBody.substr(idPos + 5));
                            std::cout << "[API] Extracted itemId: " << itemId << std::endl;
                            knapsack.setFixedItem(itemId);
                            std::cout << "[API] ✓ Fixed item set to ID: " << itemId << std::endl;
                            std::cout << "[API] Verification - getFixedItemId() returns: " << knapsack.getFixedItemId() << std::endl;
                        } catch (const std::exception& e) {
                            std::cout << "[API] ERROR parsing: " << e.what() << std::endl;
                        }
                    }
                }
                body = "{\"ok\":true}";
                response = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: " +
                    std::to_string(body.size()) + "\r\nConnection: close\r\n\r\n" + body;
            }
            
            // ✅ ДОБАВЛЕН ОБРАБОТЧИК /api/clearFixed
            else if (request.find("POST /api/clearFixed") != std::string::npos) {
                std::cout << "[API] POST /api/clearFixed called" << std::endl;
                knapsack.clearFixedItem();
                std::cout << "[API] ✓ Fixed item cleared (now ID: " << knapsack.getFixedItemId() << ")" << std::endl;
                body = "{\"ok\":true}";
                response = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: " +
                    std::to_string(body.size()) + "\r\nConnection: close\r\n\r\n" + body;
            }
            
            else if (request.find("POST /solve") != std::string::npos) {
                std::cout << "SOLVE called" << std::endl;
                knapsack.clear();
                for (auto& it : items) it.placed = false;
                KnapsackSolver solver(&knapsack, &items);
                solver.solve();
                std::cout << " Result: " << knapsack.placedItems.size() << " items, weight: " << knapsack.currentWeight << ", value: " << knapsack.currentValue << ", fixed: " << knapsack.getFixedItemId() << std::endl;
                body = "{\"ok\":true,\"items\":" + std::to_string(knapsack.placedItems.size()) + "}";
                response = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: " +
                    std::to_string(body.size()) + "\r\nConnection: close\r\n\r\n" + body;
            }
            
            else if (request.find("POST /clear") != std::string::npos) {
                std::cout << "CLEAR called" << std::endl;
                knapsack.clear();
                for (auto& it : items) it.placed = false;
                body = "{\"ok\":true}";
                response = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: " +
                    std::to_string(body.size()) + "\r\nConnection: close\r\n\r\n" + body;
            }
            
            else {
                response = "HTTP/1.1 404 Not Found\r\nConnection: close\r\nContent-Length: 0\r\n\r\n";
            }
            
            send(client, response.c_str(), response.size(), 0);
            SOCK_CLOSE(client);
        }
        
        SOCK_CLOSE(sock);
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
