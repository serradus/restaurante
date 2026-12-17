#include <iostream>

#include "Conta.hpp"

int main() {
    Conta conta(1, 10);

    conta.adicionarItem(ItemConta("Refrigerante", 500));
    conta.adicionarItem(ItemConta("Agua", 300));
    conta.adicionarItem(ItemConta("Suco", 700));

    std::cout << "Itens ordenados:" << std::endl;

    std::vector<ItemConta> itens = conta.getItensOrdenados();

    for (std::vector<ItemConta>::const_iterator it = itens.begin();
         it != itens.end(); ++it) {

        std::cout << it->getNome() << std::endl;
    }

    std::cout << "\nTotal: "
              << conta.calcularTotal()
              << " centavos" << std::endl;

    conta.fecharConta();

    std::cout << "\nConta aberta? "
              << (conta.estaAberta() ? "Sim" : "Nao")
              << std::endl;

    if (conta.adicionarItem(ItemConta("Agua", 300))) {
        std::cout << "Item adicionado." << std::endl;
    } else {
        std::cout << "Nao foi possivel adicionar: conta fechada."
                  << std::endl;
    }

    if (conta.removerItem("Agua")) {
        std::cout << "Item removido." << std::endl;
    } else {
        std::cout << "Nao foi possivel remover: conta fechada."
                  << std::endl;
    }

    Conta contaVazia(2, 20);

    std::cout << "\nFechando conta vazia: "
              << (contaVazia.fecharConta() ? "Sucesso" : "Falha")
              << std::endl;

    return 0;
}

