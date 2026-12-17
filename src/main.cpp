#include <iostream>

#include "Restaurante.hpp"

int main() {
    Restaurante restaurante;

    // Cadastra mesas.
    restaurante.cadastrarMesa("Mesa 1");
    restaurante.cadastrarMesa("Mesa 2");
    restaurante.cadastrarMesa("Mesa 3");

    // Cadastra produtos.
    restaurante.cadastrarProduto("Agua", 500);
    restaurante.cadastrarProduto("Cafe", 350);

    // Abre uma conta para a mesa 1.
    int conta1 = restaurante.abrirConta(1);

    std::cout << "Conta aberta: " << conta1 << "\n";

    // Tenta abrir outra conta na mesma mesa.
    std::cout << "Outra conta na mesa ocupada: "
              << restaurante.abrirConta(1) << "\n";

    // Adiciona produtos.
    std::cout << "Adicionar agua: "
              << restaurante.adicionarProdutoNaConta(conta1, 1) << "\n";

    std::cout << "Adicionar cafe: "
              << restaurante.adicionarProdutoNaConta(conta1, 2) << "\n";

    // Verifica o total.
    const Conta* conta = restaurante.buscarContaPorId(conta1);

    if (conta != NULL) {
        std::cout << "Total: " << conta->calcularTotal() << "\n";
    }

    // Altera o preço do produto no cadastro.
    restaurante.alterarProduto(1, "Agua", 700);

    // O preço antigo deve continuar na conta.
    if (conta != NULL) {
        std::cout << "Total apos alterar o cadastro: "
                  << conta->calcularTotal() << "\n";
    }

    // Tenta excluir uma mesa ocupada.
    std::cout << "Excluir mesa ocupada: "
              << restaurante.excluirMesa(1) << "\n";

    // Transfere a conta para a mesa 2.
    std::cout << "Transferir para mesa 2: "
              << restaurante.transferirConta(conta1, 2) << "\n";

    // A mesa 1 agora está livre.
    std::cout << "Excluir mesa 1: "
              << restaurante.excluirMesa(1) << "\n";

    // A mesa 2 está ocupada.
    std::cout << "Abrir conta na mesa 2: "
              << restaurante.abrirConta(2) << "\n";

    // Remove um produto da conta.
    std::cout << "Remover agua: "
              << restaurante.removerProdutoDaConta(conta1, "Agua") << "\n";

    // Fecha a conta.
    std::cout << "Fechar conta: "
              << restaurante.fecharConta(conta1) << "\n";

    // Não permite modificar uma conta fechada.
    std::cout << "Adicionar cafe na conta fechada: "
              << restaurante.adicionarProdutoNaConta(conta1, 2) << "\n";

    // A mesa 2 agora está livre.
    std::cout << "Abrir nova conta na mesa 2: "
              << restaurante.abrirConta(2) << "\n";

    return 0;
}
