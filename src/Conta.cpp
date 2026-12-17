#include "Conta.hpp"

Conta::Conta(int id, int idMesa) {
    this->id = id;
    this->idMesa = idMesa;
}

int Conta::getId() const {
    return id;
}

int Conta::getIdMesa() const {
    return idMesa;
}

void Conta::adicionarItem(const ItemConta& item) {
    itens.push_back(item);
}

bool Conta::removerItem(const std::string& nome) {
    for (std::vector<ItemConta>::iterator it = itens.begin();
         it != itens.end(); ++it) {

        if (it->getNome() == nome) {
            itens.erase(it);
            return true;
        }
    }

    return false;
}

int Conta::calcularTotal() const {
    int total = 0;

    for (std::vector<ItemConta>::const_iterator it = itens.begin();
         it != itens.end(); ++it) {

        total += it->getPreco();
    }

    return total;
}

const std::vector<ItemConta>& Conta::getItens() const {
    return itens;
}

