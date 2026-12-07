#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    std::vector<std::string> declares;
    std::set<std::string> dejaDeclares;
    std::map<std::string, std::string> premiereEcriture;
    std::set<std::string> lusDirectement;
    std::multimap<std::string, std::string> gettersDuMembre;
    std::set<std::string> appeles;
    int ignores = 0;

    // Les lignes arrivent dans n'importe quel ordre : on note tout, on ne tranche qu'à la fin.
    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        std::istringstream mots(ligne);
        std::string lieu, genre, nom;
        if (!(mots >> lieu >> genre))
            continue;

        if (genre == "COMMENTE")
            ++ignores;
        else if (genre == "DECL")
        {
            mots >> nom;
            if (dejaDeclares.insert(nom).second)
                declares.push_back(nom);
        }
        else if (genre == "ECRIT")
        {
            mots >> nom;
            // emplace ne remplace pas : seule la première écriture de l'entrée reste.
            premiereEcriture.emplace(nom, lieu);
        }
        else if (genre == "LU")
        {
            mots >> nom;
            lusDirectement.insert(nom);
        }
        else if (genre == "GETTER")
        {
            std::string membre;
            mots >> nom >> membre;
            gettersDuMembre.emplace(membre, nom);
        }
        else if (genre == "APPEL")
        {
            mots >> nom;
            appeles.insert(nom);
        }
    }

    int morts = 0;
    for (const std::string& membre : declares)
    {
        auto ecriture = premiereEcriture.find(membre);
        if (ecriture == premiereEcriture.end())
        {
            std::cout << membre << " JAMAIS_ECRIT\n";
            continue;
        }

        // Un getter ne lit rien tant que personne ne l'appelle.
        bool lu = lusDirectement.count(membre) > 0;
        auto getters = gettersDuMembre.equal_range(membre);
        for (auto it = getters.first; it != getters.second && !lu; ++it)
            lu = appeles.count(it->second) > 0;

        if (lu)
            std::cout << membre << " VIVANT\n";
        else
        {
            std::cout << membre << " MORT " << ecriture->second << '\n';
            ++morts;
        }
    }

    std::cout << "MORTS " << morts << '\n';
    std::cout << "IGNORES " << ignores << '\n';
    return 0;
}
