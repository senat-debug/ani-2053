#include <iostream>
#include <string>

// Décide s'il faut sauver ; n'écrit rien. L'intervalle se compte depuis la
// dernière sauvegarde réussie, pas depuis la dernière modification.
class Autosave
{
public:
    explicit Autosave(long long intervalle) : mIntervalle(intervalle) {}

    void Touch() { mChange = true; }

    // Un temps nul ou négatif n'avance rien, mais la question est posée quand même.
    bool Tick(long long delta)
    {
        if (delta > 0)
            mEcoule += delta;
        return mChange && mEcoule >= mIntervalle;
    }

    // Seulement après une écriture réussie, automatique ou manuelle.
    void Saved()
    {
        mChange = false;
        mEcoule = 0;
    }

    bool EnAttente() const { return mChange; }

    static std::string NomSecours(const std::string& document)
    {
        if (document == "-")
            return "planche-sans-nom.nkref.auto";
        return document + ".auto";
    }

private:
    long long mIntervalle = 60;
    long long mEcoule = 0;
    bool mChange = false;
};

int main()
{
    std::string motIntervalle, motDocument, document;
    long long intervalle = 0;
    std::cin >> motIntervalle >> intervalle >> motDocument >> document;

    Autosave autosave(intervalle);
    long long t = 0;
    bool disqueOk = true;
    int sauvegardes = 0, echecs = 0;

    std::string commande;
    while (std::cin >> commande)
    {
        if (commande == "TOUCH")
        {
            autosave.Touch();
        }
        else if (commande == "TICK")
        {
            long long d = 0;
            std::cin >> d;
            if (d > 0)
                t += d;
            if (autosave.Tick(d))
            {
                if (disqueOk)
                {
                    std::cout << t << " SECOURS\n";
                    ++sauvegardes;
                    autosave.Saved();
                }
                else
                {
                    std::cout << t << " ECHEC\n";
                    ++echecs;
                }
            }
        }
        else if (commande == "CTRL_S")
        {
            if (disqueOk)
            {
                std::cout << t << " MANUELLE\n";
                autosave.Saved();
            }
            else
            {
                std::cout << t << " MANUELLE_ECHEC\n";
                ++echecs;
            }
        }
        else if (commande == "DISQUE")
        {
            std::string etat;
            std::cin >> etat;
            disqueOk = etat == "OK";
        }
    }

    std::cout << "SAUVEGARDES " << sauvegardes << '\n';
    std::cout << "ECHECS " << echecs << '\n';
    std::cout << "EN_ATTENTE " << (autosave.EnAttente() ? "OUI" : "NON") << '\n';
    std::cout << "SECOURS_NOM " << Autosave::NomSecours(document) << '\n';
    return 0;
}
