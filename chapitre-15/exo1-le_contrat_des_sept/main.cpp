#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main()
{
    // Le contrat se lit par couple : un format connu peut se taire sur une autre propriété.
    int n = 0;
    std::cin >> n;
    std::map<std::string, std::string> contrat;
    for (int i = 0; i < n; ++i)
    {
        std::string format, propriete, etat;
        std::cin >> format >> propriete >> etat;
        contrat[format + ' ' + propriete] = etat;
    }

    int m = 0;
    std::cin >> m;
    int portees = 0, definitives = 0, revisables = 0, muettes = 0;
    std::vector<std::string> aDocumenter;
    for (int i = 0; i < m; ++i)
    {
        std::string format, propriete;
        std::cin >> format >> propriete;
        const std::string couple = format + ' ' + propriete;

        std::string verdict;
        const auto trouve = contrat.find(couple);
        if (trouve == contrat.end())
        {
            verdict = "MUET";
            ++muettes;
            if (std::find(aDocumenter.begin(), aDocumenter.end(), format) == aDocumenter.end())
                aDocumenter.push_back(format);
        }
        else if (trouve->second == "LU")
        {
            verdict = "PORTE";
            ++portees;
        }
        else if (trouve->second == "FORMAT_NON")
        {
            // Ce que le format ne sait pas dire ne sortira jamais du fichier.
            verdict = "PERDU_DEFINITIF";
            ++definitives;
        }
        else
        {
            // CHARGEUR_NON : le format le porte, la lecture reste à écrire.
            verdict = "PERDU_REVISABLE";
            ++revisables;
        }
        std::cout << couple << ' ' << verdict << '\n';
    }

    std::cout << "PORTEES " << portees << '\n';
    std::cout << "DEFINITIVES " << definitives << '\n';
    std::cout << "REVISABLES " << revisables << '\n';
    std::cout << "MUETTES " << muettes << '\n';
    std::cout << "A_DOCUMENTER";
    if (aDocumenter.empty())
        std::cout << " AUCUN";
    for (const std::string& format : aDocumenter)
        std::cout << ' ' << format;
    std::cout << '\n';
    return 0;
}
