#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::string mot;
    long long couts[4] = {0, 0, 0, 0};
    int n = 0;
    std::cin >> mot >> couts[0] >> couts[1] >> couts[2] >> couts[3] >> n;

    long long chezVous = 0, enDessous = 0, total = 0;
    std::vector<std::string> plusDUneHeure;

    for (int i = 0; i < n; ++i)
    {
        std::string nom, arrive, lu, ailleurs, temoin;
        // Les quatre réponses sont lues même quand une question précédente a tranché.
        std::cin >> nom >> mot >> arrive >> mot >> lu >> mot >> ailleurs >> mot >> temoin;

        int questions;
        bool enBas;
        if (arrive == "NON")
        {
            questions = 1;
            enBas = false;
        }
        else if (lu == "NON")
        {
            questions = 2;
            enBas = true;
        }
        else if (ailleurs == "ECHOUE")
        {
            questions = 3;
            enBas = true;
        }
        else
        {
            // MARCHE ou PERSONNE ne tranchent pas : seul le témoin décide.
            questions = 4;
            enBas = temoin == "REPRODUIT";
        }

        long long minutes = 0;
        for (int q = 0; q < questions; ++q)
            minutes += couts[q];

        std::cout << nom << (enBas ? " EN_DESSOUS " : " CHEZ_VOUS ") << questions << ' ' << minutes << '\n';
        if (enBas)
            ++enDessous;
        else
            ++chezVous;
        total += minutes;
        if (minutes > 60)
            plusDUneHeure.push_back(nom);
    }

    std::cout << "CHEZ_VOUS " << chezVous << '\n';
    std::cout << "EN_DESSOUS " << enDessous << '\n';
    std::cout << "MINUTES " << total << '\n';
    std::cout << "PLUS_D_UNE_HEURE";
    if (plusDUneHeure.empty())
        std::cout << " AUCUN";
    for (const std::string& nom : plusDUneHeure)
        std::cout << ' ' << nom;
    std::cout << '\n';
    return 0;
}
