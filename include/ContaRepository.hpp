#ifndef CONTAREPOSITORY_HPP
#define CONTAREPOSITORY_HPP

#include <string>
#include <vector>

#include "Conta.hpp"

class ContaRepository {
public:
    bool criar(Conta& conta, const std::string& pasta) const;

    bool atualizar(const Conta& conta,
                   const std::string& pasta) const;

    bool carregarHistorico(std::vector<Conta>& contas,
                           const std::string& pasta) const;
};

#endif
