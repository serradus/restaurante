#include "Produto.hpp"

Produto::Produto(int id, const std::string& nome, int preco) {
    this->id = id;
    this->nome = nome;
    this->preco = preco;
}

int Produto::getId() const {
    return id;
}

std::string Produto::getNome() const {
    return nome;
}

int Produto::getPreco() const {
    return preco;
}

void Produto::alterarNome(const std::string& novoNome) {
    nome = novoNome;
}

void Produto::alterarPreco(int novoPreco) {
    preco = novoPreco;
}

