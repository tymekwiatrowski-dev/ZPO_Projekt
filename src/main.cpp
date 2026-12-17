#include "domain/Route.hpp"
#include <iostream>

int main() {
    Route boulder("Płyta z podchwytem", "6A+ / V3", "assets/wall_01.jpg");

    boulder.addHold(0.30f, 0.80f, HoldType::Start);
    boulder.addHold(0.45f, 0.60f, HoldType::Hand);
    boulder.addHold(0.35f, 0.75f, HoldType::Foot);
    boulder.addHold(0.55f, 0.25f, HoldType::Top);

    Step firstMove(1, "Lewa ręka podchwyt, wysoka prawa noga");
    firstMove.getPose().setJoint(JointType::LeftHand, 0.30f, 0.80f);
    firstMove.getPose().setJoint(JointType::RightFoot, 0.35f, 0.75f);
    boulder.addStep(firstMove);

    std::cout << "Projekt: " << boulder.getName() << " [" << boulder.getGrade() << "]\n";
    std::cout << "Chwyty: " << boulder.getHolds().size() << "\n";
    std::cout << "Kroki sekwencji: " << boulder.getSteps().size() << "\n";

    return 0;
}
