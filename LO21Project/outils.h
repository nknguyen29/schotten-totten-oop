#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <random>
namespace SchottenTotten {
    template<typename T> T askUserInput(T debut, T fin, const std::string& message) {
        T input{};
        while (true) {
            std::cout << message;
            if (std::cin >> input) {
                // type input correct
                if (debut <= input && input <= fin) {
                    // input dans la plage attendue
                    break;  // Exit the loop
                }
                else {
                    std::cout << "Choix invalide. Valeur hors de la plage attendue. " << std::endl;
                }
            }
            else {
                std::cout << "Choix invalide, type incorrect. " << std::endl;
                std::cin.clear();  // Clear the error flag
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // Discard invalid input
            }
        }
        return input;
    }

    template<typename T>T randomInput(T debut, T fin) {
        std::random_device rd;
        std::mt19937 rng(rd());
        std::uniform_int_distribution<T> distribution(debut, fin);
        return distribution(rng);
    }
}