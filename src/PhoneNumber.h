#pragma once
#include <string>

enum class PhoneType { Work, Home, Service };

struct PhoneNumber {
    PhoneType type;
    std::string number;
};

inline std::string phoneTypeToString(PhoneType t) {
    switch (t) {
        case PhoneType::Work:    return "work";
        case PhoneType::Home:    return "home";
        case PhoneType::Service: return "service";
    }
    return "work";
}

inline PhoneType phoneTypeFromString(const std::string& s) {
    if (s == "home") return PhoneType::Home;
    if (s == "service") return PhoneType::Service;
    return PhoneType::Work;
}