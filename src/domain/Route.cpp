#include "domain/Route.hpp"
#include <algorithm>

Route::Route(std::string name, std::string grade, std::string imagePath)
    : m_name(std::move(name)),
      m_grade(std::move(grade)),
      m_imagePath(std::move(imagePath)),
      m_status(RouteStatus::Project),
      m_nextHoldId(1) {}

const std::string& Route::getName() const { return m_name; }
const std::string& Route::getGrade() const { return m_grade; }
const std::string& Route::getImagePath() const { return m_imagePath; }
RouteStatus Route::getStatus() const { return m_status; }

void Route::setName(const std::string& name) { m_name = name; }
void Route::setGrade(const std::string& grade) { m_grade = grade; }
void Route::setStatus(RouteStatus status) { m_status = status; }

void Route::addHold(float x, float y, HoldType type) {
    m_holds.emplace_back(m_nextHoldId++, x, y, type);
}

bool Route::removeHoldById(int id) {
    auto it = std::remove_if(m_holds.begin(), m_holds.end(),
        [id](const Hold& h) { return h.getId() == id; });

    if (it != m_holds.end()) {
        m_holds.erase(it, m_holds.end());
        return true;
    }
    return false;
}

const std::vector<Hold>& Route::getHolds() const {
    return m_holds;
}

void Route::addStep(const Step& step) {
    m_steps.push_back(step);
}

const std::vector<Step>& Route::getSteps() const {
    return m_steps;
}
