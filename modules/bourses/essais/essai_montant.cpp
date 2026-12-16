#include <iostream>
#include <stdexcept>
#include "uincampus/bourses/montant.hpp"

int main()
{
    using uin::bourses::Montant;
    const Montant a{5000};
    const Montant b{2000};
    std::cout << "a + b = " << (a + b) << '\n';
    std::cout << "a - b = " << (a - b) << '\n';
    std::cout << "b < a ? " << std::boolalpha << (b < a) << '\n';
    try {
        const Montant c = b - a;
        std::cout << "ERREUR : aurait dû être refusé (" << c << ")\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "Refus correct : " << e.what() << '\n';
    }
}
