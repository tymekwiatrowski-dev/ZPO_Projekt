#include "domain/Hold.hpp"

Hold::Hold(int id, float x, float y, HoldType type)
    : m_id(id), m_x(x), m_y(y), m_type(type) {}

int Hold::getId() const { return m_id; }
float Hold::getX() const { return m_x; }
float Hold::getY() const { return m_y; }
HoldType Hold::getType() const { return m_type; }

void Hold::setPosition(float x, float y) {
    m_x = x;
    m_y = y;
}

void Hold::setType(HoldType type) {
    m_type = type;
}
