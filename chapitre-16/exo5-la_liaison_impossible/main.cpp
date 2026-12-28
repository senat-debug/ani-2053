#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Noeud
{
    std::map<std::string, std::string> entrees; // prise -> type
    std::map<std::string, std::string> sorties;
};

struct Lien
{
    std::string source;
    std::string sortie;
    bool fautif;
};

// Une entrée n'a qu'une source : le lien est rangé sous (noeud cible, entrée).
using Liens = std::map<std::pair<std::string, std::string>, Lien>;

static bool CheminExiste(const Liens& liens, const std::string& depart, const std::string& arrivee)
{
    std::set<std::string> vus = {depart};
    std::vector<std::string> aVisiter = {depart};
    while (!aVisiter.empty())
    {
        const std::string courant = aVisiter.back();
        aVisiter.pop_back();
        if (courant == arrivee)
            return true;
        for (const auto& lien : liens)
        {
            const std::string& cible = lien.first.first;
            if (lien.second.source == courant && vus.insert(cible).second)
                aVisiter.push_back(cible);
        }
    }
    return false;
}

int main()
{
    std::string politique;
    std::cin >> politique;

    std::vector<std::string> ordreDeclaration;
    std::map<std::string, Noeud> noeuds;
    std::set<std::pair<std::string, std::string>> conversions;
    Liens liens;

    std::string commande;
    while (std::cin >> commande)
    {
        if (commande == "NOEUD")
        {
            std::string nom;
            std::cin >> nom;
            if (noeuds.count(nom) == 0)
                ordreDeclaration.push_back(nom);
            noeuds[nom];
        }
        else if (commande == "ENTREE" || commande == "SORTIE")
        {
            std::string noeud, prise, type;
            std::cin >> noeud >> prise >> type;
            auto it = noeuds.find(noeud);
            if (it == noeuds.end())
                continue;
            if (commande == "ENTREE")
                it->second.entrees[prise] = type;
            else
                it->second.sorties[prise] = type;
        }
        else if (commande == "CONVERSION")
        {
            std::string de, vers;
            std::cin >> de >> vers;
            conversions.insert({de, vers});
        }
        else if (commande == "LIER")
        {
            std::string a, sortie, b, entree;
            std::cin >> a >> sortie >> b >> entree;
            std::cout << "LIER " << a << ' ' << sortie << ' ' << b << ' ' << entree << ' ';

            if (noeuds.count(a) == 0 || noeuds.count(b) == 0)
            {
                std::cout << "REFUSE NOEUD_INCONNU\n";
                continue;
            }
            if (a == b)
            {
                std::cout << "REFUSE MEME_NOEUD\n";
                continue;
            }

            const Noeud& origine = noeuds[a];
            const Noeud& cible = noeuds[b];
            auto priseSortie = origine.sorties.find(sortie);
            auto priseEntree = cible.entrees.find(entree);
            if (priseSortie == origine.sorties.end() || priseEntree == cible.entrees.end())
            {
                const bool aRebours = (priseSortie == origine.sorties.end() && origine.entrees.count(sortie))
                                   || (priseEntree == cible.entrees.end() && cible.sorties.count(entree));
                std::cout << (aRebours ? "REFUSE SENS\n" : "REFUSE PRISE_INCONNUE\n");
                continue;
            }

            const std::string& typeSortie = priseSortie->second;
            const std::string& typeEntree = priseEntree->second;
            const bool fautif = typeSortie != typeEntree && conversions.count({typeSortie, typeEntree}) == 0;
            if (fautif && politique == "EMPECHER")
            {
                std::cout << "REFUSE TYPE\n";
                continue;
            }
            if (CheminExiste(liens, b, a))
            {
                std::cout << "REFUSE BOUCLE\n";
                continue;
            }

            const bool remplace = liens.count({b, entree}) > 0;
            liens[{b, entree}] = {a, sortie, fautif};
            std::cout << (fautif && politique == "SIGNALER" ? "ROUGE" : "ACCEPTE");
            std::cout << (remplace ? " REMPLACE\n" : "\n");
        }
    }

    int fautifs = 0;
    for (const auto& lien : liens)
    {
        if (lien.second.fautif)
            ++fautifs;
    }

    // Les passes suivent l'ordre de déclaration ; l'absence de boucle garantit qu'elles finissent.
    std::vector<std::string> ordre;
    std::set<std::string> ecrits;
    while (ordre.size() < ordreDeclaration.size())
    {
        for (const std::string& nom : ordreDeclaration)
        {
            if (ecrits.count(nom))
                continue;
            bool pret = true;
            for (const auto& lien : liens)
            {
                if (lien.first.first == nom && ecrits.count(lien.second.source) == 0)
                    pret = false;
            }
            if (pret)
            {
                ordre.push_back(nom);
                ecrits.insert(nom);
            }
        }
    }

    std::cout << "LIENS " << liens.size() << '\n';
    std::cout << "FAUTIFS " << fautifs << '\n';
    std::cout << "SIGNALES " << (politique == "SIGNALER" ? fautifs : 0) << '\n';
    std::cout << "ORDRE";
    if (ordre.empty())
        std::cout << " AUCUN";
    for (const std::string& nom : ordre)
        std::cout << ' ' << nom;
    std::cout << '\n';
    std::cout << "EXECUTION " << (fautifs > 0 ? "ECHEC" : "OK") << '\n';
    return 0;
}
