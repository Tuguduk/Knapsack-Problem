// Minimal HTTP Server Library for cpp-httplib replacement
// Simplified version for our needs
// Original: https://github.com/yhirose/cpp-httplib

#ifndef HTTPLIB_H
#define HTTPLIB_H

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <sstream>
#include <iostream>
#include <thread>
#include <mutex>
#include <memory>
#include <cstring>
#include <algorithm>

#ifdef _WIN32
    #include <winsock2.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <fcntl.h>
    #define closesocket close
    #define INVALID_SOCKET -1
    typedef int SOCKET;
#endif

namespace httplib {

typedef std::map<std::string, std::string> Headers;
typedef std::function<void(const struct Request&, struct Response&)> Handler;

struct Request {
    std::string method;
    std::string path;
    std::string version;
    Headers headers;
    std::string body;
    
    std::string get_header_value(const std::string& key) const {
        auto it = headers.find(key);
        return it != headers.end() ? it->second : "";
    }
};

struct Response {
    int status = 200;
    Headers headers;
    std::string body;
    
    void set_content(const std::string& content, const std::string& content_type) {
        body = content;
        headers["Content-Type"] = content_type;
        headers["Content-Length"] = std::to_string(content.size());
    }
};

class Server {
private:
    SOCKET listen_socket = INVALID_SOCKET;
    int port = 0;
    std::map<std::string, Handler> get_handlers;
    std::map<std::string, Handler> post_handlers;
    bool running = false;
    std::thread server_thread;
    std::mutex handler_mutex;
    
public:
    Server() {
        #ifdef _WIN32
        WSADATA wsa_data;
        WSAStartup(MAKEWORD(2, 2), &wsa_data);
        #endif
    }
    
    ~Server() {
        if (listen_socket != INVALID_SOCKET) {
            closesocket(listen_socket);
        }
        #ifdef _WIN32
        WSACleanup();
        #endif
    }
    
    void Get(const std::string& path, Handler handler) {
        std::lock_guard<std::mutex> lock(handler_mutex);
        get_handlers[path] = handler;
    }
    
    void Post(const std::string& path, Handler handler) {
        std::lock_guard<std::mutex> lock(handler_mutex);
        post_handlers[path] = handler;
    }
    
    bool listen(const char* host, int p) {
        port = p;
        
        struct sockaddr_in addr;
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = inet_addr(host);
        addr.sin_port = htons(port);
        
        listen_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (listen_socket == INVALID_SOCKET) {
            std::cerr << "Failed to create socket" << std::endl;
            return false;
        }
        
        int reuse = 1;
        setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));
        
        if (bind(listen_socket, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
            std::cerr << "Failed to bind socket" << std::endl;
            closesocket(listen_socket);
            return false;
        }
        
        if (::listen(listen_socket, SOMAXCONN) == -1) {
            std::cerr << "Failed to listen" << std::endl;
            closesocket(listen_socket);
            return false;
        }
        
        running = true;
        server_thread = std::thread(&Server::accept_connections, this);
        return true;
    }
    
    void stop() {
        running = false;
        if (listen_socket != INVALID_SOCKET) {
            closesocket(listen_socket);
            listen_socket = INVALID_SOCKET;
        }
        if (server_thread.joinable()) {
            server_thread.join();
        }
    }
    
private:
    void accept_connections() {
        while (running) {
            struct sockaddr_in client_addr;
            socklen_t addr_len = sizeof(client_addr);
            
            SOCKET client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, &addr_len);
            if (client_socket == INVALID_SOCKET) break;
            
            std::thread(&Server::handle_client, this, client_socket).detach();
        }
    }
    
    void handle_client(SOCKET client_socket) {
        char buffer[4096] = {0};
        int bytes = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        
        if (bytes > 0) {
            buffer[bytes] = '\0';
            Request req;
            Response res;
            
            if (parse_request(buffer, req)) {
                if (req.method == "GET") {
                    auto it = get_handlers.find(req.path);
                    if (it != get_handlers.end()) {
                        it->second(req, res);
                    } else {
                        res.status = 404;
                        res.set_content("Not Found", "text/plain");
                    }
                } else if (req.method == "POST") {
                    auto it = post_handlers.find(req.path);
                    if (it != post_handlers.end()) {
                        it->second(req, res);
                    } else {
                        res.status = 404;
                        res.set_content("Not Found", "text/plain");
                    }
                }
            }
            
            send_response(client_socket, res);
        }
        
        closesocket(client_socket);
    }
    
    bool parse_request(const char* buffer, Request& req) {
        std::istringstream iss(buffer);
        iss >> req.method >> req.path >> req.version;
        
        std::string line;
        while (std::getline(iss, line)) {
            if (line == "\r" || line.empty()) break;
            
            size_t pos = line.find(':');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 2);
                if (!value.empty() && value.back() == '\r') {
                    value.pop_back();
                }
                req.headers[key] = value;
            }
        }
        
        std::string content_length = req.get_header_value("Content-Length");
        if (!content_length.empty()) {
            size_t len = std::stoi(content_length);
            req.body.assign(buffer + iss.tellg(), len);
        }
        
        return true;
    }
    
    void send_response(SOCKET client_socket, const Response& res) {
        std::ostringstream response;
        response << "HTTP/1.1 " << res.status << " OK\r\n";
        
        for (const auto& header : res.headers) {
            response << header.first << ": " << header.second << "\r\n";
        }
        response << "\r\n";
        response << res.body;
        
        std::string response_str = response.str();
        send(client_socket, response_str.c_str(), response_str.size(), 0);
    }
};

} // namespace httplib

#endif // HTTPLIB_H
