#include "storage/RouteStorage.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

bool RouteStorage::saveToFile(const Route& route, const std::string& filePath) {
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    file << "ROUTE\n";
    file << route.getName() << "\n";
    file << route.getGrade() << "\n";
    file << route.getImagePath() << "\n";
    file << static_cast<int>(route.getStatus()) << "\n";

    file << "HOLDS " << route.getHolds().size() << "\n";
    for (const auto& hold : route.getHolds()) {
        file << hold.getX() << " "
             << hold.getY() << " "
             << static_cast<int>(hold.getType()) << "\n";
    }

    file << "STEPS " << route.getSteps().size() << "\n";
    for (const auto& step : route.getSteps()) {
        file << step.getStepNumber() << "\n";
        file << step.getDescription() << "\n";
        const auto& pose = step.getPose();
        for (size_t i = 0; i < static_cast<size_t>(JointType::Count); ++i) {
            auto joint = pose.getJoint(static_cast<JointType>(i));
            file << joint.x << " " << joint.y << "\n";
        }
    }

    return true;
}

Route RouteStorage::loadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Nie mozna otworzyc pliku: " + filePath);
    }

    std::string header;
    std::getline(file, header);
    if (header != "ROUTE") {
        throw std::runtime_error("Nieprawidlowy format pliku trasy");
    }

    std::string name, grade, imagePath;
    int statusInt = 0;

    std::getline(file, name);
    std::getline(file, grade);
    std::getline(file, imagePath);
    file >> statusInt;

    Route route(name, grade, imagePath);
    route.setStatus(static_cast<RouteStatus>(statusInt));

    std::string section;
    size_t holdCount = 0;
    file >> section >> holdCount;
    for (size_t i = 0; i < holdCount; ++i) {
        float x = 0.0f, y = 0.0f;
        int typeInt = 0;
        file >> x >> y >> typeInt;
        route.addHold(x, y, static_cast<HoldType>(typeInt));
    }

    size_t stepCount = 0;
    file >> section >> stepCount;
    for (size_t i = 0; i < stepCount; ++i) {
        int stepNumber = 0;
        file >> stepNumber;
        file.ignore();

        std::string description;
        std::getline(file, description);

        Step step(stepNumber, description);
        for (size_t j = 0; j < static_cast<size_t>(JointType::Count); ++j) {
            float jx = 0.0f, jy = 0.0f;
            file >> jx >> jy;
            step.getPose().setJoint(static_cast<JointType>(j), jx, jy);
        }
        route.addStep(step);
    }

    return route;
}
