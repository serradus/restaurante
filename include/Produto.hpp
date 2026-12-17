#ifndef PRODUTO_HPP
#define PRODUTO_HPP

#include <string>

class Produto {
private:
    int id;
    std::string nome;
    int preco;

public:
    Produto(int id, const std::string& nome, int preco);

    int getId() const;
    std::string getNome() const;
    int getPreco() const;

    void alterarNome(const std::string& novoNome);
    void alterarPreco(int novoPreco);
};

#endif

