#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct Besoin {
    std::string nom;
    std::string moment;
};

int main() {
    std::vector<Besoin> besoins;
    std::set<std::string> livres;
    std::vector<std::string> seance;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream flux(ligne);
        std::string mot;
        if (!(flux >> mot)) {
            continue;
        }
        if (mot == "BESOIN") {
            Besoin b;
            flux >> b.nom >> b.moment;
            besoins.push_back(b);
        } else if (mot == "LIVRE") {
            std::string nom;
            flux >> nom;
            livres.insert(nom);
        } else if (mot == "SEANCE") {
            std::string action;
            while (flux >> action) {
                seance.push_back(action);
            }
        }
    }

    std::vector<std::string> moments;
    moments.push_back("LANCEMENT");
    moments.insert(moments.end(), seance.begin(), seance.end());

    std::set<std::string> dossier = livres;
    int essais = 0;
    int ajoutes = 0;
    bool ok = false;
    while (!ok) {
        ++essais;
        ok = true;
        for (const std::string& moment : moments) {
            for (const Besoin& b : besoins) {
                if (b.moment == moment && dossier.count(b.nom) == 0) {
                    std::cout << "ESSAI " << essais << ' ' << moment << " MANQUE " << b.nom << '\n';
                    dossier.insert(b.nom);
                    ++ajoutes;
                    ok = false;
                    break;
                }
            }
            if (!ok) {
                break;
            }
        }
    }
    std::cout << "ESSAI " << essais << " OK\n";

    std::set<std::string> essayes(moments.begin(), moments.end());
    std::vector<std::string> risques;
    std::set<std::string> dejaVus;
    for (const Besoin& b : besoins) {
        if (essayes.count(b.moment) == 0 && livres.count(b.nom) == 0
            && dejaVus.insert(b.nom).second) {
            risques.push_back(b.nom);
        }
    }

    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "AJOUTES " << ajoutes << '\n';
    std::cout << "RISQUES";
    if (risques.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& nom : risques) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';
    return 0;
}
