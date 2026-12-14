#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    std::vector<std::string> calcules; // dans l'ordre de première apparition
    std::map<std::string, int> endroits;
    std::set<std::string> offres;
    int appels = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        if (!ligne.empty() && ligne.back() == '\r')
            ligne.pop_back();

        std::istringstream mots(ligne);
        std::string premier, verbe, nom;
        if (!(mots >> premier))
            continue;

        if (premier == "OFFRE")
        {
            if (mots >> nom)
                offres.insert(nom);
            continue;
        }

        if (!(mots >> verbe >> nom))
            continue;

        if (verbe == "CALCULE")
        {
            if (endroits[nom]++ == 0)
                calcules.push_back(nom);
        }
        else if (verbe == "APPELLE")
        {
            ++appels;
        }
    }

    // Les offres ne sont jugées qu'ici : une ligne OFFRE peut venir après les calculs.
    int manques = 0, doublons = 0;
    std::string premierManque = "AUCUN";
    int plusRepandu = 0;
    for (const std::string& nom : calcules)
    {
        const int k = endroits[nom];
        if (offres.count(nom))
        {
            ++doublons;
            std::cout << nom << " DOUBLON " << k << '\n';
            continue;
        }

        ++manques;
        std::cout << nom << " MANQUE " << k << '\n';
        // Strictement plus : à égalité, le premier apparu garde la place.
        if (k > plusRepandu)
        {
            plusRepandu = k;
            premierManque = nom;
        }
    }

    std::cout << "APPELS " << appels << '\n';
    std::cout << "MANQUES " << manques << '\n';
    std::cout << "DOUBLONS " << doublons << '\n';
    std::cout << "PREMIER_MANQUE " << premierManque << '\n';
    return 0;
}
