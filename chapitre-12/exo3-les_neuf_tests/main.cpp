#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Fautes
{
    bool sansSalete = false;
    bool depuisModif = false;
    bool savedGardeTemps = false;
    bool savedGardeSalete = false;
    bool strict = false;
    bool zeroIgnore = false;
    bool negatifCompte = false;
    bool secoursEstDoc = false;
    bool secoursFixe = false;
    bool sansNomVide = false;

    // Rend faux pour un mot inconnu, AUCUN compris.
    bool Ajoute(const std::string& mot)
    {
        if (mot == "SANS_SALETE") sansSalete = true;
        else if (mot == "DEPUIS_MODIF") depuisModif = true;
        else if (mot == "SAVED_GARDE_TEMPS") savedGardeTemps = true;
        else if (mot == "SAVED_GARDE_SALETE") savedGardeSalete = true;
        else if (mot == "STRICT") strict = true;
        else if (mot == "ZERO_IGNORE") zeroIgnore = true;
        else if (mot == "NEGATIF_COMPTE") negatifCompte = true;
        else if (mot == "SECOURS_EST_DOC") secoursEstDoc = true;
        else if (mot == "SECOURS_FIXE") secoursFixe = true;
        else if (mot == "SANS_NOM_VIDE") sansNomVide = true;
        else return false;
        return true;
    }
};

// Le composant de l'exo 2, avec chaque faute branchée à l'endroit qu'elle casse.
class Autosave
{
public:
    Autosave(long long intervalle, const Fautes& fautes)
        : mIntervalle(intervalle), mFautes(fautes) {}

    void Touch()
    {
        mChange = true;
        if (mFautes.depuisModif)
            mEcoule = 0;
    }

    bool Tick(long long delta)
    {
        if (mFautes.zeroIgnore && delta <= 0)
            return false;
        if (delta > 0 || mFautes.negatifCompte)
            mEcoule += delta;
        bool echu = mFautes.strict ? mEcoule > mIntervalle : mEcoule >= mIntervalle;
        return (mChange || mFautes.sansSalete) && echu;
    }

    void Saved()
    {
        if (!mFautes.savedGardeSalete)
            mChange = false;
        if (!mFautes.savedGardeTemps)
            mEcoule = 0;
    }

    std::string Secours(const std::string& document) const
    {
        if (mFautes.secoursFixe)
            return "secours.nkref.auto";
        if (mFautes.secoursEstDoc)
            return document;
        if (document.empty())
            return mFautes.sansNomVide ? "" : "planche-sans-nom.nkref.auto";
        return document + ".auto";
    }

private:
    long long mIntervalle;
    long long mEcoule = 0;
    bool mChange = false;
    Fautes mFautes;
};

// Vrai si l'un des `fois` appels à Tick(1) a demandé une sauvegarde.
bool UnTickDemande(Autosave& autosave, int fois)
{
    bool demande = false;
    for (int i = 0; i < fois; ++i)
        demande = autosave.Tick(1) || demande;
    return demande;
}

std::vector<int> TestsQuiEchouent(const Fautes& fautes)
{
    bool ok[10] = {};

    {
        Autosave a(60, fautes);
        ok[1] = !UnTickDemande(a, 3600);
    }
    {
        Autosave a(60, fautes);
        a.Touch();
        ok[2] = !UnTickDemande(a, 59);
        ok[3] = a.Tick(1);
    }
    {
        Autosave a(60, fautes);
        a.Touch();
        UnTickDemande(a, 60);
        a.Saved();
        ok[4] = !UnTickDemande(a, 120);
        a.Touch();
        ok[5] = a.Tick(0);
    }
    {
        Autosave a(10, fautes);
        a.Touch();
        a.Saved();
        ok[6] = !UnTickDemande(a, 100);
    }

    const std::string document = "D:/planches/personnages.nkref";
    const std::string secours = Autosave(60, fautes).Secours(document);
    ok[7] = secours != document;
    ok[8] = secours.compare(0, document.size(), document) == 0;
    ok[9] = !Autosave(60, fautes).Secours("").empty();

    std::vector<int> echecs;
    for (int n = 1; n <= 9; ++n)
        if (!ok[n])
            echecs.push_back(n);
    return echecs;
}

int main()
{
    int detectes = 0;
    std::vector<std::string> angleMort;

    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        std::istringstream mots(ligne);
        std::string nom;
        if (!(mots >> nom))
            continue;

        Fautes fautes;
        bool fautive = false;
        std::string mot;
        while (mots >> mot)
            if (fautes.Ajoute(mot))
                fautive = true;

        std::vector<int> echecs = TestsQuiEchouent(fautes);
        if (echecs.empty())
        {
            std::cout << nom << " PASSE\n";
        }
        else
        {
            std::cout << nom << " ECHOUE";
            for (int n : echecs)
                std::cout << ' ' << n;
            std::cout << '\n';
        }

        if (!fautive)
            continue;
        if (echecs.empty())
            angleMort.push_back(nom);
        else
            ++detectes;
    }

    std::cout << "DETECTES " << detectes << '\n';
    std::cout << "NON_DETECTES " << angleMort.size() << '\n';
    std::cout << "ANGLE_MORT";
    if (angleMort.empty())
        std::cout << " AUCUN";
    for (const std::string& nom : angleMort)
        std::cout << ' ' << nom;
    std::cout << '\n';
    return 0;
}
