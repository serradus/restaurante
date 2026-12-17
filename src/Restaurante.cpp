#include "Restaurante.hpp"

#include <algorithm>

Restaurante::Restaurante()
    : caminhoHistorico("histórico") {

    proximoIdMesa = 1;
    proximoIdProduto = 1;
    proximoIdConta = 1;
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
    // Não permite excluir uma mesa que possui conta aberta.
    for (std::vector<Conta>::const_iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->estaAberta() && it->getIdMesa() == id) {
            return false;
        }
    }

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

bool Restaurante::cadastrarProduto(
    const std::string& nome, int preco) {

    if (nome.empty() || preco <= 0) {
        return false;
    }

    if (nomesProdutos.count(nome) > 0) {
        return false;
    }

    Produto produto(proximoIdProduto, nome, preco);

    produtos.insert(std::make_pair(proximoIdProduto, produto));
    ordemProdutos.push_back(proximoIdProduto);
    nomesProdutos.insert(nome);

    proximoIdProduto++;

    return true;
}

bool Restaurante::alterarProduto(
    int id, const std::string& novoNome, int novoPreco) {

    if (novoNome.empty() || novoPreco <= 0) {
        return false;
    }

    std::map<int, Produto>::iterator it = produtos.find(id);

    if (it == produtos.end()) {
        return false;
    }

    std::string nomeAntigo = it->second.getNome();

    if (novoNome != nomeAntigo &&
        nomesProdutos.count(novoNome) > 0) {
        return false;
    }

    nomesProdutos.erase(nomeAntigo);
    nomesProdutos.insert(novoNome);

    it->second.alterarNome(novoNome);
    it->second.alterarPreco(novoPreco);

    return true;
}

bool Restaurante::excluirProduto(int id) {
    std::map<int, Produto>::iterator it = produtos.find(id);

    if (it == produtos.end()) {
        return false;
    }

    nomesProdutos.erase(it->second.getNome());
    produtos.erase(it);

    for (std::vector<int>::iterator pos = ordemProdutos.begin();
         pos != ordemProdutos.end(); ++pos) {

        if (*pos == id) {
            ordemProdutos.erase(pos);
            break;
        }
    }

    return true;
}

bool Restaurante::trocarPosicoesProdutos(
    std::size_t posicao1, std::size_t posicao2) {

    if (posicao1 >= ordemProdutos.size() ||
        posicao2 >= ordemProdutos.size()) {
        return false;
    }

    std::swap(ordemProdutos[posicao1], ordemProdutos[posicao2]);

    return true;
}

const Produto* Restaurante::buscarProdutoPorId(int id) const {
    std::map<int, Produto>::const_iterator it = produtos.find(id);

    if (it == produtos.end()) {
        return NULL;
    }

    return &(it->second);
}

std::vector<Produto> Restaurante::getProdutos() const {
    std::vector<Produto> lista;

    for (std::vector<int>::const_iterator it = ordemProdutos.begin();
         it != ordemProdutos.end(); ++it) {

        std::map<int, Produto>::const_iterator produto =
            produtos.find(*it);

        if (produto != produtos.end()) {
            lista.push_back(produto->second);
        }
    }

    return lista;
}

int Restaurante::abrirConta(int idMesa) {
    bool mesaExiste = false;

    for (std::vector<Mesa>::const_iterator it = mesas.begin();
         it != mesas.end(); ++it) {

        if (it->getId() == idMesa) {
            mesaExiste = true;
            break;
        }
    }

    if (!mesaExiste) {
        return -1;
    }

    for (std::vector<Conta>::const_iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->estaAberta() && it->getIdMesa() == idMesa) {
            return -1;
        }
    }

    Conta novaConta(proximoIdConta, idMesa);

    if (!repositorioContas.criar(
            novaConta, caminhoHistorico)) {
        return -1;
    }

    contas.push_back(novaConta);

    proximoIdConta++;

    return novaConta.getId();
}

