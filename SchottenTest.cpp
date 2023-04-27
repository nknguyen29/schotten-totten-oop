#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <string>
#include <cstdlib>
#include <limits>

void clear_screen(){
//pour nettoyer la console
#ifdef _WIN32
    std::system("cls");
#else //POSIX
    std::system("clear");
#endif
}

void suspendre() {
    //pour "appuyer sur n'importe quel bouton pour continuer"
#ifdef _WIN32
    std::system("pause");
#else //POSIX
    std::system("read");
#endif
}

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
        //swap avec une autre carte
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

    Carte& setCarte(int index) {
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
    std::string nomGagnant{ "Erreur" };
    int nb_cartes{ 3 };// nombre de cartes qu’il faut poser sur
                       //cette borne(3 par défaut, ou 4 si Combat de Boue)

    bool isComplete() const {
        //vérifier si cette borne est revendiquée
        return cartes_joueur_1.getCarteCount() == nb_cartes && cartes_joueur_2.getCarteCount() == nb_cartes;
    }

    void printBorne() const {
        std::cout << "----------------INFO BORNE-------------------" << std::endl;
        if (isComplete()) {
            std::cout << "ATTENTION: BORNE REVENDIQUEE\nMODE CONSULTATION UNIQUEMENT";
            std::cout << "\nLE GAGNANT DE CETTE BORNE EST " << nomGagnant << "\n";
        }
        else std::cout << "Nombre de cartes que chaque joueur doit jouer sur cette borne: " << nb_cartes;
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

    void setnomGagnant(std::string nom) {
        nomGagnant = nom;
    }
    int sommeSuite(Cartes& cartes) const {
        //Calculer la somme de puissance d'une suite de 3 ou 4 cartes 
        int somme{ 0 };
        for (int i = 0; i < nb_cartes; i++) {
            somme += cartes.getCarte(i).puissance;
        }
        return somme;
    }
    
    bool memeCouleur(Cartes& cartes) const {
        //vérifier si 3 ou 4 cartes sont de même couleur
        for (int i = 0; i < nb_cartes-1; i++) {
            if (cartes.getCarte(i).couleur != cartes.getCarte(i + 1).couleur) return false;
        }
        return true;
    }

    bool memePuissance(Cartes& cartes) const {
        //vérifier si 3 ou 4 cartes sont de même puissance
        for (int i = 0; i < nb_cartes - 1; i++) {
            if (cartes.getCarte(i).puissance != cartes.getCarte(i + 1).puissance) return false;
        }
        return true;
    }

    bool isSuite(Cartes& cartes) const {
        //vérifier si 3 ou 4 cartes constituent une suite
        for (int i = 0; i < nb_cartes - 1; i++) {
            if (cartes.getCarte(i).puissance +1 != cartes.getCarte(i + 1).puissance) return false;
        }
        return true;
    }

    void trierCartes(Cartes& cartes) {
        //Trier 3 ou 4 cartes et retourner le type (brelan, suite...)
        int puiss0{ cartes.getCarte(0).puissance };
        int puiss1{ cartes.getCarte(1).puissance };
        int puiss2{ cartes.getCarte(2).puissance };
        if (cartes.getCarteCount() == 3) {
            if (puiss0 > puiss2) cartes.setCarte(0).swapCartes(cartes.setCarte(2));
            if (puiss0 > puiss1) cartes.setCarte(0).swapCartes(cartes.setCarte(1));
            if (puiss1 > puiss2) cartes.setCarte(1).swapCartes(cartes.setCarte(2));
        }
        else if (cartes.getCarteCount() == 4) {
            int puiss3{ cartes.getCarte(3).puissance };
            if (puiss0 > puiss1) cartes.setCarte(0).swapCartes(cartes.setCarte(1));
            if (puiss2 > puiss3) cartes.setCarte(2).swapCartes(cartes.setCarte(3));
            if (puiss0 > puiss2) cartes.setCarte(0).swapCartes(cartes.setCarte(2));
            if (puiss1 > puiss3) cartes.setCarte(1).swapCartes(cartes.setCarte(3));
            if (puiss1 > puiss2) cartes.setCarte(1).swapCartes(cartes.setCarte(2));
        }
        else perror("Erreur fatale, nb_cartes pas == 3 ou 4");
    }

    CombinaisonCarte evaluer(Cartes& cartes) {
        //Trier 3 ou 4 cartes et retourner le type (brelan, suite...)
        if (cartes.getCarteCount() != 3 && cartes.getCarteCount() != 4) perror("Erreur Fatale. Pas une borne?");

        //Trier les cartes selon ses puissances
        trierCartes(cartes);

        if (memePuissance(cartes)) return BRELAN;
        else if (memeCouleur(cartes)){
            if (isSuite(cartes)) return SUITECOULEUR;
            else return COULEUR;
        }
        else if (isSuite(cartes)) return SUITE;
        else return SOMME;
    }

    int quiGagne() {
        //en utilisant evaluer(), déterminer qui a gagné cette borne.
        std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
        std::cout << "Le type des cartes du joueur 1 sur cette borne est " << evaluer(cartes_joueur_1) << "\n";
        std::cout << "Le type des cartes du joueur 2 sur cette borne est " << evaluer(cartes_joueur_2) << "\n";
        int resultat = 0;
        if (evaluer(cartes_joueur_1) == evaluer(cartes_joueur_2)) {
            // si cartes_joueur_1 et cartes_joueur_2 sont de meme type (suite, brelan, somme...)
            // alors on vérifie leur sommes
            resultat =  sommeSuite(cartes_joueur_1) > sommeSuite(cartes_joueur_2) ? 1 : 2; 
            // si somme des puissances de cartes_joueur_1 > cartes_joueur_2 alors renvoie 1, sinon 2.
        }
        else
            resultat = evaluer(cartes_joueur_1) > evaluer(cartes_joueur_2) ? 1 : 2;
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

bool isBorneComplete(Borne& borne) {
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
        if (borne.isComplete() == true) {
            std::cout << "\n!!! CETTE BORNE A ETE REVENDIQUEE! VOUS PERDEZ VOTRE TOUR !!!\n" << std::endl;
            // à changer plus tard.
            return;
        }
        Carte carte = joueur.cartes.getCarte(carteIndex);
        if (joueur.nom == "Joueur 1") borne.cartes_joueur_1.addCarte(carte);
        else borne.cartes_joueur_2.addCarte(carte);
        joueur.cartes.removeCarte(carteIndex);
    }

    int chooseBorne() {
        int daccord{ 1 };
        int currentBorne{ 0 };
        while (daccord != 99) {
            while (daccord < 1 || daccord > 9) {
                std::cout << "Invalide. Retaper a nouveau: ";
                std::cin >> daccord;
            }
            currentBorne = daccord;
            std::cout << "\n|          Borne choisie: " << currentBorne << std::endl;
            currentBorne -= 1; // car currentBorne est un array qui commence par 0 et pas par 1.
            plateau.bornes[currentBorne].printBorne();
            std::cout << "Si vous etes d'accord avec cette borne, veuillez tapez 99\n";
            std::cout << "sinon tapez la borne que vous voulez consulter : ";
            std::cin >> daccord;
        }
        return currentBorne;
    }

    void Jouer() {
        pioche.shufflePioche();
        dealCartes();
        int currentJoueur{ 1 };
        int currentBorne{ 0 };
        while (pioche.size() > 0 || !std::all_of(std::begin(plateau.bornes), std::end(plateau.bornes), isBorneComplete)) {
            clear_screen();
            std::cout << "=================================================================\n";
            std::cout << "Bienvenue au Schotten-Totten!\n";
            std::cout << "C'est le tour du " << joueur1.nom << std::endl;

            currentBorne = chooseBorne();

            std::cout << "Nombre de cartes sur vos mains " << joueur1.cartes.getCarteCount() << std::endl;
            std::cout << "Cartes: " << std::endl;
            joueur1.cartes.printCartes();

            int carteIndex;
            do {
                std::cout << "Choisissez une carte pour jouer:  ";
                std::cin >> carteIndex;
                carteIndex--; //car c'est un array qui commence par 0 et pas par 1.
            } while (carteIndex < 0 || carteIndex >= joueur1.cartes.getCarteCount());

            playCarte(joueur1, plateau.bornes[currentBorne], carteIndex);

            if (plateau.bornes[currentBorne].isComplete()) {
                Joueur* gagnantBorne = nullptr;
                if (plateau.bornes[currentBorne].quiGagne() == currentJoueur)  gagnantBorne = &joueur1; 
                // car joueur 1 est le premier qui joue.
                else gagnantBorne = &joueur2;

                if (gagnantBorne != nullptr) {
                    gagnantBorne->score++;
                    plateau.bornes[currentBorne].setnomGagnant(gagnantBorne->nom);
                    plateau.bornes[currentBorne].printBorne();
                    std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
                    std::cout << gagnantBorne->nom << " a gagne cette borne!" << std::endl;
                    std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
                    suspendre();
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
        //pioche.shufflePioche();
    }
};


int main() {
    Partie partie;
    partie.Jouer();
    return 0;
}