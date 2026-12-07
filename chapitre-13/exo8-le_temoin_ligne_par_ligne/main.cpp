#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Ligne
{
    std::string auteur;
    std::vector<int> dependances;
    std::string texte;
};

// Une ligne lue avec getline, sans le '\r' qu'un fichier Windows laisse au bout.
bool lireLigne(std::string& ligne)
{
    if (!std::getline(std::cin, ligne))
        return false;
    if (!ligne.empty() && ligne.back() == '\r')
        ligne.pop_back();
    return true;
}

int main()
{
    std::string ligne, mot;
    lireLigne(ligne);
    std::istringstream entete(ligne);
    int r = 0;
    entete >> mot >> r;
    std::vector<int> defaut(r);
    for (int& l : defaut)
        entete >> l;

    lireLigne(ligne);
    const int n = std::stoi(ligne);

    std::vector<Ligne> programme(n + 1);
    for (int i = 1; i <= n && lireLigne(ligne); ++i)
    {
        std::istringstream flux(ligne);
        int k = 0, d = 0;
        flux >> k >> programme[k].auteur >> d;
        programme[k].dependances.resize(d);
        for (int& dep : programme[k].dependances)
            flux >> dep;

        // Le texte se prend tel quel dans la ligne, pour garder ses espaces intérieures.
        std::string reste;
        std::getline(flux, reste);
        const size_t debut = reste.find_first_not_of(" \t");
        programme[k].texte = debut == std::string::npos ? "" : reste.substr(debut);
    }

    std::vector<bool> gardee(n + 1, true);
    int essais = 0, refus = 0;
    std::vector<int> decisives;

    for (int k = n; k >= 1; --k)
    {
        ++essais;
        gardee[k] = false;

        // La compilation d'abord : une ligne gardée ne peut dépendre d'aucune ligne enlevée.
        bool compile = true;
        for (int j = 1; j <= n && compile; ++j)
            if (gardee[j])
                for (int dep : programme[j].dependances)
                    if (!gardee[dep])
                        compile = false;

        if (!compile)
        {
            gardee[k] = true;
            ++refus;
            continue;
        }

        const bool defautPresent =
            std::all_of(defaut.begin(), defaut.end(), [&](int l) { return gardee[l]; });
        if (!defautPresent)
        {
            gardee[k] = true;
            decisives.push_back(k);
        }
    }

    int lignes = 0;
    for (int k = 1; k <= n; ++k)
        if (gardee[k])
        {
            std::cout << k;
            if (!programme[k].texte.empty())
                std::cout << ' ' << programme[k].texte;
            std::cout << '\n';
            ++lignes;
        }

    // Les essais vont de la dernière ligne à la première : l'ordre croissant est l'inverse.
    std::reverse(decisives.begin(), decisives.end());

    std::cout << "LIGNES " << lignes << '\n';
    std::cout << "ESSAIS " << essais << '\n';
    std::cout << "REFUS " << refus << '\n';
    std::cout << "DECISIVES";
    for (int k : decisives)
        std::cout << ' ' << k;
    std::cout << '\n';

    // Le verdict ne regarde que les décisives ; la première rencontrée en croissant est la plus petite.
    int coupable = 0;
    for (int k : decisives)
        if (programme[k].auteur == "APP")
        {
            coupable = k;
            break;
        }

    if (coupable > 0)
        std::cout << "VERDICT REGARDEZ_LIGNE " << coupable << '\n';
    else
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    return 0;
}
