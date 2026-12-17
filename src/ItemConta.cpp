#include "ItemConta.hpp"

ItemConta::ItemConta(const std::string& nome, int preco) {
    this->nome = nome;
    this->preco = preco;
}

std::string ItemConta::getNome() const {
    return nome;
}

int ItemConta::getPreco() const {
    return preco;
}

bool ItemConta::operator<(const ItemConta& outro) const {
    return nome < outro.nome;
}
