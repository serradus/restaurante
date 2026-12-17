#include <iostream>
#include <vector>
#include <algorithm>
#include <cstddef>

#include "ItemConta.hpp"

int main() {
    std::vector<ItemConta> itens;

    itens.push_back(ItemConta("Refrigerante", 500));
    itens.push_back(ItemConta("Agua", 300));
    itens.push_back(ItemConta("Suco", 700));
    itens.push_back(ItemConta("Agua", 300));

    std::sort(itens.begin(), itens.end());

    for (std::size_t i = 0; i < itens.size(); i++) {
        std::cout << itens[i].getNome()
                  << " - "
                  << itens[i].getPreco()
                  << " centavos"
                  << std::endl;
    }

    return 0;
}
