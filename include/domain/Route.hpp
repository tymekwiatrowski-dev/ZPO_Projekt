#pragma once

#include "domain/Hold.hpp"
#include "domain/Step.hpp"
#include <string>
#include <vector>

enum class RouteStatus {
    Project,
    Flash,
    Redpoint
};

class Route {
public:
    Route(std::string name, std::string grade, std::string imagePath);

    const std::string& getName() const;
    const std::string& getGrade() const;
    const std::string& getImagePath() const;
    RouteStatus getStatus() const;

    void setName(const std::string& name);
    void setGrade(const std::string& grade);
    void setStatus(RouteStatus status);

    void addHold(float x, float y, HoldType type);
    bool removeHoldById(int id);
    const std::vector<Hold>& getHolds() const;

    void addStep(const Step& step);
    const std::vector<Step>& getSteps() const;

private:
    std::string m_name;
    std::string m_grade;
    std::string m_imagePath;
    RouteStatus m_status;
    std::vector<Hold> m_holds;
    std::vector<Step> m_steps;
    int m_nextHoldId;
};
