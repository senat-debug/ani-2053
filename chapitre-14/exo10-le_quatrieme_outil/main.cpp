#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Pas
{
    int minute;
    std::string action;
};

int main()
{
    // Le journal entier jusqu'à FIN : la durée d'une ligne dépend de la suivante,
    // et SOURCE_AVANT_CARTE de la première CARTE, qui peut venir plus tard.
    std::vector<Pas> journal;
    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        if (!ligne.empty() && ligne.back() == '\r')
            ligne.pop_back();

        std::istringstream mots(ligne);
        Pas pas;
        if (!(mots >> pas.minute >> pas.action))
            continue;

        journal.push_back(pas);
        if (pas.action == "FIN")
            break;
    }

    const std::vector<std::string> quatrePas = {"MESURE", "CARTE", "LISTE", "PROPOSITION"};

    std::map<std::string, int> durees;
    std::map<std::string, std::size_t> premiereFois;
    int sourceAvantCarte = 0;
    bool carteVue = false;
    for (std::size_t i = 0; i + 1 < journal.size(); ++i)
    {
        const std::string& action = journal[i].action;
        const int duree = journal[i + 1].minute - journal[i].minute;

        durees[action] += duree;
        if (!premiereFois.count(action))
            premiereFois[action] = i;

        if (action == "CARTE")
            carteVue = true;
        else if (action == "SOURCE" && !carteVue)
            sourceAvantCarte += duree;
    }

    int livrables = 0;
    for (const std::string& nom : quatrePas)
        if (premiereFois.count(nom))
            ++livrables;

    const int temps = journal.empty() ? 0 : journal.back().minute - journal.front().minute;

    std::string verdict;
    if (livrables < 4)
        verdict = "INCOMPLET";
    else if (!(premiereFois["MESURE"] < premiereFois["CARTE"]
               && premiereFois["CARTE"] < premiereFois["LISTE"]
               && premiereFois["LISTE"] < premiereFois["PROPOSITION"]))
        verdict = "DESORDRE";
    else if (sourceAvantCarte > 0)
        verdict = "SOURCE_TROP_TOT";
    // 120 minutes pile tiennent encore dans les deux heures.
    else if (temps > 120)
        verdict = "HORS_TEMPS";
    else
        verdict = "METHODE_TENUE";

    for (const std::string& nom : quatrePas)
        std::cout << nom << ' ' << durees[nom] << '\n';
    std::cout << "SOURCE " << durees["SOURCE"] << '\n';
    std::cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << '\n';
    std::cout << "LIVRABLES " << livrables << '\n';
    std::cout << "TEMPS " << temps << '\n';
    std::cout << "VERDICT " << verdict << '\n';
    return 0;
}
