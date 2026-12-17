#include <iostream>

#include "Restaurante.hpp"

int main() {
    Restaurante restaurante;

    restaurante.cadastrarMesa("Mesa 1");
    restaurante.cadastrarProduto("Agua", 499);

    // Abre uma conta e adiciona um produto.
    int idConta = restaurante.abrirConta(1);

    std::cout << "Conta aberta: " << idConta << "\n";

    restaurante.adicionarProdutoNaConta(idConta, 1);

    const Conta* conta =
        restaurante.buscarContaPorId(idConta);

    if (conta != NULL) {
        std::cout << "Arquivo historico: "
                  << conta->getDataHistorico() << "_"
                  << conta->getNumeroHistorico() << ".txt\n";

        std::cout << "Total: "
                  << conta->calcularTotal() << "\n";
    }

    // Simula uma nova execução do programa.
    Restaurante restauranteNovo;
    restauranteNovo.cadastrarMesa("Mesa 1");

    bool carregou = restauranteNovo.carregarContas();

    std::cout << "\nHistorico carregado: "
              << carregou << "\n";

    const Conta* contaRecuperada =
        restauranteNovo.buscarContaPorId(idConta);

    if (contaRecuperada != NULL) {
        std::cout << "Conta recuperada: "
                  << contaRecuperada->getId() << "\n";

        std::cout << "Mesa associada: "
                  << contaRecuperada->getIdMesa() << "\n";

        std::cout << "Total recuperado: "
                  << contaRecuperada->calcularTotal() << "\n";

        std::cout << "Aberta: "
                  << contaRecuperada->estaAberta() << "\n";
    }

    // Fecha a conta e verifica se o arquivo foi atualizado.
    std::cout << "\nFechamento: "
              << restauranteNovo.fecharConta(idConta) << "\n";

    // Abre outra conta para verificar a numeração.
    int novaConta = restauranteNovo.abrirConta(1);

    std::cout << "Nova conta: " << novaConta << "\n";

    const Conta* nova =
        restauranteNovo.buscarContaPorId(novaConta);

    if (nova != NULL) {
        std::cout << "Novo arquivo: "
                  << nova->getDataHistorico() << "_"
                  << nova->getNumeroHistorico() << ".txt\n";
    }

    return 0;
}
