#pragma once

enum class HoldType {
    Start,
    Hand,
    Foot,
    Top
};

class Hold {
public:
    Hold(int id, float x, float y, HoldType type);

    int getId() const;
    float getX() const;
    float getY() const;
    HoldType getType() const;

    void setPosition(float x, float y);
    void setType(HoldType type);

private:
    int m_id;
    float m_x;
    float m_y;
    HoldType m_type;
};
