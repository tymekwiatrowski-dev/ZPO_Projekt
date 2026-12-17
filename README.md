# ZPO_Projekt
## Uruchamianie testów jednostkowych

Projekt wykorzystuje framework **Catch2** oraz narzędzie **CTest** (pobierane automatycznie przez CMake `FetchContent`).

Aby skonfigurować, zbudować i uruchomić wszystkie testy jednym poleceniem:

```bash
cmake -B build && cmake --build build && ctest --test-dir build --output-on-failure
```
## Diagram klas

```mermaid
classDiagram
    class RouteStatus {
        <<enumeration>>
        Project
        Flash
        Redpoint
    }

    class HoldType {
        <<enumeration>>
        Start
        Hand
        Foot
        Top
    }

    class JointType {
        <<enumeration>>
        Head
        Neck
        Pelvis
        LeftElbow
        LeftHand
        RightElbow
        RightHand
        LeftKnee
        LeftFoot
        RightKnee
        RightFoot
        Count
    }

    class Point2D {
        +float x
        +float y
    }

    class Hold {
        -int m_id
        -float m_x
        -float m_y
        -HoldType m_type
        +getId() int
        +getX() float
        +getY() float
        +getType() HoldType
        +setPosition(float x, float y) void
        +setType(HoldType type) void
    }

    class StickFigure {
        -std::array~Point2D, Count~ m_joints
        +getJoint(JointType joint) Point2D
        +setJoint(JointType joint, float x, float y) void
    }

    class Step {
        -int m_stepNumber
        -std::string m_description
        -StickFigure m_pose
        +getStepNumber() int
        +getDescription() string
        +getPose() StickFigure&
    }

    class Route {
        -std::string m_name
        -std::string m_grade
        -std::string m_imagePath
        -RouteStatus m_status
        -std::vector~Hold~ m_holds
        -std::vector~Step~ m_steps
        +addHold(float x, float y, HoldType type) void
        +removeHoldById(int id) bool
        +addStep(const Step& step) void
        +getHolds() vector~Hold~
        +getSteps() vector~Step~
    }

    class RouteStorage {
        +saveToFile(const Route& route, const string& path)$ bool
        +loadFromFile(const string& path)$ Route
    }

    Route *-- "0..*" Hold : zawiera
    Route *-- "0..*" Step : zawiera
    Step *-- "1" StickFigure : przechowuje pozę
    StickFigure *-- "11" Point2D : pozycje stawów
    Hold --> HoldType
    Route --> RouteStatus
    StickFigure --> JointType
    RouteStorage ..> Route : serializuje / deserializuje
