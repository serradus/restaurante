#include "Restaurante.hpp"
#include "TerminalUI.hpp"

int main() {
    Restaurante restaurante;

    TerminalUI interface(restaurante);

    interface.executar();

    return 0;
}
