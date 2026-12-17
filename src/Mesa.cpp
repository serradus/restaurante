#include "Mesa.hpp"

Mesa::Mesa(int id, const std::string& nome) {
    this->id = id;
    this->nome = nome;
}

int Mesa::getId() const {
    return id;
}

std::string Mesa::getNome() const {
    return nome;
}

void Mesa::alterarNome(const std::string& novoNome) {
    nome = novoNome;
}

