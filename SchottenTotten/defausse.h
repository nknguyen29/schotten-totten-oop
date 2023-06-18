#ifndef DEFAUSSE_H
#define DEFAUSSE_H

#include "carte.h"

namespace SchottenTotten
{
class Defausse
{
private:
    std::vector<Carte*> cartes;
public:
    Defausse() = default;
    ~Defausse() = default;
    Defausse(const Defausse& d) = delete;
    Defausse& operator=(const Defausse& d) = delete;

    void ajouterCarte(Carte* carte)
    {
        if (carte != nullptr) cartes.push_back(carte);
    }

    Carte* retirerCarte(size_t indice)
    {
        if (indice < 0 || indice >= cartes.size()) return nullptr;
        Carte* c = cartes[indice];
        cartes.erase(cartes.begin() + indice);
        return c;
    }
};
}

#endif



