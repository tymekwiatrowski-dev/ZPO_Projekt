#include "domain/Route.hpp"
#include "storage/RouteStorage.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <cmath>

// Rysowanie prostej siatki ściany z chwytami i sylwetką (ASCII)
void renderWallAscii(const Route& route, int stepIndex = -1) {
    constexpr int WIDTH = 40;
    constexpr int HEIGHT = 20;
    std::vector<std::string> grid(HEIGHT, std::string(WIDTH, '.'));

    // Nanoszenie chwytów na siatkę
    for (const auto& hold : route.getHolds()) {
        int col = static_cast<int>(hold.getX() * (WIDTH - 1));
        int row = static_cast<int>(hold.getY() * (HEIGHT - 1));
        if (col >= 0 && col < WIDTH && row >= 0 && row < HEIGHT) {
            char symbol = 'H';
            switch (hold.getType()) {
                case HoldType::Start: symbol = 'S'; break;
                case HoldType::Hand:  symbol = 'R'; break;
                case HoldType::Foot:  symbol = 'F'; break;
                case HoldType::Top:   symbol = 'T'; break;
            }
            grid[row][col] = symbol;
        }
    }

    // Nanoszenie stawów StickFigure, jeśli wybrano krok
    if (stepIndex >= 0 && stepIndex < static_cast<int>(route.getSteps().size())) {
        const auto& pose = route.getSteps()[stepIndex].getPose();
        for (size_t i = 0; i < static_cast<size_t>(JointType::Count); ++i) {
            auto joint = pose.getJoint(static_cast<JointType>(i));
            int col = static_cast<int>(joint.x * (WIDTH - 1));
            int row = static_cast<int>(joint.y * (HEIGHT - 1));
            if (col >= 0 && col < WIDTH && row >= 0 && row < HEIGHT) {
                if (i == static_cast<size_t>(JointType::Head)) {
                    grid[row][col] = 'O';
                } else {
                    grid[row][col] = '*';
                }
            }
        }
    }

    std::cout << "\n--- WIDOK SCIANY: " << route.getName() << " [" << route.getGrade() << "] ---\n";
    for (const auto& line : grid) {
        std::cout << "|" << line << "|\n";
    }
    std::cout << "Legenda: S=Start, R=Reka, F=Stopa, T=Top, O=Glowa, *=Staw\n\n";
}

void printMenu() {
    std::cout << "=== ClimbCatalog (Prototyp) ===\n"
              << "1. Pokaz sciane (tylko chwyty)\n"
              << "2. Pokaz sciane z krokiem (StickFigure)\n"
              << "3. Dodaj chwyt\n"
              << "4. Dodaj krok sekwencji\n"
              << "5. Zapisz trase do pliku (route.txt)\n"
              << "6. Wczytaj trase z pliku (route.txt)\n"
              << "0. Wyjscie\n"
              << "Wybor: ";
}

int main() {
    Route route("Plyta z podchwytem", "6A+ / V3", "brak_zdjecia");
    route.addHold(0.30f, 0.80f, HoldType::Start);
    route.addHold(0.45f, 0.55f, HoldType::Hand);
    route.addHold(0.35f, 0.70f, HoldType::Foot);
    route.addHold(0.55f, 0.20f, HoldType::Top);

    Step firstMove(1, "Lewa reka podchwyt, wysoka prawa noga");
    firstMove.getPose().setJoint(JointType::LeftHand, 0.30f, 0.80f);
    firstMove.getPose().setJoint(JointType::RightFoot, 0.35f, 0.70f);
    route.addStep(firstMove);

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!(std::cin >> choice)) {
            break;
        }

        if (choice == 1) {
            renderWallAscii(route);
        } else if (choice == 2) {
            if (route.getSteps().empty()) {
                std::cout << "Brak krokow w trasie.\n";
            } else {
                int idx = 0;
                std::cout << "Numer kroku (0 - " << route.getSteps().size() - 1 << "): ";
                std::cin >> idx;
                renderWallAscii(route, idx);
            }
        } else if (choice == 3) {
            float x = 0.5f, y = 0.5f;
            int typeInt = 1;
            std::cout << "Podaj X (0.0 - 1.0): "; std::cin >> x;
            std::cout << "Podaj Y (0.0 - 1.0): "; std::cin >> y;
            std::cout << "Typ (0=Start, 1=Reka, 2=Stopa, 3=Top): "; std::cin >> typeInt;
            route.addHold(x, y, static_cast<HoldType>(typeInt));
            std::cout << "Dodano chwyt.\n";
        } else if (choice == 4) {
            std::cin.ignore();
            std::string desc;
            std::cout << "Opis ruchu (beta): ";
            std::getline(std::cin, desc);
            Step s(static_cast<int>(route.getSteps().size()) + 1, desc);
            route.addStep(s);
            std::cout << "Dodano krok nr " << route.getSteps().size() << ".\n";
        } else if (choice == 5) {
            if (RouteStorage::saveToFile(route, "route.txt")) {
                std::cout << "Zapisano do route.txt\n";
            } else {
                std::cout << "Blad zapisu!\n";
            }
        } else if (choice == 6) {
            try {
                route = RouteStorage::loadFromFile("route.txt");
                std::cout << "Wczytano trase: " << route.getName() << "\n";
            } catch (const std::exception& e) {
                std::cout << "Blad odczytu: " << e.what() << "\n";
            }
        }
    }

    return 0;
}
