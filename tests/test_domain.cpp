#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "domain/Hold.hpp"
#include "domain/StickFigure.hpp"
#include "domain/Step.hpp"
#include "domain/Route.hpp"
#include "storage/RouteStorage.hpp"
#include <stdexcept>
#include <cstdio>

using Catch::Approx;

TEST_CASE("Hold initialization and modification", "[Hold]") {
    Hold h(1, 0.25f, 0.75f, HoldType::Start);

    REQUIRE(h.getId() == 1);
    REQUIRE(h.getX() == Approx(0.25f));
    REQUIRE(h.getY() == Approx(0.75f));
    REQUIRE(h.getType() == HoldType::Start);

    SECTION("Update position and type") {
        h.setPosition(0.0f, 1.0f);
        h.setType(HoldType::Top);

        REQUIRE(h.getX() == Approx(0.0f));
        REQUIRE(h.getY() == Approx(1.0f));
        REQUIRE(h.getType() == HoldType::Top);
    }
}

TEST_CASE("StickFigure default pose and joint updates", "[StickFigure]") {
    StickFigure figure;

    SECTION("Default head and pelvis positions are normalized") {
        Point2D head = figure.getJoint(JointType::Head);
        Point2D pelvis = figure.getJoint(JointType::Pelvis);

        REQUIRE(head.x == Approx(0.50f));
        REQUIRE(head.y == Approx(0.35f));
        REQUIRE(pelvis.y > head.y);
    }

    SECTION("Boundary joint coordinates") {
        figure.setJoint(JointType::LeftHand, 0.0f, 0.0f);
        figure.setJoint(JointType::RightFoot, 1.0f, 1.0f);

        REQUIRE(figure.getJoint(JointType::LeftHand).x == Approx(0.0f));
        REQUIRE(figure.getJoint(JointType::LeftHand).y == Approx(0.0f));
        REQUIRE(figure.getJoint(JointType::RightFoot).x == Approx(1.0f));
        REQUIRE(figure.getJoint(JointType::RightFoot).y == Approx(1.0f));
    }
}

TEST_CASE("Step stores movement metadata and pose", "[Step]") {
    Step step(1, "Lewa reka na podchwyt");

    REQUIRE(step.getStepNumber() == 1);
    REQUIRE(step.getDescription() == "Lewa reka na podchwyt");

    SECTION("Empty description is allowed") {
        Step emptyStep(2);
        REQUIRE(emptyStep.getStepNumber() == 2);
        REQUIRE(emptyStep.getDescription().empty());
    }

    SECTION("Pose modification persists") {
        step.getPose().setJoint(JointType::RightHand, 0.8f, 0.2f);
        REQUIRE(step.getPose().getJoint(JointType::RightHand).x == Approx(0.8f));
        REQUIRE(step.getPose().getJoint(JointType::RightHand).y == Approx(0.2f));
    }
}

TEST_CASE("Route manages holds, steps and edge cases", "[Route]") {
    Route route("Testowa", "6B", "brak.jpg");

    REQUIRE(route.getHolds().empty());
    REQUIRE(route.getSteps().empty());
    REQUIRE(route.getStatus() == RouteStatus::Project);

    SECTION("Removing hold from empty route returns false") {
        REQUIRE_FALSE(route.removeHoldById(1));
    }

    SECTION("Adding and removing holds by ID") {
        route.addHold(0.2f, 0.8f, HoldType::Start);
        route.addHold(0.5f, 0.5f, HoldType::Hand);
        REQUIRE(route.getHolds().size() == 2);
        REQUIRE(route.getHolds()[0].getId() == 1);
        REQUIRE(route.getHolds()[1].getId() == 2);

        REQUIRE(route.removeHoldById(1));
        REQUIRE(route.getHolds().size() == 1);
        REQUIRE_FALSE(route.removeHoldById(1));
        REQUIRE_FALSE(route.removeHoldById(999));
    }

    SECTION("Status and metadata updates") {
        route.setName("Nowa nazwa");
        route.setGrade("7A");
        route.setStatus(RouteStatus::Flash);

        REQUIRE(route.getName() == "Nowa nazwa");
        REQUIRE(route.getGrade() == "7A");
        REQUIRE(route.getStatus() == RouteStatus::Flash);
    }
}

TEST_CASE("RouteStorage handles save, load and invalid input", "[RouteStorage]") {
    const std::string testFile = "test_route_tmp.txt";

    SECTION("Loading non-existent file throws runtime_error") {
        REQUIRE_THROWS_AS(RouteStorage::loadFromFile("nie_istnieje_123.txt"), std::runtime_error);
    }

    SECTION("Round-trip save and load preserves data") {
        Route original("Projekt CI", "6A+", "none");
        original.setStatus(RouteStatus::Redpoint);
        original.addHold(0.1f, 0.9f, HoldType::Start);
        original.addHold(0.9f, 0.1f, HoldType::Top);

        Step s(1, "Dynamika do topu");
        s.getPose().setJoint(JointType::Head, 0.4f, 0.3f);
        original.addStep(s);

        REQUIRE(RouteStorage::saveToFile(original, testFile));

        Route loaded = RouteStorage::loadFromFile(testFile);
        REQUIRE(loaded.getName() == "Projekt CI");
        REQUIRE(loaded.getGrade() == "6A+");
        REQUIRE(loaded.getStatus() == RouteStatus::Redpoint);
        REQUIRE(loaded.getHolds().size() == 2);
        REQUIRE(loaded.getSteps().size() == 1);
        REQUIRE(loaded.getSteps()[0].getDescription() == "Dynamika do topu");
        REQUIRE(loaded.getSteps()[0].getPose().getJoint(JointType::Head).x == Approx(0.4f));

        std::remove(testFile.c_str());
    }
}
