#ifndef PRODUTOREPOSITORY_HPP
#define PRODUTOREPOSITORY_HPP

#include <vector>
#include <string>

#include "Produto.hpp"

class ProdutoRepository {
public:
    bool salvar(const std::vector<Produto>& produtos,
                const std::string& caminho) const;

    bool carregar(std::vector<Produto>& produtos,
                  const std::string& caminho) const;
};

#endif
