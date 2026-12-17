#include <iostream>
#include "Mesa.hpp"

int main() {
    Mesa mesa(1, "M10");

    std::cout << "ID: " << mesa.getId() << std::endl;
    std::cout << "Nome: " << mesa.getNome() << std::endl;

    mesa.alterarNome("M20");

    std::cout << "Novo nome: " << mesa.getNome() << std::endl;

    return 0;
}

