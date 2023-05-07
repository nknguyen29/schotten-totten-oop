#pragma once
#include <ostream>

namespace SchottenTotten {
    enum Puissance {
        UN, DEUX, TROIS, QUATRE, CINQ, SIX, SEPT, HUIT, NEUF
    };
    std::ostream& operator<< (std::ostream& strm, Puissance puiss);

    enum Couleur {
        VERT, BLEU, ROUGE, JAUNE, VIOLET, BRUN
    };
    std::ostream& operator<< (std::ostream& strm, Couleur couleur);

    class Carte {
    public:
        Puissance puissance;
        Couleur couleur;
        Carte(Puissance p, Couleur c) {
            puissance = p;
            couleur = c; // TODO Check how it was done
        }
        void print() const;

        void swapCartes(Carte& carte);
    };
}


