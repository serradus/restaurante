#include <iostream>

#include "Restaurante.hpp"

int main() {
    Restaurante restaurante;

    std::cout << "Cadastro de mesas:" << std::endl;

    restaurante.cadastrarMesa("M10");
    restaurante.cadastrarMesa("M20");
    restaurante.cadastrarMesa("M30");

    // Tentativas de cadastro invalido
    std::cout << "Nome repetido: "
              << restaurante.cadastrarMesa("M10")
              << std::endl;

    std::cout << "Nome vazio: "
              << restaurante.cadastrarMesa("")
              << std::endl;

    std::cout << "\nMesas cadastradas:" << std::endl;

    const std::vector<Mesa>& mesas = restaurante.getMesas();

    for (std::size_t i = 0; i < mesas.size(); i++) {
        std::cout << "ID: " << mesas[i].getId()
                  << " - Nome: " << mesas[i].getNome()
                  << std::endl;
    }

    // Alteracao de nome
    std::cout << "\nAlterar nome da mesa 1: "
              << restaurante.alterarNomeMesa(1, "M15")
              << std::endl;

    // Tentativa de usar nome existente
    std::cout << "Usar nome existente: "
              << restaurante.alterarNomeMesa(1, "M20")
              << std::endl;

    // Trocar primeira e ultima posicoes
    restaurante.trocarPosicoesMesas(0, 2);

    std::cout << "\nDepois da troca de posicoes:" << std::endl;

    const std::vector<Mesa>& mesasAtualizadas =
        restaurante.getMesas();

    for (std::size_t i = 0; i < mesasAtualizadas.size(); i++) {
        std::cout << mesasAtualizadas[i].getNome() << std::endl;
    }

    // Excluir mesa
    std::cout << "\nExcluir mesa de ID 2: "
              << restaurante.excluirMesa(2)
              << std::endl;

    std::cout << "Excluir mesa inexistente: "
              << restaurante.excluirMesa(99)
              << std::endl;

    // Verificar se o ID foi reutilizado
    restaurante.cadastrarMesa("M40");

    std::cout << "\nUltima mesa cadastrada:" << std::endl;

    const std::vector<Mesa>& mesasFinais =
        restaurante.getMesas();

    const Mesa& ultimaMesa = mesasFinais.back();

    std::cout << "ID: " << ultimaMesa.getId()
              << " - Nome: " << ultimaMesa.getNome()
              << std::endl;

    return 0;
}

