#include "ProdutoRepository.hpp"

#include <fstream>
#include <limits>

bool ProdutoRepository::salvar(
    const std::vector<Produto>& produtos,
    const std::string& caminho) const {

    std::ofstream arquivo(caminho.c_str());

    if (!arquivo.is_open()) {
        return false;
    }

    for (std::vector<Produto>::const_iterator it = produtos.begin();
         it != produtos.end(); ++it) {

        arquivo << it->getId() << " "
                << it->getPreco() << "\n";

        arquivo << it->getNome() << "\n";
    }

    return arquivo.good();
}

bool ProdutoRepository::carregar(
    std::vector<Produto>& produtos,
    const std::string& caminho) const {

    std::ifstream arquivo(caminho.c_str());

    if (!arquivo.is_open()) {
        return false;
    }

    std::vector<Produto> carregados;
    int id;
    int preco;
    std::string nome;

    while (arquivo >> id >> preco) {
        arquivo.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        if (!std::getline(arquivo, nome)) {
            return false;
        }

        carregados.push_back(Produto(id, nome, preco));
    }

    if (!arquivo.eof()) {
        return false;
    }

    produtos = carregados;

    return true;
}
