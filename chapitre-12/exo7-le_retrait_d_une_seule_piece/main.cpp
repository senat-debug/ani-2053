#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Modification
{
    std::string nom;
    int lignes = 0;
    int contacts = 0;
    int touchees = 0;

    int Risque() const { return contacts + touchees; }
};

int main()
{
    std::vector<Modification> modifications;
    bool existant = false;
    bool dansFichier = false;
    bool dansBloc = false;

    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        std::size_t debut = ligne.find_first_not_of(" \t\r");
        if (debut == std::string::npos)
            continue;

        std::istringstream mots(ligne.substr(debut));
        std::string mot;
        mots >> mot;

        if (mot == "PATCH")
        {
            Modification m;
            mots >> m.nom;
            modifications.push_back(m);
            dansFichier = false;
            dansBloc = false;
            continue;
        }

        // Avant le premier PATCH, rien ne peut porter ces lignes : on les laisse.
        if (modifications.empty())
            continue;
        Modification& courante = modifications.back();

        if (mot == "FICHIER")
        {
            std::string nom, genre;
            mots >> nom >> genre;
            existant = genre == "EXISTANT";
            dansFichier = true;
            dansBloc = false;
            continue;
        }

        if (!dansFichier)
            continue;

        // Un signe inconnu n'est ni ajouté, ni retiré, ni gardé : il ne compte
        // pas et ne coupe pas le bloc en cours.
        const char signe = ligne[debut];
        if (signe == '=')
        {
            dansBloc = false;
        }
        else if (signe == '+' || signe == '-')
        {
            ++courante.lignes;
            if (existant)
            {
                if (!dansBloc)
                    ++courante.contacts;
                if (signe == '-')
                    ++courante.touchees;
                dansBloc = true;
            }
        }
    }

    if (modifications.empty())
    {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::size_t plusSur = 0, plusCourt = 0;
    for (std::size_t i = 0; i < modifications.size(); ++i)
    {
        const Modification& m = modifications[i];
        std::cout << m.nom << " LIGNES " << m.lignes << " CONTACTS " << m.contacts
                  << " TOUCHEES " << m.touchees << " RISQUE " << m.Risque() << " VERDICT "
                  << (m.touchees == 0 ? "AJOUT" : "MODIFICATION") << '\n';

        // Inégalités strictes : à égalité, la première rencontrée reste.
        if (m.Risque() < modifications[plusSur].Risque())
            plusSur = i;
        if (m.lignes < modifications[plusCourt].lignes)
            plusCourt = i;
    }

    std::cout << "LE_PLUS_SUR " << modifications[plusSur].nom << '\n';
    std::cout << "LE_PLUS_COURT " << modifications[plusCourt].nom << '\n';
    return 0;
}
