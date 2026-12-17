#ifndef RESTAURANTE_HPP
#define RESTAURANTE_HPP

#include <vector>
#include <string>
#include <cstddef>
#include <map>
#include <set>

#include "Mesa.hpp"
#include "Produto.hpp"

class Restaurante {
private:
    std::vector<Mesa> mesas;
    int proximoIdMesa;

    std::map<int, Produto> produtos;
    std::vector<int> ordemProdutos;
    std::set<std::string> nomesProdutos;
    int proximoIdProduto;

public:
    Restaurante();

    // Gerenciamento de mesas
    bool cadastrarMesa(const std::string& nome);
    bool alterarNomeMesa(int id, const std::string& novoNome);
    bool excluirMesa(int id);
    bool trocarPosicoesMesas(std::size_t posicao1,
                             std::size_t posicao2);
    const std::vector<Mesa>& getMesas() const;

    // Gerenciamento de produtos
    bool cadastrarProduto(const std::string& nome, int preco);
    bool alterarProduto(int id, const std::string& novoNome,
                        int novoPreco);
    bool excluirProduto(int id);
    bool trocarPosicoesProdutos(std::size_t posicao1,
                                std::size_t posicao2);

    const Produto* buscarProdutoPorId(int id) const;
    std::vector<Produto> getProdutos() const;
};

#endif
