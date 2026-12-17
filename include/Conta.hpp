#ifndef CONTA_HPP
#define CONTA_HPP

#include <vector>
#include <string>

#include "ItemConta.hpp"

class Conta {
private:
    int id;
    int idMesa;
    std::vector<ItemConta> itens;
    bool aberta;

    std::string dataHistorico;
    int numeroHistorico;
public:
    Conta(int id, int idMesa);

    int getId() const;
    int getIdMesa() const;

    bool adicionarItem(const ItemConta& item);
    bool removerItem(const std::string& nome);

    int calcularTotal() const;

    const std::vector<ItemConta>& getItens() const;
    std::vector<ItemConta> getItensOrdenados() const;

    bool estaAberta() const;
    bool fecharConta();

    bool transferirParaMesa(int novoIdMesa);

    std::string getDataHistorico() const;
    int getNumeroHistorico() const;

    void definirIdentificacaoHistorico(
    const std::string& data, int numero);
};

#endif

