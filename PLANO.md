# Plano de implementação

## 1. Arquitetura proposta

O sistema será dividido em três grupos de responsabilidades:

1. **Entidades:** representam mesas, produtos, itens e contas.
2. **Gerenciamento:** coordena as operações do restaurante.
3. **Interface e persistência:** recebem comandos e salvam ou carregam os dados.

Essa separação permitirá substituir futuramente a interface de terminal por uma interface gráfica Qt sem precisar reescrever as regras de negócio.

## 2. Classes e responsabilidades

### `Mesa`

Representa uma mesa do restaurante.

**Atributos:**
- `int id`: identificador interno permanente.
- `std::string nome`: nome da mesa.

O estado de ocupação não será armazenado diretamente. Uma mesa será considerada ocupada quando existir uma conta aberta associada a ela.

### `Produto`

Representa um produto cadastrado no restaurante.

**Atributos:**
- `int id`: identificador interno permanente.
- `std::string nome`.
- `int preco`: preço em centavos.

### `ItemConta`

Representa um produto que foi adicionado a uma conta.

**Atributos:**
- `std::string nome`.
- `int preco`.

Os dados serão copiados do cadastro do produto no momento da inclusão. Assim, alterações ou exclusões posteriores no cadastro não afetarão os itens que já estão nas contas.

### `Conta`

Representa uma conta aberta ou fechada.

**Atributos:**
- `int id`: identificador interno.
- `int idMesa`: identificador da mesa associada.
- `std::vector<ItemConta> itens`.
- `bool aberta`: indica se a conta ainda pode ser modificada.
- Data e número utilizados para identificar o arquivo histórico.

**Responsabilidades:**
- Adicionar um item.
- Remover uma ocorrência de um item.
- Calcular o total.
- Retornar os itens em ordem alfabética para exibição.
- Fechar a conta.

O total não será armazenado: será calculado a partir dos itens atuais.

### `Restaurante`

É a classe responsável por coordenar as operações do sistema.

**Atributos:**
- `std::vector<Mesa> mesas`.
- `std::vector<Produto> produtos`.
- `std::vector<Conta> contas`.

**Responsabilidades:**
- Cadastrar, alterar e excluir mesas.
- Cadastrar, alterar e excluir produtos.
- Abrir e fechar contas.
- Adicionar e remover produtos das contas.
- Transferir contas entre mesas.
- Consultar mesas, produtos e contas.
- Trocar posições de mesas e produtos.

A interface não deverá manipular diretamente os vetores. As operações serão realizadas por meio dos métodos de `Restaurante`.

### `TerminalUI`

Responsável exclusivamente pela interação com o operador.

**Responsabilidades:**
- Ler comandos.
- Interpretar argumentos.
- Converter índices iniciados em 1 para índices iniciados em 0.
- Chamar os métodos de `Restaurante`.
- Exibir resultados e mensagens de erro.

As classes de lógica não deverão utilizar `std::cin` nem `std::cout`.

### Classes de persistência

Serão utilizadas três classes:

- `MesaRepository`: salva e carrega mesas.
- `ProdutoRepository`: salva e carrega produtos.
- `ContaRepository`: cria e atualiza os arquivos das contas na pasta `histórico`.

Essas classes serão responsáveis pelo acesso aos arquivos, mantendo a lógica de negócio independente do formato de armazenamento.

## 3. Containers da STL

A proposta inicial é utilizar poucos containers, escolhendo cada um de acordo com a necessidade.

| Local | Container | Justificativa |
|---|---|---|
| `Restaurante::mesas` | `std::vector<Mesa>` | Mantém a ordem das mesas e permite trocar posições facilmente. |
| `Restaurante::produtos` | `std::vector<Produto>` | Mantém a ordem dos produtos e permite acesso por posição. |
| `Restaurante::contas` | `std::vector<Conta>` | Permite armazenar e percorrer as contas para encontrar a associada a uma mesa. |
| `Conta::itens` | `std::vector<ItemConta>` | Permite repetições, remoção de uma ocorrência e ordenação alfabética. |

Outros recursos da STL:

- `std::string`: armazenamento de nomes e textos.
- `std::ifstream`: leitura de arquivos.
- `std::ofstream`: escrita de arquivos.
- `std::stringstream`: interpretação de linhas e argumentos.
- `std::swap`: troca de posições de elementos
# Plano de implementação

## 1. Arquitetura proposta

O sistema será dividido em três grupos de responsabilidades:

1. **Entidades:** representam mesas, produtos, itens e contas.
2. **Gerenciamento:** coordena as operações do restaurante.
3. **Interface e persistência:** recebem comandos e salvam ou carregam os dados.

Essa separação permitirá substituir futuramente a interface de terminal por uma interface gráfica Qt sem precisar reescrever as regras de negócio.

## 2. Classes e responsabilidades

### `Mesa`

Representa uma mesa do restaurante.

