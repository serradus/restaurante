#ifndef TERMINALUI_HPP
#define TERMINALUI_HPP

#include <string>
#include <vector>

#include "Restaurante.hpp"
#include "MesaRepository.hpp"
#include "ProdutoRepository.hpp"

class TerminalUI {
private:
    Restaurante& restaurante;

    bool separarArgumentos(
        const std::string& linha,
        std::vector<std::string>& argumentos) const;

    void processarLinha(const std::string& linha);

public:
    TerminalUI(Restaurante& restaurante);

    void executar();
};

#endif
