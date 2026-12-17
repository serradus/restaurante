#include "Restaurante.hpp"

#include <algorithm>

Restaurante::Restaurante() {
    proximoIdMesa = 1;
    proximoIdProduto = 1;
}

bool Restaurante::cadastrarMesa(const std::string& nome) {
    if (nome.empty()) {
        return false;
    }

    for (std::vector<Mesa>::const_iterator it = mesas.begin();
         it != mesas.end(); ++it) {

        if (it->getNome() == nome) {
            return false;
        }
    }

    mesas.push_back(Mesa(proximoIdMesa, nome));
    proximoIdMesa++;

    return true;
}

bool Restaurante::alterarNomeMesa(
    int id, const std::string& novoNome) {

    if (novoNome.empty()) {
        return false;
    }

    for (std::vector<Mesa>::iterator it = mesas.begin();
         it != mesas.end(); ++it) {

        if (it->getNome() == novoNome) {
            if (it->getId() != id) {
                return false;
            }
        }
    }

    for (std::vector<Mesa>::iterator it = mesas.begin();
         it != mesas.end(); ++it) {

        if (it->getId() == id) {
            it->alterarNome(novoNome);
            return true;
        }
    }

    return false;
}

bool Restaurante::excluirMesa(int id) {
    for (std::vector<Mesa>::iterator it = mesas.begin();
         it != mesas.end(); ++it) {

        if (it->getId() == id) {
            mesas.erase(it);
            return true;
        }
    }

    return false;
}

bool Restaurante::trocarPosicoesMesas(
    std::size_t posicao1, std::size_t posicao2) {

    if (posicao1 >= mesas.size() || posicao2 >= mesas.size()) {
        return false;
    }

    std::swap(mesas[posicao1], mesas[posicao2]);

    return true;
}

const std::vector<Mesa>& Restaurante::getMesas() const {
    return mesas;
}

bool Restaurante::cadastrarProduto(
    const std::string& nome, int preco) {

    if (nome.empty() || preco <= 0) {
        return false;
    }

    if (nomesProdutos.count(nome) > 0) {
        return false;
    }

    Produto produto(proximoIdProduto, nome, preco);

    produtos.insert(std::make_pair(proximoIdProduto, produto));
    ordemProdutos.push_back(proximoIdProduto);
    nomesProdutos.insert(nome);

    proximoIdProduto++;

    return true;
}

bool Restaurante::alterarProduto(
    int id, const std::string& novoNome, int novoPreco) {

    if (novoNome.empty() || novoPreco <= 0) {
        return false;
    }

    std::map<int, Produto>::iterator it = produtos.find(id);

    if (it == produtos.end()) {
        return false;
    }

    std::string nomeAntigo = it->second.getNome();

    if (novoNome != nomeAntigo &&
        nomesProdutos.count(novoNome) > 0) {
        return false;
    }

    nomesProdutos.erase(nomeAntigo);
    nomesProdutos.insert(novoNome);

    it->second.alterarNome(novoNome);
    it->second.alterarPreco(novoPreco);

    return true;
}

bool Restaurante::excluirProduto(int id) {
    std::map<int, Produto>::iterator it = produtos.find(id);

    if (it == produtos.end()) {
        return false;
    }

    nomesProdutos.erase(it->second.getNome());
    produtos.erase(it);

    for (std::vector<int>::iterator pos = ordemProdutos.begin();
         pos != ordemProdutos.end(); ++pos) {

        if (*pos == id) {
            ordemProdutos.erase(pos);
            break;
        }
    }

    return true;
}

bool Restaurante::trocarPosicoesProdutos(
    std::size_t posicao1, std::size_t posicao2) {

    if (posicao1 >= ordemProdutos.size() ||
        posicao2 >= ordemProdutos.size()) {
        return false;
    }

    std::swap(ordemProdutos[posicao1], ordemProdutos[posicao2]);

    return true;
}

const Produto* Restaurante::buscarProdutoPorId(int id) const {
    std::map<int, Produto>::const_iterator it = produtos.find(id);

    if (it == produtos.end()) {
        return NULL;
    }

    return &(it->second);
}

std::vector<Produto> Restaurante::getProdutos() const {
    std::vector<Produto> lista;

    for (std::vector<int>::const_iterator it = ordemProdutos.begin();
         it != ordemProdutos.end(); ++it) {

        std::map<int, Produto>::const_iterator produto =
            produtos.find(*it);

        if (produto != produtos.end()) {
            lista.push_back(produto->second);
        }
    }

    return lista;
}
