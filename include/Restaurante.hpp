#ifndef RESTAURANTE_HPP
#define RESTAURANTE_HPP

#include <vector>
#include <string>
#include <cstddef>

#include "Mesa.hpp"

class Restaurante {
private:
    std::vector<Mesa> mesas;
    int proximoIdMesa;

public:
    Restaurante();

    bool cadastrarMesa(const std::string& nome);
    bool alterarNomeMesa(int id, const std::string& novoNome);
    bool excluirMesa(int id);

    bool trocarPosicoesMesas(std::size_t posicao1,
                             std::size_t posicao2);

    const std::vector<Mesa>& getMesas() const;
};

#endif

