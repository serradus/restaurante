#include "Restaurante.hpp"

#include <algorithm>

Restaurante::Restaurante() {
    proximoIdMesa = 1;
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