bool Restaurante::transferirConta(
    int idConta, int novoIdMesa) {

    Conta* conta = NULL;

    for (std::vector<Conta>::iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->getId() == idConta) {
            conta = &(*it);
            break;
        }
    }

    if (conta == NULL || !conta->estaAberta()) {
        return false;
    }

    // Verifica se a mesa de destino existe.
    bool mesaExiste = false;

    for (std::vector<Mesa>::const_iterator it = mesas.begin();
         it != mesas.end(); ++it) {

        if (it->getId() == novoIdMesa) {
            mesaExiste = true;
            break;
        }
    }

    if (!mesaExiste || novoIdMesa == conta->getIdMesa()) {
        return false;
    }

    // Verifica se a mesa de destino está livre.
    for (std::vector<Conta>::const_iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->estaAberta() &&
            it->getIdMesa() == novoIdMesa) {
            return false;
        }
    }

int mesaAntiga = conta->getIdMesa();

if (!conta->transferirParaMesa(novoIdMesa)) {
    return false;
}

if (!repositorioContas.atualizar(
        *conta, caminhoHistorico)) {

    conta->transferirParaMesa(mesaAntiga);
    return false;
}

return true;
}

bool Restaurante::adicionarProdutoNaConta(
    int idConta, int idProduto) {

    Conta* conta = NULL;

    for (std::vector<Conta>::iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->getId() == idConta) {
            conta = &(*it);
            break;
        }
    }

    if (conta == NULL || !conta->estaAberta()) {
        return false;
    }

    std::map<int, Produto>::const_iterator it =
        produtos.find(idProduto);

    if (it == produtos.end()) {
        return false;
    }

ItemConta item(it->second.getNome(), it->second.getPreco());

Conta contaAnterior = *conta;

if (!conta->adicionarItem(item)) {
    return false;
}

if (!repositorioContas.atualizar(
        *conta, caminhoHistorico)) {

    *conta = contaAnterior;
    return false;
}

return true;
}

bool Restaurante::removerProdutoDaConta(
    int idConta, const std::string& nome) {

    for (std::vector<Conta>::iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->getId() == idConta) {
            Conta contaAnterior = *it;

            if (!it->removerItem(nome)) {
                return false;
            }

            if (!repositorioContas.atualizar(
                    *it, caminhoHistorico)) {

                *it = contaAnterior;
                return false;
            }

            return true;
        }
    }

    return false;
}

bool Restaurante::fecharConta(int idConta) {
    for (std::vector<Conta>::iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->getId() == idConta) {
            Conta contaAnterior = *it;

            if (!it->fecharConta()) {
                return false;
            }

            if (!repositorioContas.atualizar(
                    *it, caminhoHistorico)) {

                *it = contaAnterior;
                return false;
            }

            return true;
        }
    }

    return false;
}

const Conta* Restaurante::buscarContaPorId(int idConta) const {
    for (std::vector<Conta>::const_iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->getId() == idConta) {
            return &(*it);
        }
    }

    return NULL;
}

const std::vector<Conta>& Restaurante::getContas() const {
    return contas;
}

void Restaurante::restaurarMesas(
    const std::vector<Mesa>& mesasCarregadas) {

    mesas = mesasCarregadas;
    proximoIdMesa = 1;

    for (std::vector<Mesa>::const_iterator it = mesas.begin();
         it != mesas.end(); ++it) {

        if (it->getId() >= proximoIdMesa) {
            proximoIdMesa = it->getId() + 1;
        }
    }
}

void Restaurante::restaurarProdutos(
    const std::vector<Produto>& produtosCarregados) {

    produtos.clear();
    ordemProdutos.clear();
    nomesProdutos.clear();

    proximoIdProduto = 1;

    for (std::vector<Produto>::const_iterator it =
             produtosCarregados.begin();
         it != produtosCarregados.end(); ++it) {

        produtos.insert(std::make_pair(it->getId(), *it));
        ordemProdutos.push_back(it->getId());
        nomesProdutos.insert(it->getNome());

        if (it->getId() >= proximoIdProduto) {
            proximoIdProduto = it->getId() + 1;
        }
    }
}

bool Restaurante::carregarContas() {
    std::vector<Conta> carregadas;

    if (!repositorioContas.carregarHistorico(
            carregadas, caminhoHistorico)) {
        return false;
    }

    contas = carregadas;
    proximoIdConta = 1;

    for (std::vector<Conta>::const_iterator it = contas.begin();
         it != contas.end(); ++it) {

        if (it->getId() >= proximoIdConta) {
            proximoIdConta = it->getId() + 1;
        }
    }

    return true;
}
