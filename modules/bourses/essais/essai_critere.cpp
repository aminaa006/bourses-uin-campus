#include <iostream>
#include <string>

#include "uincampus/bourses/critere.hpp"
#include "uincampus/bourses/dossier.hpp"

class CritereTest : public uin::bourses::Critere {
  public:
    bool estSatisfait(const uin::bourses::Dossier& d) const override
    {
        return d.moyenne >= 10.0;
    }
    std::string description() const override { return "moyenne >= 10"; }
};

int main()
{
    using uin::bourses::Critere;
    using uin::bourses::Dossier;
    using uin::bourses::Montant;

    const Dossier d{.matricule = "UIN-2026-001",
                    .moyenne = 12.5,
                    .credits = 30,
                    .revenuFamilial = Montant{80000},
                    .piecesCompletes = true};
    const CritereTest c;
    const Critere& base = c;
    std::cout << base.description() << " -> " << std::boolalpha << base.estSatisfait(d) << '\n';
    std::cout << "revenu : " << d.revenuFamilial << '\n';
}
