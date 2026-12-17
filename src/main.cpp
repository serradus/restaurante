#include <iostream>
#include <vector>

#include "Restaurante.hpp"
#include "MesaRepository.hpp"
#include "ProdutoRepository.hpp"

int main() {
    Restaurante restaurante;

    MesaRepository mesaRepository;
    ProdutoRepository produtoRepository;

    // Cadastra mesas e produtos.
    restaurante.cadastrarMesa("Mesa 10");
    restaurante.cadastrarMesa("Mesa 20");
    restaurante.cadastrarMesa("Mesa 30");

    restaurante.cadastrarProduto("Agua 500ml", 499);
    restaurante.cadastrarProduto("Cafe", 350);
    restaurante.cadastrarProduto("Suco", 600);

    // Salva os dados.
    bool mesasSalvas = mesaRepository.salvar(
        restaurante.getMesas(), "dados/mesas.txt");

    bool produtosSalvos = produtoRepository.salvar(
        restaurante.getProdutos(), "dados/produtos.txt");

    std::cout << "Mesas salvas: " << mesasSalvas << "\n";
    std::cout << "Produtos salvos: " << produtosSalvos << "\n";

    // Simula o encerramento: cria outro Restaurante.
    Restaurante restauranteNovo;

    std::vector<Mesa> mesasCarregadas;
    std::vector<Produto> produtosCarregados;

    bool mesasCarregadasComSucesso = mesaRepository.carregar(
        mesasCarregadas, "dados/mesas.txt");

    bool produtosCarregadosComSucesso = produtoRepository.carregar(
        produtosCarregados, "dados/produtos.txt");

    std::cout << "\nMesas carregadas: "
              << mesasCarregadasComSucesso << "\n";

    std::cout << "Produtos carregados: "
              << produtosCarregadosComSucesso << "\n";

    if (mesasCarregadasComSucesso &&
        produtosCarregadosComSucesso) {

        restauranteNovo.restaurarMesas(mesasCarregadas);
        restauranteNovo.restaurarProdutos(produtosCarregados);
    }

    // Confere as mesas.
    std::cout << "\nMesas recuperadas:\n";

    for (std::size_t i = 0;
         i < restauranteNovo.getMesas().size(); ++i) {

        const Mesa& mesa = restauranteNovo.getMesas()[i];

        std::cout << mesa.getId() << ": "
                  << mesa.getNome() << "\n";
    }

    // Confere os produtos.
    std::cout << "\nProdutos recuperados:\n";

    std::vector<Produto> lista =
        restauranteNovo.getProdutos();

    for (std::size_t i = 0; i < lista.size(); ++i) {
        std::cout << lista[i].getId() << ": "
                  << lista[i].getNome() << " - "
                  << lista[i].getPreco() << "\n";
    }

    // Confere se os próximos IDs foram preservados.
    restauranteNovo.cadastrarMesa("Mesa 40");
    restauranteNovo.cadastrarProduto("Refrigerante", 700);

    std::cout << "\nNovos IDs:\n";
    std::cout << "Mesa: "
              << restauranteNovo.getMesas().back().getId()
              << "\n";

    lista = restauranteNovo.getProdutos();

    std::cout << "Produto: "
              << lista.back().getId() << "\n";

    return 0;
}
