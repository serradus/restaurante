#ifndef MESA_HPP
#define MESA_HPP

#include <string>

class Mesa {
private:
    int id;
    std::string nome;

public:
    Mesa(int id, const std::string& nome);

    int getId() const;
    std::string getNome() const;

    void alterarNome(const std::string& novoNome);
};

#endif
