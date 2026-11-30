#include <iostream>
#include <string>
#include <vector>

struct Preuve
{
    std::string nom;
    int cout = 0;
    bool ok = false;
    std::string resultat;
};

std::vector<std::string> LireCapture(int hauteur)
{
    std::vector<std::string> lignes(hauteur);
    for (std::string& ligne : lignes)
        std::cin >> ligne;
    return lignes;
}

int main()
{
    std::string mot;
    long long avertAvant = 0, avertApres = 0;
    long long total = 0, echecs = 0;
    int hauteur = 0, largeur = 0;
    std::string usage;

    // Tout est lu d'abord : une preuve qui tombe tôt ne dispense pas de lire la suite.
    std::cin >> mot >> avertAvant >> avertApres;
    std::cin >> mot >> total >> echecs;
    std::cin >> mot >> hauteur >> largeur;
    const std::vector<std::string> avant = LireCapture(hauteur);
    const std::vector<std::string> apres = LireCapture(hauteur);
    std::cin >> mot >> usage;

    std::vector<Preuve> preuves(4);

    preuves[0].nom = "COMPILATION";
    preuves[0].cout = 30;
    preuves[0].ok = avertApres <= avertAvant;
    preuves[0].resultat = preuves[0].ok ? "OK" : "ECHEC +" + std::to_string(avertApres - avertAvant);

    // Zéro test ne prouve rien, même sans échec.
    preuves[1].nom = "TESTS";
    preuves[1].cout = 60;
    preuves[1].ok = total > 0 && echecs == 0;
    if (total == 0)
        preuves[1].resultat = "ECHEC AUCUN_TEST";
    else if (echecs > 0)
        preuves[1].resultat = "ECHEC " + std::to_string(echecs);
    else
        preuves[1].resultat = "OK " + std::to_string(total);

    long long differents = 0;
    int premiereLigne = 0, premiereColonne = 0;
    for (int l = 0; l < hauteur; ++l)
        for (int c = 0; c < largeur; ++c)
        {
            const char a = c < static_cast<int>(avant[l].size()) ? avant[l][c] : '\0';
            const char b = c < static_cast<int>(apres[l].size()) ? apres[l][c] : '\0';
            if (a == b)
                continue;
            if (differents == 0)
            {
                premiereLigne = l + 1;
                premiereColonne = c + 1;
            }
            ++differents;
        }

    preuves[2].nom = "CAPTURES";
    preuves[2].cout = 180;
    preuves[2].ok = differents == 0;
    preuves[2].resultat = preuves[2].ok ? "OK"
                                        : "ECHEC " + std::to_string(differents) + " " +
                                              std::to_string(premiereLigne) + " " +
                                              std::to_string(premiereColonne);

    preuves[3].nom = "USAGE";
    preuves[3].cout = 600;
    preuves[3].ok = usage == "RAS";
    preuves[3].resultat = preuves[3].ok ? "OK" : "ECHEC";

    int coutTotal = 0;
    int tombee = 0;
    for (std::size_t i = 0; i < preuves.size(); ++i)
    {
        const Preuve& p = preuves[i];
        std::cout << i + 1 << ' ' << p.nom << ' ';
        if (tombee != 0)
        {
            std::cout << "NON_JOUEE\n";
            continue;
        }

        // Une preuve tombée a été jouée : son coût est payé.
        coutTotal += p.cout;
        std::cout << p.resultat << '\n';
        if (!p.ok)
            tombee = static_cast<int>(i) + 1;
    }

    std::cout << "COUT " << coutTotal << '\n';
    if (tombee == 0)
        std::cout << "VERDICT RIEN_CASSE\n";
    else
        std::cout << "VERDICT CASSE " << tombee << '\n';
    return 0;
}
