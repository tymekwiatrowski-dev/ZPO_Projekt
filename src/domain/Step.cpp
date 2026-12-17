#include "domain/Step.hpp"

Step::Step(int stepNumber, std::string description)
    : m_stepNumber(stepNumber), m_description(std::move(description)) {}

int Step::getStepNumber() const { return m_stepNumber; }
const std::string& Step::getDescription() const { return m_description; }

void Step::setDescription(const std::string& description) {
    m_description = description;
}

StickFigure& Step::getPose() { return m_pose; }
const StickFigure& Step::getPose() const { return m_pose; }
