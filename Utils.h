#pragma once
#include <string>
#include <cctype>
#include <cstdio>
#include <cstdint>
#include <ctime>
#include "DynamicArray.h"

namespace util {

inline std::string toLower(std::string s) {
    for (char& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

inline bool containsNoCase(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) return true;
    return toLower(text).find(toLower(pattern)) != std::string::npos;
}

inline bool isValidDate(const std::string& d) {          
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    const int digits[] = {0, 1, 2, 3, 5, 6, 8, 9};
    for (int i : digits) if (!std::isdigit((unsigned char)d[i])) return false;
    int y = std::stoi(d.substr(0, 4));
    int m = std::stoi(d.substr(5, 2));
    int day = std::stoi(d.substr(8, 2));
    if (m < 1 || m > 12 || day < 1) return false;
    static const int dm[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    return day <= dm[m - 1] + ((m == 2 && leap) ? 1 : 0);
}
inline std::string todayDate() {
    std::time_t t = std::time(nullptr);
    char buf[16];
    std::strftime(buf, sizeof buf, "%Y-%m-%d", std::localtime(&t));
    return buf;
}

inline std::string nowStamp() {
    std::time_t t = std::time(nullptr);
    char buf[24];
    std::strftime(buf, sizeof buf, "%Y-%m-%d %H:%M", std::localtime(&t));
    return buf;
}

inline std::string monthOf(const std::string& date) { return date.substr(0, 7); }  

inline std::string hashPassword(const std::string& p) { 
    uint64_t h = 5381;
    for (char c : p) h = h * 33 + (unsigned char)c;
    char buf[32];
    std::snprintf(buf, sizeof buf, "%llx", (unsigned long long)h);
    return buf;
}

inline std::string sanitize(std::string s) {            
    for (char& c : s) {
        if (c == '|') c = '/';
        if (c == '\n' || c == '\r') c = ' ';
    }
    return s;
}

inline std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)s[a])) ++a;
    while (b > a && std::isspace((unsigned char)s[b - 1])) --b;
    return s.substr(a, b - a);
}

inline DynamicArray<std::string> split(const std::string& s, char delim) {
    DynamicArray<std::string> parts;
    std::string cur;
    for (char c : s) {
        if (c == delim) { parts.push(cur); cur.clear(); }
        else cur += c;
    }
    parts.push(cur);
    return parts;
}

inline std::string money(double v) {
    char b[32];
    std::snprintf(b, sizeof b, "%.2f", v);
    return b;
}

}  // namespace util
