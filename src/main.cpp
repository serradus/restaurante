#include <iostream>

#include "Conta.hpp"

int main() {
    Conta conta(1, 10);

    conta.adicionarItem(ItemConta("Agua", 300));
    conta.adicionarItem(ItemConta("Refrigerante", 500));
    conta.adicionarItem(ItemConta("Agua", 300));

    std::cout << "Quantidade de itens: "
              << conta.getItens().size() << std::endl;

    std::cout << "Total: "
              << conta.calcularTotal()
              << " centavos" << std::endl;

    conta.removerItem("Agua");

    std::cout << "\nDepois de remover uma Agua:" << std::endl;

    std::cout << "Quantidade de itens: "
              << conta.getItens().size() << std::endl;

    std::cout << "Total: "
              << conta.calcularTotal()
              << " centavos" << std::endl;

    if (conta.removerItem("Suco")) {
        std::cout << "Suco removido." << std::endl;
    } else {
        std::cout << "Suco nao encontrado." << std::endl;
    }

    return 0;
}

