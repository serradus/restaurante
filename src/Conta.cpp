#include "Conta.hpp"

#include <algorithm>

Conta::Conta(int id, int idMesa) {
    this->id = id;
    this->idMesa = idMesa;
    this->aberta = true;
    this->numeroHistorico = 0;
}

int Conta::getId() const {
    return id;
}

int Conta::getIdMesa() const {
    return idMesa;
}

bool Conta::adicionarItem(const ItemConta& item) {
    if (!aberta) {
        return false;
    }

    itens.push_back(item);
    return true;
}

bool Conta::removerItem(const std::string& nome) {
    if (!aberta) {
        return false;
    }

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

std::vector<ItemConta> Conta::getItensOrdenados() const {
    std::vector<ItemConta> itensOrdenados = itens;

    std::sort(itensOrdenados.begin(), itensOrdenados.end());

    return itensOrdenados;
}

bool Conta::estaAberta() const {
    return aberta;
}

bool Conta::fecharConta() {
    if (!aberta) {
        return false;
    }

    aberta = false;
    return true;
}

bool Conta::transferirParaMesa(int novoIdMesa) {
    if (!aberta || novoIdMesa == idMesa) {
        return false;
    }

    idMesa = novoIdMesa;
    return true;
}

std::string Conta::getDataHistorico() const {
    return dataHistorico;
}

int Conta::getNumeroHistorico() const {
    return numeroHistorico;
}

void Conta::definirIdentificacaoHistorico(
    const std::string& data, int numero) {

    dataHistorico = data;
    numeroHistorico = numero;
}
