#include <iostream>
#include <vector>

#include "Restaurante.hpp"

int main() {
    Restaurante restaurante;

    std::cout << "Cadastro de produtos:\n";

    std::cout << restaurante.cadastrarProduto("Agua", 499) << "\n";
    std::cout << restaurante.cadastrarProduto("Cafe", 350) << "\n";
    std::cout << restaurante.cadastrarProduto("Suco", 600) << "\n";

    // Tentativas inválidas
    std::cout << "\nTentativas invalidas:\n";
    std::cout << restaurante.cadastrarProduto("Agua", 700) << "\n";
    std::cout << restaurante.cadastrarProduto("", 500) << "\n";
    std::cout << restaurante.cadastrarProduto("Refrigerante", 0) << "\n";

    // Listagem
    std::cout << "\nProdutos cadastrados:\n";

    std::vector<Produto> lista = restaurante.getProdutos();

    for (std::size_t i = 0; i < lista.size(); i++) {
        std::cout << lista[i].getId() << ": "
                  << lista[i].getNome() << " - "
                  << lista[i].getPreco() << "\n";
    }

    // Busca pelo ID
    std::cout << "\nBusca pelo ID 2:\n";

    const Produto* produto = restaurante.buscarProdutoPorId(2);

    if (produto != NULL) {
        std::cout << produto->getNome() << "\n";
    }

    // Alteração
    std::cout << "\nAlteracao:\n";
    std::cout << restaurante.alterarProduto(1, "Agua", 550) << "\n";
    std::cout << restaurante.alterarProduto(1, "Cafe", 550) << "\n";

    // Troca de posições
    restaurante.trocarPosicoesProdutos(0, 2);

    // Exclusão
    std::cout << "\nExclusao:\n";
    std::cout << restaurante.excluirProduto(2) << "\n";
    std::cout << restaurante.excluirProduto(99) << "\n";

    // Listagem final
    std::cout << "\nProdutos finais:\n";

    lista = restaurante.getProdutos();

    for (std::size_t i = 0; i < lista.size(); i++) {
        std::cout << lista[i].getId() << ": "
                  << lista[i].getNome() << " - "
                  << lista[i].getPreco() << "\n";
    }

    // Verifica se o ID excluído será reutilizado
    restaurante.cadastrarProduto("Refrigerante", 700);

    std::cout << "\nNovo produto:\n";

    lista = restaurante.getProdutos();

    for (std::size_t i = 0; i < lista.size(); i++) {
        std::cout << lista[i].getId() << ": "
                  << lista[i].getNome() << "\n";
    }

    return 0;
}
