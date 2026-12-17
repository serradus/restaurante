#include "ContaRepository.hpp"

#include <fstream>
#include <sstream>
#include <ctime>
#include <limits>

namespace {

std::string montarCaminho(
    const std::string& pasta,
    const std::string& data,
    int numero) {

    std::ostringstream nomeArquivo;

    nomeArquivo << pasta << "/"
                << data << "_"
                << numero << ".txt";

    return nomeArquivo.str();
}

bool salvarArquivo(
    const Conta& conta,
    const std::string& caminho) {

    std::ofstream arquivo(caminho.c_str());

    if (!arquivo.is_open()) {
        return false;
    }

    arquivo << conta.getId() << " "
            << conta.getIdMesa() << " "
            << conta.getDataHistorico() << " "
            << conta.getNumeroHistorico() << " "
            << (conta.estaAberta() ? 1 : 0) << " "
            << conta.getItens().size() << "\n";

    for (std::vector<ItemConta>::const_iterator it =
             conta.getItens().begin();
         it != conta.getItens().end(); ++it) {

        arquivo << it->getPreco() << "\n";
        arquivo << it->getNome() << "\n";
    }

    return arquivo.good();
}

bool carregarArquivo(
    Conta& conta,
    const std::string& caminho) {

    std::ifstream arquivo(caminho.c_str());

    if (!arquivo.is_open()) {
        return false;
    }

    int id;
    int idMesa;
    int numero;
    int status;
    int quantidade;
    std::string data;

    if (!(arquivo >> id >> idMesa >> data
                  >> numero >> status >> quantidade)) {
        return false;
    }

    if ((status != 0 && status != 1) || quantidade < 0) {
        return false;
    }

    arquivo.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n');

    Conta carregada(id, idMesa);

    for (int i = 0; i < quantidade; i++) {
        int preco;
        std::string nome;

        if (!(arquivo >> preco)) {
            return false;
        }

        arquivo.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        if (!std::getline(arquivo, nome)) {
            return false;
        }

        if (!carregada.adicionarItem(ItemConta(nome, preco))) {
            return false;
        }
    }

    if (status == 0) {
        carregada.fecharConta();
    }

    carregada.definirIdentificacaoHistorico(data, numero);

    conta = carregada;

    return true;
}

} // namespace

bool ContaRepository::criar(
    Conta& conta, const std::string& pasta) const {

    // Obtém a data atual no formato DDMMAAAA.
    std::time_t agora = std::time(NULL);
    std::tm* dataLocal = std::localtime(&agora);

    if (dataLocal == NULL) {
        return false;
    }

    char data[9];

    if (std::strftime(data, sizeof(data), "%d%m%Y", dataLocal) == 0) {
        return false;
    }

    std::string dataAtual(data);
    std::string caminhoIndice = pasta + "/indice.txt";

    // Descobre o último número utilizado nessa data.
    int ultimoNumero = 0;

    std::ifstream indiceEntrada(caminhoIndice.c_str());

    if (indiceEntrada.is_open()) {
        std::string dataRegistrada;
        int numeroRegistrado;

        while (indiceEntrada >> dataRegistrada >> numeroRegistrado) {
            if (dataRegistrada == dataAtual &&
                numeroRegistrado > ultimoNumero) {

                ultimoNumero = numeroRegistrado;
            }
        }

        if (!indiceEntrada.eof()) {
            return false;
        }
    }

    int proximoNumero = ultimoNumero + 1;

    // Registra o número utilizado.
    std::ofstream indiceSaida(
        caminhoIndice.c_str(), std::ios::app);

    if (!indiceSaida.is_open()) {
        return false;
    }

    indiceSaida << dataAtual << " "
                << proximoNumero << "\n";

    if (!indiceSaida.good()) {
        return false;
    }

    indiceSaida.close();

    // Define a identificação histórica da conta.
    conta.definirIdentificacaoHistorico(
        dataAtual, proximoNumero);

    // Cria o arquivo da conta.
    std::string caminho = montarCaminho(
        pasta, dataAtual, proximoNumero);

    return salvarArquivo(conta, caminho);
}

bool ContaRepository::atualizar(
    const Conta& conta, const std::string& pasta) const {

    if (conta.getDataHistorico().empty() ||
        conta.getNumeroHistorico() <= 0) {
        return false;
    }

    std::string caminho = montarCaminho(
        pasta,
        conta.getDataHistorico(),
        conta.getNumeroHistorico());

    return salvarArquivo(conta, caminho);
}

bool ContaRepository::carregarHistorico(
    std::vector<Conta>& contas,
    const std::string& pasta) const {

    std::string caminhoIndice = pasta + "/indice.txt";

    std::ifstream indice(caminhoIndice.c_str());

    // Se ainda não existe índice, não há histórico registrado.
    if (!indice.is_open()) {
        contas.clear();
        return true;
    }

    std::vector<Conta> carregadas;

    std::string data;
    int numero;

    while (indice >> data >> numero) {
        std::string caminho = montarCaminho(
            pasta, data, numero);

        Conta conta(0, 0);

        if (!carregarArquivo(conta, caminho)) {
            return false;
        }

        carregadas.push_back(conta);
    }

    if (!indice.eof()) {
        return false;
    }

    contas = carregadas;

    return true;
}
