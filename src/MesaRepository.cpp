#include "MesaRepository.hpp"

#include <fstream>
#include <limits>

bool MesaRepository::salvar(
    const std::vector<Mesa>& mesas,
    const std::string& caminho) const {

    std::ofstream arquivo(caminho.c_str());

    if (!arquivo.is_open()) {
        return false;
    }

    for (std::vector<Mesa>::const_iterator it = mesas.begin();
         it != mesas.end(); ++it) {

        arquivo << it->getId() << "\n";
        arquivo << it->getNome() << "\n";
    }

    return arquivo.good();
}

bool MesaRepository::carregar(
    std::vector<Mesa>& mesas,
    const std::string& caminho) const {

    std::ifstream arquivo(caminho.c_str());

    if (!arquivo.is_open()) {
        return false;
    }

    std::vector<Mesa> carregadas;
    int id;
    std::string nome;

    while (arquivo >> id) {
        arquivo.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        if (!std::getline(arquivo, nome)) {
            return false;
        }

        carregadas.push_back(Mesa(id, nome));
    }

    if (!arquivo.eof()) {
        return false;
    }

    mesas = carregadas;

    return true;
}
