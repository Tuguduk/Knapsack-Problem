#ifndef NLOHMANN_JSON_HPP
#define NLOHMANN_JSON_HPP

#include <string>
#include <map>
#include <vector>
#include <sstream>

namespace nlohmann {

class json {
public:
    enum class value_t { null, boolean, number, string, array, object };

private:
    value_t type = value_t::null;
    bool bool_val = false;
    double num_val = 0.0;
    std::string str_val;
    std::map<std::string, json> obj_val;
    std::vector<json> arr_val;

public:
    json() = default;
    json(bool b) : type(value_t::boolean), bool_val(b) {}
    json(int n) : type(value_t::number), num_val(n) {}
    json(double n) : type(value_t::number), num_val(n) {}
    json(const std::string& s) : type(value_t::string), str_val(s) {}
    json(const char* s) : type(value_t::string), str_val(s) {}
    
    static json array() {
        json j;
        j.type = value_t::array;
        return j;
    }
    
    static json object() {
        json j;
        j.type = value_t::object;
        return j;
    }
    
    json& push_back(const json& val) {
        if (type == value_t::null) type = value_t::array;
        arr_val.push_back(val);
        return *this;
    }
    
    json& operator[](const std::string& key) {
        if (type == value_t::null) type = value_t::object;
        return obj_val[key];
    }
    
    json& operator[](const char* key) {
        return this->operator[](std::string(key));
    }
    
    const json& operator[](const std::string& key) const {
        static json null_obj;
        auto it = obj_val.find(key);
        return (it != obj_val.end()) ? it->second : null_obj;
    }
    
    const json& operator[](const char* key) const {
        return this->operator[](std::string(key));
    }
    
    std::string dump() const {
        switch (type) {
            case value_t::null:
                return "null";
            case value_t::boolean:
                return bool_val ? "true" : "false";
            case value_t::number: {
                std::ostringstream oss;
                oss << num_val;
                std::string s = oss.str();
                if (s.find('.') == std::string::npos && s.find('e') == std::string::npos) {
                    return std::to_string((long long)num_val);
                }
                return s;
            }
            case value_t::string: {
                std::string result = "\"";
                for (char c : str_val) {
                    if (c == '"') result += "\\\"";
                    else if (c == '\\') result += "\\\\";
                    else if (c == '\n') result += "\\n";
                    else if (c == '\r') result += "\\r";
                    else result += c;
                }
                result += "\"";
                return result;
            }
            case value_t::array: {
                std::string result = "[";
                for (size_t i = 0; i < arr_val.size(); ++i) {
                    result += arr_val[i].dump();
                    if (i < arr_val.size() - 1) result += ",";
                }
                result += "]";
                return result;
            }
            case value_t::object: {
                std::string result = "{";
                bool first = true;
                for (const auto& p : obj_val) {
                    if (!first) result += ",";
                    result += "\"" + p.first + "\":" + p.second.dump();
                    first = false;
                }
                result += "}";
                return result;
            }
        }
        return "null";
    }
    
    size_t size() const {
        if (type == value_t::array) return arr_val.size();
        if (type == value_t::object) return obj_val.size();
        return 0;
    }
};

} // namespace nlohmann

#endif
