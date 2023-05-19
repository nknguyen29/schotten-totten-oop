#pragma once
#include "outils.h"
//Design Pattern Strategy
namespace SchottenTotten {
    class StrategieJoueur {
    public:
        virtual ~StrategieJoueur() {}
        virtual int choisirIndiceCarte(int indiceCarteMax) = 0;
        virtual int choisirIndiceBorne() = 0;
        virtual int choisirPuissance() = 0; // pour troupes d'elites
        virtual int choisirCouleur() = 0; // pour Joker par ex
        virtual int choisirSiTirerCarteTactique() = 0;
        virtual int choisir(int debut, int fin, const std::string& message) = 0;
    };

    class StrategieRandom : public StrategieJoueur {
    public:
        int choisirIndiceCarte(int indiceCarteMax) override {
            int indiceCarte{ randomInput<int>(1, indiceCarteMax) };
            --indiceCarte;
            return indiceCarte;
        }
        int choisirIndiceBorne() override {
            int indiceBorne{ randomInput<int>(1, 9) };
            --indiceBorne;
            return indiceBorne;
        }
        int choisirPuissance() override {
            return randomInput<int>(1, 9);
        }
        int choisirCouleur() override {
            return randomInput<int>(0, 5);
        }
        int choisirSiTirerCarteTactique() override {
            return randomInput<int>(0, 1);
        }
        int choisir(int debut, int fin, const std::string& message) override {
            return randomInput<int>(debut, fin) ;
        }
    };

    class StrategieManuelle : public StrategieJoueur {
    public:
        int choisirIndiceCarte(int indiceCarteMax) override {
            std::cout << std::endl;
            int indiceCarte{ askUserInput<int>(1, indiceCarteMax, "Veuillez choisir une carte: ") };
            --indiceCarte;
            return indiceCarte;
        }
        int choisirIndiceBorne() override {
            std::cout << std::endl;
            int indiceBorne{ askUserInput<int>(1, 9, "Veuillez choisir une borne: ") };
            --indiceBorne;
            return indiceBorne;
        }
        int choisirPuissance() override {
            std::cout << std::endl;
            return askUserInput<int>(1, 9, "Choisissez la puissance: ");
        }
        int choisirCouleur() override {
            std::cout << std::endl;
            return askUserInput<int>(0, 5, "Choisissez la couleur: 0. VERT     1. BLEU\n2. ROUGE   3. JAUNE    4. VIOLET   5. BRUN\n");
        }
        int choisirSiTirerCarteTactique() override {
            std::cout << std::endl;
            std::cout << "Est-ce que vous voulez tirer une carte de la pioche Tactique?\n";
            return askUserInput<int>(0, 1, "Tapez 1 si oui, 0 sinon: ");
        }
        int choisir(int debut, int fin, const std::string& message) override {
            std::cout << std::endl;
            return askUserInput<int>(debut, fin, message);
        }
    };

}

