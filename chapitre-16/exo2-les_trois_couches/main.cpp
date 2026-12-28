#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Ligne
{
    std::string genre;
    std::string a;
    std::string b;
};

int main()
{
    // Toute l'entrée d'abord : une déclaration peut suivre la ligne qui la nomme.
    std::map<std::string, int> coucheDe;
    std::vector<Ligne> aJuger;
    std::string genre;
    while (std::cin >> genre)
    {
        std::string a, b;
        std::cin >> a >> b;
        if (genre == "COMPOSANT")
            coucheDe[a] = std::stoi(b);
        else
            aJuger.push_back({genre, a, b});
    }

    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;
    std::vector<std::string> aRevoir;
    for (const Ligne& l : aJuger)
    {
        std::string verdict = "OK";
        const bool aConnu = coucheDe.count(l.a) > 0;
        if (l.genre == "UTILISE")
        {
            if (!aConnu || coucheDe.count(l.b) == 0)
                verdict = "INCONNU";
            else if (coucheDe[l.a] < coucheDe[l.b])
                verdict = "MONTEE";
        }
        else
        {
            if (!aConnu)
                verdict = "INCONNU";
            else if (coucheDe[l.a] != 3)
                verdict = "GARDE_FOU";
        }

        if (verdict == "INCONNU")
            ++inconnus;
        else if (verdict == "MONTEE")
            ++montees;
        else if (verdict == "GARDE_FOU")
            ++gardeFou;

        if (verdict == "MONTEE" || verdict == "GARDE_FOU")
        {
            bool dejaCite = false;
            for (const std::string& nom : aRevoir)
                dejaCite = dejaCite || nom == l.a;
            if (!dejaCite)
                aRevoir.push_back(l.a);
        }
        std::cout << l.genre << ' ' << l.a << ' ' << l.b << ' ' << verdict << '\n';
    }

    int parCouche[4] = {0, 0, 0, 0};
    for (const auto& composant : coucheDe)
    {
        if (composant.second >= 1 && composant.second <= 3)
            ++parCouche[composant.second];
    }

    std::cout << "COUCHE1 " << parCouche[1] << '\n';
    std::cout << "COUCHE2 " << parCouche[2] << '\n';
    std::cout << "COUCHE3 " << parCouche[3] << '\n';
    std::cout << "MONTEES " << montees << '\n';
    std::cout << "GARDE_FOU " << gardeFou << '\n';
    std::cout << "INCONNUS " << inconnus << '\n';
    std::cout << "A_REVOIR";
    if (aRevoir.empty())
        std::cout << " AUCUN";
    for (const std::string& nom : aRevoir)
        std::cout << ' ' << nom;
    std::cout << '\n';
    return 0;
}
