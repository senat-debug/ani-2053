#include <algorithm>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Correction {
    std::string nom;
    int valeur;
    int cout;
    int place;
};

void afficher(const std::string& titre, const std::vector<std::string>& noms) {
    std::cout << titre;
    if (noms.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& nom : noms) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';
}

int main() {
    std::map<std::string, int> compte;
    int notes = 0;
    std::string premiereAnnulation = "AUCUNE";
    std::vector<std::string> graves;
    std::vector<Correction> corrections;
    std::map<std::string, std::size_t> index;

    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream flux(ligne);
        std::string heure, genre, nom;
        int secondes = 0, valeur = 0, minutes = 0;
        if (!(flux >> heure >> genre >> secondes >> valeur >> minutes >> nom)) {
            continue;
        }
        if (genre == "HESITATION" && secondes < 3) {
            continue;
        }

        ++notes;
        ++compte[genre];
        if (genre == "ANNULATION" && premiereAnnulation == "AUCUNE") {
            premiereAnnulation = heure;
        }
        if (genre == "ABANDON") {
            graves.push_back(nom);
        }

        auto trouve = index.find(nom);
        if (trouve == index.end()) {
            index[nom] = corrections.size();
            corrections.push_back({nom, valeur, minutes, static_cast<int>(corrections.size())});
        } else {
            Correction& c = corrections[trouve->second];
            c.valeur = std::max(c.valeur, valeur);
        }
    }

    std::vector<std::string> jourMeme;
    std::vector<Correction> ensuite;
    for (const Correction& c : corrections) {
        if (c.cout <= 5) {
            jourMeme.push_back(c.nom);
        } else {
            ensuite.push_back(c);
        }
    }
    std::sort(ensuite.begin(), ensuite.end(), [](const Correction& a, const Correction& b) {
        if (a.valeur != b.valeur) {
            return a.valeur > b.valeur;
        }
        if (a.cout != b.cout) {
            return a.cout < b.cout;
        }
        return a.place < b.place;
    });
    std::vector<std::string> nomsEnsuite;
    for (const Correction& c : ensuite) {
        nomsEnsuite.push_back(c.nom);
    }

    std::cout << "NOTES " << notes << '\n';
    std::cout << "HESITATIONS " << compte["HESITATION"] << '\n';
    std::cout << "QUESTIONS " << compte["QUESTION"] << '\n';
    std::cout << "CONTOURNEMENTS " << compte["CONTOURNEMENT"] << '\n';
    std::cout << "NON_ESSAYES " << compte["NON_ESSAYE"] << '\n';
    std::cout << "ABANDONS " << compte["ABANDON"] << '\n';
    std::cout << "ANNULATIONS " << compte["ANNULATION"] << '\n';
    std::cout << "PREMIERE_ANNULATION " << premiereAnnulation << '\n';
    afficher("LE_PLUS_GRAVE", graves);
    afficher("JOUR_MEME", jourMeme);
    afficher("ENSUITE", nomsEnsuite);
    return 0;
}
