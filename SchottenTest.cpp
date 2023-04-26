#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <string>

enum Puissance {
    UN, DEUX, TROIS, QUATRE, CINQ, SIX, SEPT, HUIT, NEUF
};
std::ostream& operator<< (std::ostream& strm, Puissance puiss)
{
    const std::string namePuissance[] = { "UN", "DEUX", "TROIS", "QUATRE", "CINQ", "SIX", "SEPT", "HUIT", "NEUF" };
    return strm << namePuissance[puiss];
}

enum Couleur {
    VERT, BLEU, ROUGE, JAUNE, VIOLET, BRUN
};
std::ostream& operator<< (std::ostream& strm, Couleur couleur)
{
    const std::string nameCouleur[] = { "VERT", "BLEU", "ROUGE", "JAUNE", "VIOLET", "BRUN" };
    return strm << nameCouleur[couleur];
}

enum CombinaisonCarte {
    SOMME, SUITE, COULEUR, BRELAN, SUITECOULEUR
};
std::ostream& operator<< (std::ostream& strm, CombinaisonCarte combi)
{
    const std::string nameCombi[] = { "SOMME", "SUITE", "COULEUR", "BRELAN", "SUITECOULEUR" };
    return strm << nameCombi[combi];
}

class Carte {
public:
    Puissance puissance;
    Couleur couleur;
    void print() const {
        std::cout << puissance;
        std::cout << " ";
        std::cout << couleur;
        std::cout << "\n";
    }
    void swapCartes(Carte &carte) {
        Puissance tempPuiss{ this->puissance };
        Couleur tempCouleur{ this->couleur };
        this->puissance = carte.puissance;
        this->couleur = carte.couleur;
        carte.puissance = tempPuiss;
        carte.couleur = tempCouleur;
    }
};

class Cartes {
public:
    std::vector<Carte> cartes;

    void addCarte(Carte carte) {
        cartes.push_back(carte);
    }

    size_t getCarteCount() const {
        return cartes.size();
    }

    Carte getCarte(int index) const {
        return cartes[index];
    }

    void removeCarte(int index) {
        cartes.erase(cartes.begin() + index);
    }

    void printCartes() {
        for (int i = 0; i < cartes.size(); i++) {
            std::cout << i + 1 << ". ";
            cartes[i].print();
        }
    }

    // Faut revoir l'héritage avec borne pour cette partie.
    CombinaisonCarte evaluer() {
        //Trier 3 cartes et retourner le type (brelan, suite...)
        if (cartes.size() != 3) perror("Pas une borne?");

        //Trier les cartes selon ses puissances:
        if (cartes[0].puissance > cartes[2].puissance) {
            cartes[0].swapCartes(cartes[2]);
        }

        if (cartes[0].puissance > cartes[1].puissance)
            cartes[0].swapCartes(cartes[1]);

        if (cartes[1].puissance > cartes[2].puissance)
            cartes[1].swapCartes(cartes[2]);

        if (cartes[0].puissance == cartes[1].puissance && cartes[1].puissance == cartes[2].puissance) {
            return BRELAN;

        }
        else if (cartes[0].couleur == cartes[1].couleur && cartes[1].couleur == cartes[2].couleur) {
            if (cartes[0].puissance + 2 == cartes[1].puissance + 1 && cartes[1].puissance + 1 == cartes[2].puissance) {
                return SUITECOULEUR;
            }
            else { 
                return COULEUR; 
            }
        }
        else if (cartes[0].puissance + 2 == cartes[1].puissance + 1 && cartes[1].puissance + 1 == cartes[2].puissance) {
            return SUITE;
        }
        else {
            return SOMME;
        }
    }
};

class Joueur {
public:
    std::string nom;
    Cartes cartes;
    int score{ 0 };
};

class Borne {
public:
    Cartes cartes_joueur_1;
    Cartes cartes_joueur_2;

    bool isComplete() const {
        return cartes_joueur_1.getCarteCount() == 3 && cartes_joueur_2.getCarteCount() == 3;
    }

    void printBorne() const {
        std::cout << "----------------INFO BORNE-------------------" << std::endl;
        std::cout << "\nCartes posees sur cette borne de Joueur 1: \n";
        for (int i = 0; i < cartes_joueur_1.getCarteCount(); i++) {
            Carte carte = cartes_joueur_1.getCarte(i);
            std::cout << i + 1 << ". ";
            carte.print();
        }
        std::cout << "\nCartes posees sur cette borne de Joueur 2: \n";
        for (int i = 0; i < cartes_joueur_2.getCarteCount(); i++) {
            Carte carte = cartes_joueur_2.getCarte(i);
            std::cout << i + 1 << ". ";
            carte.print();
        }
        std::cout << "---------------------------------------------" << std::endl;
    }

    int quiGagne() {
        //en utilisant evaluer() de Cartes, déterminer qui a gagné cette borne.
        std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
        std::cout << "Le type des cartes du joueur 1 sur cette borne est " << cartes_joueur_1.evaluer() << "\n";
        std::cout << "Le type des cartes du joueur 2 sur cette borne est " << cartes_joueur_2.evaluer() << "\n";
        int resultat = 0;
        if (cartes_joueur_1.evaluer() == cartes_joueur_2.evaluer()) { 
            // si cartes_joueur_1 et cartes_joueur_2 sont de meme type (suite, brelan, somme...)
            // alors on vérifie leur sommes
            resultat =  cartes_joueur_1.getCarte(0).puissance + cartes_joueur_1.getCarte(1).puissance\
                      + cartes_joueur_1.getCarte(2).puissance > cartes_joueur_2.getCarte(0).puissance\
                      + cartes_joueur_2.getCarte(1).puissance + cartes_joueur_2.getCarte(2).puissance\
                      ? 1 : 2; 
            // si somme des puissances de cartes_joueur_1 > cartes_joueur_2 alors renvoie 1, sinon 2.
        }
        else
            resultat = cartes_joueur_1.evaluer() > cartes_joueur_2.evaluer() ? 1 : 2;
        return resultat;
    }
};

