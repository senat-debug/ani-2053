#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// Le composant de l'exo 2 : il décide s'il faut sauver, il n'écrit rien.
class Autosave
{
public:
    explicit Autosave(long long intervalle) : mIntervalle(intervalle) {}

    void Touch() { mChange = true; }

    bool Tick(long long delta)
    {
        if (delta > 0)
            mEcoule += delta;
        return mChange && mEcoule >= mIntervalle;
    }

    void Saved()
    {
        mChange = false;
        mEcoule = 0;
    }

    bool EnAttente() const { return mChange; }

    // Nombre de Tick(1) qu'il faut encore avant que le secours parte.
    long long TicksAvantSecours() const { return std::max(1LL, mIntervalle - mEcoule); }

private:
    long long mIntervalle = 60;
    long long mEcoule = 0;
    bool mChange = false;
};

// La glue de l'outil, avec le document de l'artiste.
struct Seance
{
    bool naif = true;
    std::string document;
    std::string cheminCourant;
    bool etoile = false;
    int changements = 0;
    int dansDocument = 0;

    void Ecrire(long long s, const char* genre, const std::string& chemin)
    {
        std::cout << s << ' ' << genre << ' ' << chemin << ' ' << changements << '\n';
        if (chemin == document)
            dansDocument = changements;
    }

    // saveBoardTo : écrit, puis prend le chemin écrit pour chemin courant.
    void EnregistrerSous(long long s, const char* genre, const std::string& chemin)
    {
        Ecrire(s, genre, chemin);
        cheminCourant = chemin;
        etoile = false;
    }

    void Secours(long long s)
    {
        const std::string chemin = cheminCourant + ".auto";
        if (naif)
            EnregistrerSous(s, "AUTO", chemin);
        else
            Ecrire(s, "AUTO", chemin);
    }
};

int main()
{
    std::string mot, mode, document;
    long long intervalle = 0;
    std::cin >> mot >> mode >> mot >> intervalle >> mot >> document;

    std::vector<std::pair<long long, std::string>> evenements;
    long long s = 0;
    std::string quoi;
    while (std::cin >> s >> quoi)
        evenements.emplace_back(s, quoi);

    Seance seance;
    seance.naif = mode == "NAIF";
    seance.document = document;
    seance.cheminCourant = document;
    Autosave autosave(intervalle);

    // On saute les secondes où rien ne peut arriver : Tick(n) vaut n Tick(1)
    // tant que le secours ne part pas en route.
    long long fin = evenements.empty() ? 0 : evenements.back().first;
    bool ferme = false;
    std::size_t i = 0;
    s = 0;
    while (!ferme)
    {
        for (; i < evenements.size() && evenements[i].first == s; ++i)
        {
            const std::string& e = evenements[i].second;
            if (e == "FIN")
            {
                fin = s;
                ferme = true;
                break;
            }
            if (e == "CHANGE")
            {
                ++seance.changements;
                seance.etoile = true;
                autosave.Touch();
            }
            else if (e == "CTRL_S")
            {
                seance.EnregistrerSous(s, "MANUEL", seance.cheminCourant);
                autosave.Saved();
            }
        }
        if (ferme || i == evenements.size())
            break;

        const long long prochain = evenements[i].first;
        if (s == 0)
            s = 1;
        while (s <= prochain - 1)
        {
            long long pas = prochain - s;
            if (autosave.EnAttente())
                pas = std::min(pas, autosave.TicksAvantSecours());
            s += pas;
            if (autosave.Tick(pas))
            {
                seance.Secours(s - 1);
                autosave.Saved();
            }
        }
        s = prochain;
    }

    std::cout << "FIN " << fin << '\n';
    std::cout << "CHEMIN_COURANT " << seance.cheminCourant << '\n';
    std::cout << "ETOILE " << (seance.etoile ? "OUI" : "NON") << '\n';
    std::cout << "DOCUMENT " << seance.dansDocument << " SUR " << seance.changements << '\n';
    std::cout << "HORS_DOCUMENT " << seance.changements - seance.dansDocument << '\n';
    return 0;
}
