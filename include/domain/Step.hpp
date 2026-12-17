#pragma once

#include "domain/StickFigure.hpp"
#include <string>

class Step {
public:
    Step(int stepNumber, std::string description = "");

    int getStepNumber() const;
    const std::string& getDescription() const;
    void setDescription(const std::string& description);

    StickFigure& getPose();
    const StickFigure& getPose() const;

private:
    int m_stepNumber;
    std::string m_description;
    StickFigure m_pose;
};
