#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Fichier
{
    std::string nom;
    std::string lieu;
    long long lignes = 0;
    std::vector<int> inclus;
    bool estInclus = false;
};

// Lignes du fichier et de tout ce qu'il atteint, chaque fichier compté une fois.
long long lignesAvecInclusions(const std::vector<Fichier>& fichiers, int depart)
{
    std::vector<bool> vu(fichiers.size(), false);
    std::vector<int> aVisiter{depart};
    vu[depart] = true;
    long long total = 0;
    while (!aVisiter.empty())
    {
        const int courant = aVisiter.back();
        aVisiter.pop_back();
        total += fichiers[courant].lignes;
        for (int suivant : fichiers[courant].inclus)
        {
            if (!vu[suivant])
            {
                vu[suivant] = true;
                aVisiter.push_back(suivant);
            }
        }
    }
    return total;
}

int main()
{
    int n = 0;
    std::cin >> n;
    std::vector<Fichier> fichiers(n);
    std::map<std::string, int> indiceParNom;
    for (int i = 0; i < n; ++i)
    {
        std::cin >> fichiers[i].nom >> fichiers[i].lieu >> fichiers[i].lignes;
        indiceParNom[fichiers[i].nom] = i;
    }

    int m = 0;
    std::cin >> m;
    for (int i = 0; i < m; ++i)
    {
        std::string a, b;
        std::cin >> a >> b;
        const int ia = indiceParNom[a];
        const int ib = indiceParNom[b];
        fichiers[ia].inclus.push_back(ib);
        fichiers[ib].estInclus = true;
    }

    long long total = 0;
    long long entrees = 0;
    std::string commencerPar = "AUCUN";
    long long plusGrandAvec = -1;
    for (const Fichier& f : fichiers)
        total += f.lignes;

    for (int i = 0; i < n; ++i)
    {
        if (fichiers[i].estInclus)
            continue;
        const long long avec = lignesAvecInclusions(fichiers, i);
        std::cout << fichiers[i].nom << " SEUL " << fichiers[i].lignes << " AVEC " << avec << '\n';
        entrees += fichiers[i].lignes;
        // Strictement plus grand : à égalité, le premier point d'entrée garde sa place.
        if (avec > plusGrandAvec)
        {
            plusGrandAvec = avec;
            commencerPar = fichiers[i].nom;
        }
    }

    std::vector<std::string> lieux;
    std::map<std::string, long long> lignesParLieu;
    for (const Fichier& f : fichiers)
    {
        if (lignesParLieu.find(f.lieu) == lignesParLieu.end())
            lieux.push_back(f.lieu);
        lignesParLieu[f.lieu] += f.lignes;
    }
    for (const std::string& lieu : lieux)
        std::cout << "LIEU " << lieu << ' ' << lignesParLieu[lieu] << '\n';

    const long long part = (plusGrandAvec >= 0 && total > 0) ? 100 * plusGrandAvec / total : 0;
    std::cout << "TOTAL " << total << '\n';
    std::cout << "ENTREES " << entrees << '\n';
    std::cout << "CACHEES " << total - entrees << '\n';
    std::cout << "COMMENCER_PAR " << commencerPar << '\n';
    std::cout << "PART " << part << '\n';
    return 0;
}
