#pragma once
#include "Borne.h"

namespace SchottenTotten {
    class Frontiere {
        std::vector<Borne> bornes;
        //Borne bornes[9];
    public:
        int choisirBorne();
        Borne* getBorne(int i) { return &bornes[i]; } 
        const CarteClan* getCarte(int indexJoueur, int indexBorne, int indexCarte);
        void removeCarte(int indexJoueur, int indexBorne, int indexCarte);
        Frontiere();
    };
}



