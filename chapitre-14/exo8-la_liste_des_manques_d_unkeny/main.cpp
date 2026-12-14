#include <iostream>
#include <string>
#include <vector>

int main()
{
    // Dans l'ordre d'affichage imposé.
    const char* const verdicts[4] = { "MAINTENANT", "DECOUPER", "EN_PASSANT", "JAMAIS" };
    std::vector<std::string> manques[4];

    long long offerts = 0, dettes = 0, ecartes = 0;

    long long n = 0;
    std::cin >> n;
    for (long long i = 0; i < n; ++i)
    {
        std::string genre, nom;
        if (!(std::cin >> genre >> nom))
            break;

        if (genre == "QUESTION")
        {
            std::string reponse, valeur, prix;
            if (!(std::cin >> reponse >> valeur >> prix))
                break;

            // Ce que le moteur permet déjà n'est pas classé.
            if (reponse == "OUI")
            {
                ++offerts;
                continue;
            }

            const int verdict = (valeur == "FORTE" ? 0 : 2) + (prix == "ELEVE" ? 1 : 0);
            manques[verdict].push_back(nom);
        }
        else if (genre == "DETTE")
        {
            ++dettes;
        }
        else
        {
            ++ecartes;
        }
    }

    long long total = 0;
    for (int v = 0; v < 4; ++v)
    {
        total += static_cast<long long>(manques[v].size());
        for (const std::string& nom : manques[v])
            std::cout << nom << ' ' << verdicts[v] << '\n';
    }

    const char* liste = "DECIDEE";
    if (total == 0)
        liste = "VIDE";
    else if (total >= 3 && manques[3].empty())
        liste = "SANS_REFUS";

    std::cout << "OFFERTS " << offerts << '\n';
    std::cout << "MANQUES " << total << '\n';
    std::cout << "DETTES " << dettes << '\n';
    std::cout << "ECARTES " << ecartes << '\n';
    std::cout << "LISTE " << liste << '\n';
    return 0;
}
