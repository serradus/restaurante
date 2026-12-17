#ifndef MESAREPOSITORY_HPP
#define MESAREPOSITORY_HPP

#include <vector>
#include <string>

#include "Mesa.hpp"

class MesaRepository {
public:
    bool salvar(const std::vector<Mesa>& mesas,
                const std::string& caminho) const;

    bool carregar(std::vector<Mesa>& mesas,
                  const std::string& caminho) const;
};

#endif
