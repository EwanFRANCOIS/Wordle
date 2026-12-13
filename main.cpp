// === PROJET WORDLE ===
/*
    Le but est de trouver un mot francais ou anglais de 5 lettres.
    Le mot est pris aléatoirement dans une liste de mots puis le joueur doit taper lettre par lettre pour le découvrir

    == REGLE ==
    Le joueur à droit à un total de 5 tentatives avant de perdre
    Si le joueur trouve une lettre qui est dans le mot, alors celle-ci devient jaune.
    Si le joueur trouve une lettre qui est dans le mot à la bonne position, celle-ci devient verte.
    Si le joueur trouve une lettre qui n'est pas dans le mot, celle-ci reste grisée.
*/

#include <iostream>
#include <fstream>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

int main() {
    // Correction de bug pour l'affichage des couleurs
    #ifdef _WIN32
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        GetConsoleMode(h, &mode);
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    #endif

    srand(time(0));

    vector<string> listeMots;
    string mots;

    // Initialisation du fichier
    ifstream fichier("FrenchWordsList");

    if (!fichier.is_open()) {
        cerr << "Erreur lors de l'ouverture du fichier" << endl;
        return -1;
    }

    while (fichier >> mots) {
        listeMots.push_back(mots); // On met tout les mots la liste dans le vecteur
    }

    string motAleatoire = listeMots[rand() % listeMots.size()];

    // Debut du jeu
    cout << "=== WORDLE ===" << endl;
    string motJoueur;
    bool partieEnCours = true;

    // Mettre le mot aleatoire dans un tableau de character
    vector<char> caracMot(motAleatoire.begin(), motAleatoire.end());
    int tries = 0;

    while (partieEnCours) {
        cout << "Entrez les lettres : ";
        cin >> motJoueur;


        if (motJoueur.size() != 5) {
            cout << "Erreur, le mot ne fait pas 5 lettres" << endl;
            continue;
        }

        // On parcours les 5 lettres que le joueurs a mis puis on fait le corps du wordle
        for (int i = 0; i < motJoueur.size(); i++) {
            // La lettre est dans le mot à la bonne position
            if (motJoueur[i] == caracMot[i]) {
                // VERT
                cout << "\033[32m" << motJoueur[i] << "\033[0m" << " ";
            }

            // La lettre est dans le mot mais n'est pas à la bonne position
            else if (motAleatoire.find(motJoueur[i]) != string::npos) {
                // JAUNE
                cout << "\033[33m" << motJoueur[i] << "\033[0m" << " ";
            }

            // La lettre n'est pas dans le mot
            else if (motJoueur[i] != caracMot[i]) {
                // GRIS
                cout << "\033[90m" << motJoueur[i] << "\033[0m" << " ";
            }
        }

        cout << endl;
        tries ++;

        if (motJoueur == motAleatoire) {
            cout << "Bien joue ! Vous avez trouve le mot !" << endl;
            partieEnCours = false;
        }
        else if (tries == 5) {
            cout << "Perdu ! Le mot etait : " << motAleatoire << endl;
            partieEnCours = false;
        }
        else {
            cout << "Il vous reste " << 5 - tries << " tentative(s)." << endl;
        }
    }
    return 0;
}