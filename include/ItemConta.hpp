#ifndef ITEMCONTA_HPP
#define ITEMCONTA_HPP

#include <string>

class ItemConta {
private:
    std::string nome;
    int preco;

public:
    ItemConta(const std::string& nome, int preco);

    std::string getNome() const;
    int getPreco() const;

    bool operator<(const ItemConta& outro) const;
};

#endif
