#include <cstdint>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

// Rejoue NkRefHistorique sur un document réduit à un entier.
// Une annulation remet le dernier geste à 0 : si le glisser continue,
// son AVANT suivant ouvre un geste nouveau au lieu de fusionner.
struct Historique
{
    std::uint64_t profondeur = 1;
    std::deque<std::int64_t> passe;
    std::vector<std::int64_t> futur;
    std::int64_t dernierGeste = 0;

    std::uint64_t empiles = 0;
    std::uint64_t fusionnes = 0;
    std::uint64_t oublies = 0;

    void avant(std::int64_t valeur, std::int64_t geste)
    {
        if (geste != 0 && geste == dernierGeste && !passe.empty())
        {
            ++fusionnes;
            return;
        }
        dernierGeste = geste;
        passe.push_back(valeur);
        ++empiles;
        futur.clear();
        while (passe.size() > profondeur)
        {
            passe.pop_front();
            ++oublies;
        }
    }

    bool annuler(std::int64_t &valeur)
    {
        if (passe.empty())
            return false;
        futur.push_back(valeur);
        valeur = passe.back();
        passe.pop_back();
        dernierGeste = 0;
        return true;
    }

    bool refaire(std::int64_t &valeur)
    {
        if (futur.empty())
            return false;
        passe.push_back(valeur);
        valeur = futur.back();
        futur.pop_back();
        dernierGeste = 0;
        return true;
    }

    void vider()
    {
        passe.clear();
        futur.clear();
        dernierGeste = 0;
    }
};

int main()
{
    Historique historique;
    std::int64_t valeur = 0;
    std::cin >> historique.profondeur >> valeur;

    std::string ordre;
    while (std::cin >> ordre)
    {
        if (ordre == "AVANT")
        {
            std::int64_t geste = 0;
            std::cin >> geste;
            historique.avant(valeur, geste);
        }
        else if (ordre == "POSER")
        {
            std::cin >> valeur;
        }
        else if (ordre == "FIN")
        {
            historique.dernierGeste = 0;
        }
        else if (ordre == "ANNULER" || ordre == "REFAIRE")
        {
            const bool fait = ordre == "ANNULER" ? historique.annuler(valeur)
                                                 : historique.refaire(valeur);
            std::cout << ordre << ' ';
            if (fait)
                std::cout << valeur << '\n';
            else
                std::cout << "RIEN\n";
        }
        else if (ordre == "VIDER")
        {
            historique.vider();
        }
    }

    std::cout << "VALEUR " << valeur << '\n';
    std::cout << "PASSES " << historique.passe.size() << '\n';
    std::cout << "FUTURS " << historique.futur.size() << '\n';
    std::cout << "EMPILES " << historique.empiles << '\n';
    std::cout << "FUSIONNES " << historique.fusionnes << '\n';
    std::cout << "OUBLIES " << historique.oublies << '\n';
    return 0;
}
