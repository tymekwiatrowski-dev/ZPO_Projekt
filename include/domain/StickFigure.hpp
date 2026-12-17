#pragma once

#include <array>
#include <cstddef>

enum class JointType {
    Head = 0,
    Neck,
    Pelvis,
    LeftElbow,
    LeftHand,
    RightElbow,
    RightHand,
    LeftKnee,
    LeftFoot,
    RightKnee,
    RightFoot,
    Count
};

struct Point2D {
    float x = 0.0f;
    float y = 0.0f;
};

class StickFigure {
public:
    StickFigure();

    Point2D getJoint(JointType joint) const;
    void setJoint(JointType joint, float x, float y);

private:
    std::array<Point2D, static_cast<std::size_t>(JointType::Count)> m_joints;
};
