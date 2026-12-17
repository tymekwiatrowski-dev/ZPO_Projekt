#pragma once

#include "domain/Route.hpp"
#include <string>

class RouteStorage {
public:
    static bool saveToFile(const Route& route, const std::string& filePath);
    static Route loadFromFile(const std::string& filePath);
};
