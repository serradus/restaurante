#include "TerminalUI.hpp"
#include "ProdutoRepository.hpp"

#include <iomanip>
#include <fstream>
#include <iostream>
#include <cctype>
#include <sstream>

TerminalUI::TerminalUI(Restaurante& restaurante)
    : restaurante(restaurante) {

    MesaRepository repositorioMesas;
    ProdutoRepository repositorioProdutos;

    std::vector<Mesa> mesas;
    std::vector<Produto> produtos;

    std::ifstream arquivoMesas("dados/mesas.txt");

    if (arquivoMesas.good()) {
        if (repositorioMesas.carregar(mesas, "dados/mesas.txt")) {
            restaurante.restaurarMesas(mesas);
        }
        else {
            std::cout << "Erro ao carregar as mesas\n";
        }
    }

    std::ifstream arquivoProdutos("dados/produtos.txt");

    if (arquivoProdutos.good()) {
        if (repositorioProdutos.carregar(
                produtos, "dados/produtos.txt")) {
            restaurante.restaurarProdutos(produtos);
        }
        else {
            std::cout << "Erro ao carregar os produtos\n";
        }
    }

    if (!restaurante.carregarContas()) {
        std::cout << "Aviso: nao foi possivel carregar o historico\n";
    }
}

void TerminalUI::executar() {
    std::string linha;

    while (true) {
        std::cout << "> ";

        if (!std::getline(std::cin, linha)) {
            break;
        }

        if (!linha.empty()) {
            processarLinha(linha);
        }
    }
}

bool TerminalUI::separarArgumentos(
    const std::string& linha,
    std::vector<std::string>& argumentos) const {

    argumentos.clear();

    std::string atual;
    bool dentroAspas = false;
    bool argumentoIniciado = false;

    for (std::size_t i = 0; i < linha.size(); i++) {
        char caractere = linha[i];

        if (caractere == '"') {
            dentroAspas = !dentroAspas;
            argumentoIniciado = true;
        }
        else if (std::isspace(
                     static_cast<unsigned char>(caractere))
                 && !dentroAspas) {

            if (argumentoIniciado) {
                argumentos.push_back(atual);
                atual.clear();
                argumentoIniciado = false;
            }
        }
        else {
            atual += caractere;
            argumentoIniciado = true;
        }
    }

    if (dentroAspas) {
        return false;
    }

    if (argumentoIniciado) {
        argumentos.push_back(atual);
    }

    return !argumentos.empty();
}

bool TerminalUI::converterIndice(
    const std::string& texto,
    std::size_t& indice) const {

    std::stringstream conversor(texto);
    unsigned long valor;
    char extra;

    if (!(conversor >> valor) || (conversor >> extra)) {
        return false;
    }

    if (valor == 0) {
        return false;
    }

    indice = static_cast<std::size_t>(valor - 1);
    return true;
}

