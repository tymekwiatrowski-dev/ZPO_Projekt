#include "domain/StickFigure.hpp"
#include <cstddef>

StickFigure::StickFigure() {
    m_joints[static_cast<std::size_t>(JointType::Head)]       = {0.50f, 0.35f};
    m_joints[static_cast<std::size_t>(JointType::Neck)]       = {0.50f, 0.40f};
    m_joints[static_cast<std::size_t>(JointType::Pelvis)]     = {0.50f, 0.55f};
    m_joints[static_cast<std::size_t>(JointType::LeftElbow)]  = {0.42f, 0.38f};
    m_joints[static_cast<std::size_t>(JointType::LeftHand)]   = {0.40f, 0.30f};
    m_joints[static_cast<std::size_t>(JointType::RightElbow)] = {0.58f, 0.38f};
    m_joints[static_cast<std::size_t>(JointType::RightHand)]  = {0.60f, 0.30f};
    m_joints[static_cast<std::size_t>(JointType::LeftKnee)]   = {0.44f, 0.65f};
    m_joints[static_cast<std::size_t>(JointType::LeftFoot)]   = {0.45f, 0.75f};
    m_joints[static_cast<std::size_t>(JointType::RightKnee)]  = {0.56f, 0.65f};
    m_joints[static_cast<std::size_t>(JointType::RightFoot)]  = {0.55f, 0.75f};
}

Point2D StickFigure::getJoint(JointType joint) const {
    return m_joints[static_cast<std::size_t>(joint)];
}

void StickFigure::setJoint(JointType joint, float x, float y) {
    m_joints[static_cast<std::size_t>(joint)] = {x, y};
}