**Atributos:**
- `int id`: identificador interno permanente.
- `std::string nome`: nome da mesa.

O estado de ocupação não será armazenado diretamente. Uma mesa será considerada ocupada quando existir uma conta aberta associada a ela.

### `Produto`

Representa um produto cadastrado no restaurante.

**Atributos:**
- `int id`: identificador interno permanente.
- `std::string nome`.
- `int preco`: preço em centavos.

### `ItemConta`

Representa um produto que foi adicionado a uma conta.

**Atributos:**
- `std::string nome`.
- `int preco`.

Os dados serão copiados do cadastro do produto no momento da inclusão. Assim, alterações ou exclusões posteriores no cadastro não afetarão os itens que já estão nas contas.

### `Conta`

Representa uma conta aberta ou fechada.

**Atributos:**
- `int id`: identificador interno.
- `int idMesa`: identificador da mesa associada.
- `std::vector<ItemConta> itens`.
- `bool aberta`: indica se a conta ainda pode ser modificada.
- Data e número utilizados para identificar o arquivo histórico.

**Responsabilidades:**
- Adicionar um item.
- Remover uma ocorrência de um item.
- Calcular o total.
- Retornar os itens em ordem alfabética para exibição.
- Fechar a conta.

O total não será armazenado: será calculado a partir dos itens atuais.

### `Restaurante`

É a classe responsável por coordenar as operações do sistema.

**Atributos:**
- `std::vector<Mesa> mesas`.
- `std::vector<Produto> produtos`.
- `std::vector<Conta> contas`.

**Responsabilidades:**
- Cadastrar, alterar e excluir mesas.
- Cadastrar, alterar e excluir produtos.
- Abrir e fechar contas.
- Adicionar e remover produtos das contas.
- Transferir contas entre mesas.
- Consultar mesas, produtos e contas.
- Trocar posições de mesas e produtos.

A interface não deverá manipular diretamente os vetores. As operações serão realizadas por meio dos métodos de `Restaurante`.

### `TerminalUI`

Responsável exclusivamente pela interação com o operador.

**Responsabilidades:**
- Ler comandos.
- Interpretar argumentos.
- Converter índices iniciados em 1 para índices iniciados em 0.
- Chamar os métodos de `Restaurante`.
- Exibir resultados e mensagens de erro.

As classes de lógica não deverão utilizar `std::cin` nem `std::cout`.

### Classes de persistência

Serão utilizadas três classes:

- `MesaRepository`: salva e carrega mesas.
- `ProdutoRepository`: salva e carrega produtos.
- `ContaRepository`: cria e atualiza os arquivos das contas na pasta `histórico`.

Essas classes serão responsáveis pelo acesso aos arquivos, mantendo a lógica de negócio independente do formato de armazenamento.

## 3. Containers da STL

A proposta inicial é utilizar poucos containers, escolhendo cada um de acordo com a necessidade.

| Local | Container | Justificativa |
|---|---|---|
| `Restaurante::mesas` | `std::vector<Mesa>` | Mantém a ordem das mesas e permite trocar posições facilmente. |
| `Restaurante::produtos` | `std::vector<Produto>` | Mantém a ordem dos produtos e permite acesso por posição. |
| `Restaurante::contas` | `std::vector<Conta>` | Permite armazenar e percorrer as contas para encontrar a associada a uma mesa. |
| `Conta::itens` | `std::vector<ItemConta>` | Permite repetições, remoção de uma ocorrência e ordenação alfabética. |

Outros recursos da STL:

- `std::string`: armazenamento de nomes e textos.
- `std::ifstream`: leitura de arquivos.
- `std::ofstream`: escrita de arquivos.
- `std::stringstream`: interpretação de linhas e argumentos.
- `std::swap`: troca de posições de elementos.

### Sobre os identificadores

A posição de um elemento no `vector` não deverá ser sua identidade permanente.

Cada mesa, produto e conta terá um ID próprio. A posição será utilizada apenas como referência para as operações solicitadas pela interface.

Isso evita que a transferência de uma conta ou a reorganização das mesas cause associações incorretas.

## 4. Etapas de implementação

Cada etapa deverá terminar com um programa que compila e possui funcionalidades que podem ser testadas antes de avançar.

### Etapa 1 — Estrutura inicial

Criar a estrutura de diretórios e os arquivos iniciais:

```text
include/
src/
main.cpp
```

Criar um programa mínimo que compile e execute.

**Teste:** executar o programa e verificar uma mensagem simples no terminal.

### Etapa 2 — Classe `Mesa`

Criar:
- `include/Mesa.hpp`
- `src/Mesa.cpp`

Implementar construtor, getters e alteração do nome.

**Teste:** criar uma mesa e consultar seu ID e nome.

### Etapa 3 — Classe `Produto`

Criar:
- `include/Produto.hpp`
- `src/Produto.cpp`