void TerminalUI::processarLinha(const std::string& linha) {
    std::vector<std::string> argumentos;

    if (!separarArgumentos(linha, argumentos)) {
        std::cout << "Erro: argumentos invalidos\n";
        return;
    }

    const std::string& comando = argumentos[0];

    // Comando registrarmesa
if (comando == "registrarmesa") {
    if (argumentos.size() != 2) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    if (restaurante.cadastrarMesa(argumentos[1])) {
        MesaRepository repositorio;
        std::vector<Mesa> mesas = restaurante.getMesas();

        if (repositorio.salvar(mesas, "dados/mesas.txt")) {
            std::cout << "mesa \"" << argumentos[1]
                      << "\" criada\n";
        }
        else {
            std::cout << "Erro: nao foi possivel salvar as mesas\n";
        }
    }
    else {
        std::cout << "Erro: nao foi possivel cadastrar a mesa\n";
    }
}
    // Comando listarmesas
    else if (comando == "listarmesas") {
        if (argumentos.size() != 1) {
            std::cout << "Erro: quantidade de argumentos invalida\n";
            return;
        }

        const std::vector<Mesa>& mesas = restaurante.getMesas();
        const std::vector<Conta>& contas = restaurante.getContas();

        for (std::size_t i = 0; i < mesas.size(); i++) {
            bool ocupada = false;

            for (std::vector<Conta>::const_iterator it = contas.begin();
                 it != contas.end(); ++it) {

                if (it->estaAberta() &&
                    it->getIdMesa() == mesas[i].getId()) {

                    ocupada = true;
                    break;
                }
            }

            std::cout << i + 1 << ": "
                      << mesas[i].getNome() << " "
                      << (ocupada ? "ocupada" : "livre")
                      << "\n";
        }
    }

else if (comando == "alterarmesa") {
    if (argumentos.size() != 3) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    std::size_t indice;

    if (!converterIndice(argumentos[1], indice)) {
        std::cout << "Erro: posicao invalida\n";
        return;
    }

    const std::vector<Mesa>& mesas = restaurante.getMesas();

    if (indice >= mesas.size()) {
        std::cout << "Erro: mesa nao existe\n";
        return;
    }

    int idMesa = mesas[indice].getId();

    if (!restaurante.alterarNomeMesa(idMesa, argumentos[2])) {
        std::cout << "Erro: nao foi possivel alterar a mesa\n";
        return;
    }

    MesaRepository repositorio;

    if (!repositorio.salvar(
            restaurante.getMesas(), "dados/mesas.txt")) {
        std::cout << "Erro: nao foi possivel salvar as mesas\n";
        return;
    }

    std::cout << "mesa alterada\n";
   }

else if (comando == "deletarmesa") {
    if (argumentos.size() != 2) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    std::size_t indice;

    if (!converterIndice(argumentos[1], indice)) {
        std::cout << "Erro: posicao invalida\n";
        return;
    }

    const std::vector<Mesa>& mesas = restaurante.getMesas();

    if (indice >= mesas.size()) {
        std::cout << "Erro: mesa nao existe\n";
        return;
    }

    int idMesa = mesas[indice].getId();

    if (!restaurante.excluirMesa(idMesa)) {
        std::cout << "Erro: nao foi possivel excluir a mesa\n";
        return;
    }

    MesaRepository repositorio;

    if (!repositorio.salvar(
            restaurante.getMesas(), "dados/mesas.txt")) {
        std::cout << "Erro: nao foi possivel salvar as mesas\n";
        return;
    }

    std::cout << "mesa deletada\n";
}
else if (comando == "ordenarmesas") {
    if (argumentos.size() != 3) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    std::size_t primeiraPosicao;
    std::size_t segundaPosicao;

    if (!converterIndice(argumentos[1], primeiraPosicao) ||
        !converterIndice(argumentos[2], segundaPosicao)) {
        std::cout << "Erro: posicao invalida\n";
        return;
    }

    const std::vector<Mesa>& mesas = restaurante.getMesas();

    if (primeiraPosicao >= mesas.size() ||
        segundaPosicao >= mesas.size()) {
        std::cout << "Erro: mesa nao existe\n";
        return;
    }

    if (!restaurante.trocarPosicoesMesas(
            primeiraPosicao, segundaPosicao)) {
        std::cout << "Erro: nao foi possivel ordenar as mesas\n";
        return;
    }

    MesaRepository repositorio;

    if (!repositorio.salvar(
            restaurante.getMesas(), "dados/mesas.txt")) {
        std::cout << "Erro: nao foi possivel salvar as mesas\n";
        return;
    }

    std::cout << "posicoes das mesas alteradas\n";
}

else if (comando == "registrarproduto") {
    if (argumentos.size() != 3) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    std::stringstream conversor(argumentos[2]);
    int preco;
    char extra;

    if (!(conversor >> preco) ||
        (conversor >> extra) ||
        preco <= 0) {
        std::cout << "Erro: preco invalido\n";
        return;
    }

    if (!restaurante.cadastrarProduto(argumentos[1], preco)) {
        std::cout << "Erro: nao foi possivel cadastrar o produto\n";
        return;
    }

    ProdutoRepository repositorio;
    std::vector<Produto> produtos = restaurante.getProdutos();

    if (!repositorio.salvar(produtos, "dados/produtos.txt")) {
        std::cout << "Erro: nao foi possivel salvar os produtos\n";
        return;
    }

    std::cout << "produto \"" << argumentos[1]
              << "\" criado\n";
}

else if (comando == "listarprodutos") {
    if (argumentos.size() != 1) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    const std::vector<Produto> produtos =
        restaurante.getProdutos();

    for (std::size_t i = 0; i < produtos.size(); i++) {
        int preco = produtos[i].getPreco();

        std::cout << i + 1 << ": "
                  << produtos[i].getNome()
                  << " - R$ "
                  << preco / 100
                  << ","
                  << std::setw(2)
                  << std::setfill('0')
                  << preco % 100
                  << std::setfill(' ')
                  << "\n";
    }
}

else if (comando == "alterarproduto") {
    if (argumentos.size() != 4) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    std::size_t indice;

    if (!converterIndice(argumentos[1], indice)) {
        std::cout << "Erro: posicao invalida\n";
        return;
    }

    std::stringstream conversor(argumentos[3]);
    int preco;
    char extra;

    if (!(conversor >> preco) ||
        (conversor >> extra) ||
        preco <= 0) {
        std::cout << "Erro: preco invalido\n";
        return;
    }

    const std::vector<Produto> produtos =
        restaurante.getProdutos();

    if (indice >= produtos.size()) {
        std::cout << "Erro: produto nao existe\n";
        return;
    }

    int idProduto = produtos[indice].getId();

    if (!restaurante.alterarProduto(
            idProduto, argumentos[2], preco)) {
        std::cout << "Erro: nao foi possivel alterar o produto\n";
        return;
    }

    ProdutoRepository repositorio;

    if (!repositorio.salvar(
            restaurante.getProdutos(), "dados/produtos.txt")) {
        std::cout << "Erro: nao foi possivel salvar os produtos\n";
        return;
    }

    std::cout << "produto alterado\n";
}


else if (comando == "deletarproduto") {
    if (argumentos.size() != 2) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    std::size_t indice;

    if (!converterIndice(argumentos[1], indice)) {
        std::cout << "Erro: posicao invalida\n";
        return;
    }

    const std::vector<Produto> produtos =
        restaurante.getProdutos();

    if (indice >= produtos.size()) {
        std::cout << "Erro: produto nao existe\n";
        return;
    }

    int idProduto = produtos[indice].getId();

    if (!restaurante.excluirProduto(idProduto)) {
        std::cout << "Erro: nao foi possivel excluir o produto\n";
        return;
    }

    ProdutoRepository repositorio;

    if (!repositorio.salvar(
            restaurante.getProdutos(), "dados/produtos.txt")) {
        std::cout << "Erro: nao foi possivel salvar os produtos\n";
        return;
    }

    std::cout << "produto deletado\n";
}


else if (comando == "ordenarprodutos") {
    if (argumentos.size() != 3) {
        std::cout << "Erro: quantidade de argumentos invalida\n";
        return;
    }

    std::size_t primeiraPosicao;
    std::size_t segundaPosicao;

    if (!converterIndice(argumentos[1], primeiraPosicao) ||
        !converterIndice(argumentos[2], segundaPosicao)) {
        std::cout << "Erro: posicao invalida\n";
        return;
    }

    const std::vector<Produto> produtos =
        restaurante.getProdutos();

    if (primeiraPosicao >= produtos.size() ||
        segundaPosicao >= produtos.size()) {
        std::cout << "Erro: produto nao existe\n";
        return;
    }

    if (!restaurante.trocarPosicoesProdutos(
            primeiraPosicao, segundaPosicao)) {
        std::cout << "Erro: nao foi possivel ordenar os produtos\n";
        return;
    }

    ProdutoRepository repositorio;

    if (!repositorio.salvar(
            restaurante.getProdutos(), "dados/produtos.txt")) {
        std::cout << "Erro: nao foi possivel salvar os produtos\n";
        return;
    }

    std::cout << "posicoes dos produtos alteradas\n";
}

    else {
        std::cout << "Erro: comando desconhecido\n";
    }
}
