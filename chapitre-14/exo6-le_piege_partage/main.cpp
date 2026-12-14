#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Piege
{
    std::set<std::string> applications;
    long long commentaires = 0;
    bool aUneCorrection = false;
    std::string endroit;
    long long appelants = 0;
};

int main()
{
    std::map<std::string, Piege> pieges;
    std::vector<std::string> ordre;

    long long n = 0;
    std::cin >> n;
    for (long long i = 0; i < n; ++i)
    {
        std::string application, lieu, etiquette;
        if (!(std::cin >> application >> lieu >> etiquette))
            break;

        if (pieges.find(etiquette) == pieges.end())
            ordre.push_back(etiquette);
        Piege& piege = pieges[etiquette];
        piege.applications.insert(application);
        ++piege.commentaires;
    }

    long long m = 0;
    std::cin >> m;
    for (long long i = 0; i < m; ++i)
    {
        std::string etiquette, endroit;
        long long appelants = 0;
        if (!(std::cin >> etiquette >> endroit >> appelants))
            break;

        // Une étiquette absente des commentaires n'a aucun piège à corriger.
        auto trouve = pieges.find(etiquette);
        if (trouve == pieges.end())
            continue;

        // Inférieur strict : à égalité, la première correction donnée reste.
        Piege& piege = trouve->second;
        if (!piege.aUneCorrection || appelants < piege.appelants)
        {
            piege.aUneCorrection = true;
            piege.endroit = endroit;
            piege.appelants = appelants;
        }
    }

    long long bibliotheque = 0, locaux = 0, commentairesEvites = 0, casseTotal = 0;
    for (const std::string& etiquette : ordre)
    {
        const Piege& piege = pieges[etiquette];
        const std::size_t k = piege.applications.size();

        if (k < 2)
        {
            ++locaux;
            std::cout << etiquette << " LOCAL " << k << '\n';
            continue;
        }

        ++bibliotheque;
        commentairesEvites += piege.commentaires;
        std::cout << etiquette << " BIBLIOTHEQUE " << k << " CORRIGER ";
        if (piege.aUneCorrection)
        {
            casseTotal += piege.appelants;
            std::cout << piege.endroit << " CASSE " << piege.appelants << '\n';
        }
        else
        {
            std::cout << "AUCUN\n";
        }
    }

    std::cout << "BIBLIOTHEQUE " << bibliotheque << '\n';
    std::cout << "LOCAUX " << locaux << '\n';
    std::cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
    std::cout << "CASSE_TOTAL " << casseTotal << '\n';
    return 0;
}