Implementar construtor, getters e alteração de nome e preço.

**Teste:** criar um produto, consultar seus dados e alterar seu preço.

### Etapa 4 — Classe `ItemConta`

Criar:
- `include/ItemConta.hpp`
- `src/ItemConta.cpp`

Implementar o armazenamento de nome e preço copiados do cadastro.

**Teste:** criar um item e verificar que seus dados não mudam quando o produto original é alterado.

### Etapa 5 — Classe `Conta`: operações básicas

Criar:
- `include/Conta.hpp`
- `src/Conta.cpp`

Implementar:
- Adicionar itens.
- Remover uma ocorrência.
- Calcular o total.
- Consultar os itens.

**Teste:** adicionar produtos repetidos, remover um deles e conferir o total.

### Etapa 6 — Classe `Conta`: fechamento e ordenação

Completar a classe com controle de status e consulta dos itens em ordem alfabética.

**Teste:** verificar a ordenação, fechar uma conta e confirmar que ela não aceita novas modificações.

### Etapa 7 — Classe `Restaurante`: cadastros

Criar:
- `include/Restaurante.hpp`
- `src/Restaurante.cpp`

Implementar o gerenciamento de mesas e produtos:
- Cadastrar.
- Alterar.
- Excluir.
- Listar.
- Trocar posições.

**Teste:** cadastrar várias mesas e produtos, alterar dados e trocar posições.

### Etapa 8 — Classe `Restaurante`: contas

Implementar:
- Abertura de contas.
- Fechamento de contas.
- Adição e remoção de itens.
- Transferência entre mesas.

**Teste:** abrir uma conta, adicionar produtos, transferi-la para outra mesa e fechá-la. Verificar também as operações inválidas.

### Etapa 9 — Persistência de mesas e produtos

Criar:
- `MesaRepository`
- `ProdutoRepository`

Implementar gravação e leitura dos respectivos arquivos.

**Teste:** cadastrar dados, encerrar o programa, executá-lo novamente e verificar se os dados foram recuperados.

### Etapa 10 — Persistência das contas

Criar `ContaRepository`.

Implementar:
- Criação dos arquivos de histórico.
- Atualização dos arquivos quando as contas forem modificadas.
- Registro do status de fechamento.
- Numeração diária sem reutilização.

**Teste:** abrir uma conta, modificá-la, fechar o programa e verificar os arquivos. Conferir também a numeração diária.

### Etapa 11 — Interface de terminal

Criar:
- `include/TerminalUI.hpp`
- `src/TerminalUI.cpp`

Implementar a leitura e interpretação dos comandos descritos em `DESCRICAO.md`.

**Teste:** executar os exemplos do projeto e verificar as mensagens e os comportamentos esperados.

### Etapa 12 — Integração e testes finais

Integrar todas as classes, revisar erros e testar situações inválidas.

**Teste:** percorrer os exemplos completos, testar persistência e verificar as regras de negócio.

## 5. Organização final dos arquivos

A estrutura prevista para o projeto é:

```text
restaurante/
├── include/
│   ├── Mesa.hpp
│   ├── Produto.hpp
│   ├── ItemConta.hpp
│   ├── Conta.hpp
│   ├── Restaurante.hpp
│   ├── TerminalUI.hpp
│   ├── MesaRepository.hpp
│   ├── ProdutoRepository.hpp
│   └── ContaRepository.hpp
│
├── src/
│   ├── Mesa.cpp
│   ├── Produto.cpp
│   ├── ItemConta.cpp
│   ├── Conta.cpp
│   ├── Restaurante.cpp
│   ├── TerminalUI.cpp
│   ├── MesaRepository.cpp
│   ├── ProdutoRepository.cpp
│   └── ContaRepository.cpp
│
├── dados/
│   ├── mesas.txt
│   └── produtos.txt
│
├── histórico/
├── exemplos/
├── main.cpp
├── README.md
├── DESCRICAO.md
├── AGENTS.md
└── PLANO.md
```

## 6. Decisões gerais de implementação

- Não criar uma classe para cada container. `Restaurante` será responsável por gerenciar os vetores de mesas, produtos e contas.
- Não misturar persistência com entidades. `Mesa`, por exemplo, não deverá saber como salvar a si mesma em um arquivo.
- Não misturar terminal com lógica. Futuramente, a interface Qt poderá chamar `Restaurante` sem precisar reescrever as regras do sistema.
- Priorizar testes pequenos e incrementais.
- Não avançar para a próxima etapa enquanto a anterior não compilar e funcionar corretamente.

## 7. Primeiro objetivo

Começar pelas classes `Mesa`, `Produto` e `ItemConta`.

São classes pequenas e independentes, ideais para praticar construtores, atributos privados, métodos e containers da STL antes de lidar com a coordenação do sistema.

A implementação deverá seguir o padrão C++11 definido nas instruções do projeto.
