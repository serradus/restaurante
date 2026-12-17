#ifndef RESTAURANTE_HPP
#define RESTAURANTE_HPP

#include <vector>
#include <string>
#include <cstddef>
#include <map>
#include <set>

#include "Mesa.hpp"
#include "Produto.hpp"
#include "Conta.hpp"
#include "ContaRepository.hpp"

class Restaurante {
private:
    std::vector<Mesa> mesas;
    int proximoIdMesa;

    std::map<int, Produto> produtos;
    std::vector<int> ordemProdutos;
    std::set<std::string> nomesProdutos;
    int proximoIdProduto;

    std::vector<Conta> contas;
    int proximoIdConta;
    
    ContaRepository repositorioContas;
    std::string caminhoHistorico;
public:
    Restaurante();

    // Gerenciamento de mesas
    bool cadastrarMesa(const std::string& nome);
    bool alterarNomeMesa(int id, const std::string& novoNome);
    bool excluirMesa(int id);
    bool trocarPosicoesMesas(std::size_t posicao1,
                             std::size_t posicao2);
    const std::vector<Mesa>& getMesas() const;

    void restaurarMesas(const std::vector<Mesa>& mesasCarregadas);

    void restaurarProdutos(
    const std::vector<Produto>& produtosCarregados);
    
    // Gerenciamento de produtos
    bool cadastrarProduto(const std::string& nome, int preco);
    bool alterarProduto(int id, const std::string& novoNome,
                        int novoPreco);
    bool excluirProduto(int id);
    bool trocarPosicoesProdutos(std::size_t posicao1,
                                std::size_t posicao2);
    const Produto* buscarProdutoPorId(int id) const;
    std::vector<Produto> getProdutos() const;

    // Gerenciamento de contas
    int abrirConta(int idMesa);
    bool transferirConta(int idConta, int novoIdMesa);
    bool adicionarProdutoNaConta(int idConta, int idProduto);
    bool removerProdutoDaConta(int idConta, const std::string& nome);
    bool fecharConta(int idConta);

    const Conta* buscarContaPorId(int idConta) const;
    const std::vector<Conta>& getContas() const;

    bool carregarContas();
};

#endif