class Plateau {
public:
    Borne bornes[9];
    int printPlateau() {
        int currentBorne{ 0 };
        int dacc{ 0 };
        while (dacc != 1) {
            std::cout << "Veuillez choisir une borne: ";
            std::cin >> currentBorne;
            std::cout << "|     Borne choisie: " << currentBorne << std::endl;
            currentBorne -= 1; // car currentBorne est un array qui commence par 0 et pas par 1.
            bornes[currentBorne].printBorne();
            std::cout << "Si vous etes d'accord avec cette borne, veuillez tapez 1: ";
            std::cin >> dacc;
        }
        return currentBorne;
    }
};

class Pioche {
public:
    std::vector<Carte> pioche;
    Pioche() {
        for (int puissance = UN; puissance <= NEUF; puissance++) {
            for (int couleur = VERT; couleur <= BRUN; couleur++) {
                pioche.push_back({ static_cast<Puissance>(puissance), static_cast<Couleur>(couleur) });
            }
        }
    }
    void shufflePioche() {
        static std::random_device rd;
        static std::mt19937 rng(rd());
        std::shuffle(pioche.begin(), pioche.end(), rng);
    }

    Carte back() {
        return pioche.back();
    }
    void pop_back() {
        pioche.pop_back();
    }
    size_t size() {
        return pioche.size();
    }
};

bool isBorneComplete(const Borne& borne) {
    //cette fonction est pour l'instant nécessaire pour std::all_of dans Partie
    //à revoir
    return borne.isComplete();
}

class Partie {
public:
    Joueur joueur1 = { "Joueur 1" };
    Joueur joueur2 = { "Joueur 2" };
    Plateau plateau;
    Pioche pioche;
    void dealCartes() {
        while (joueur1.cartes.getCarteCount() < 6 && pioche.size() > 0) {
            joueur1.cartes.addCarte(pioche.back());
            pioche.pop_back();
        }
        while (joueur2.cartes.getCarteCount() < 6 && pioche.size() > 0) {
            joueur2.cartes.addCarte(pioche.back());
            pioche.pop_back();
        }
    }

    void playCarte(Joueur& joueur, Borne& borne, int carteIndex) {
        Carte carte = joueur.cartes.getCarte(carteIndex);
        if (joueur.nom == "Joueur 1") {
            borne.cartes_joueur_1.addCarte(carte);
        }
        else borne.cartes_joueur_2.addCarte(carte);
        joueur.cartes.removeCarte(carteIndex);
    }

    void Jouer() {
        int currentJoueur = 1;
        int currentBorne = 0;
        int daccord{ 1 };
        std::cout << "Bienvenue au Schotten-Totten!\n";
        while (pioche.size() > 0 || !std::all_of(std::begin(plateau.bornes), std::end(plateau.bornes), isBorneComplete)) {
            std::cout << "\n=================================================================\n" << std::endl;
            std::cout << "C'est le tour du " << joueur1.nom << std::endl;
            daccord = 1;
            while (daccord != 99) {
                currentBorne = daccord;
                while (currentBorne < 1 || currentBorne > 9) {
                    std::cout << "Invalide. Retaper a nouveau: ";
                    std::cin >> currentBorne;
                }
                std::cout << "|     Borne choisie: " << currentBorne << std::endl;
                currentBorne -= 1; // car currentBorne est un array qui commence par 0 et pas par 1.
                plateau.bornes[currentBorne].printBorne();
                std::cout << "Si vous etes d'accord avec cette borne, veuillez tapez 99\n";
                std::cout << "sinon tapez la borne que vous voulez consulter : ";
                std::cin >> daccord;
            }

            std::cout << "Nombre de cartes sur vos mains " << joueur1.cartes.getCarteCount() << std::endl;
            std::cout << "Cartes: " << std::endl;
            joueur1.cartes.printCartes();

            int carteIndex;
            do {
                std::cout << "Choisissez une carte pour jouer:  ";
                std::cin >> carteIndex;
                carteIndex--;
            } while (carteIndex < 0 || carteIndex >= joueur1.cartes.getCarteCount());

            playCarte(joueur1, plateau.bornes[currentBorne], carteIndex);

            if (plateau.bornes[currentBorne].isComplete()) {
                Joueur* gagnantBorne = nullptr;
                if (plateau.bornes[currentBorne].quiGagne() == currentJoueur)  gagnantBorne = &joueur1; // car joueur 1 est le premier qui joue.
                else gagnantBorne = &joueur2;

                if (gagnantBorne != nullptr) {
                    gagnantBorne->score++;
                    plateau.bornes[currentBorne].printBorne();
                    std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
                    std::cout << gagnantBorne->nom << " a gagne cette borne!" << std::endl;
                    std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
                    /*for (Borne& borne : bornes) {
                        borne.cartes.clear();
                    }*/
                }
            }

            for (int i = 0; i < 2; i++) {
                dealCartes();
            }

            /// changer le joueur
            std::swap(joueur1, joueur2);
            currentJoueur = (currentJoueur == 1) ? 2 : 1;
        }

        std::cout << "----------------------------------------" << std::endl;
        std::cout << "Final Scores: " << std::endl;
        std::cout << joueur1.nom << ": " << joueur1.score << std::endl;
        std::cout << joueur2.nom << ": " << joueur2.score << std::endl;


        pioche.shufflePioche();
    }
};


int main() {
    Partie partie;
    partie.pioche.shufflePioche();
    partie.dealCartes();
    partie.Jouer();
    return 0;
}