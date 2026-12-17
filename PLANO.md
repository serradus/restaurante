# Plano de implementação

## 1. Objetivo e arquitetura

O sistema será desenvolvido em C++11, utilizando somente a biblioteca padrão.

O programa organiza os pedidos de um restaurante, permitindo gerenciar mesas, produtos e contas. Não será responsável por processar pagamentos.

A arquitetura será dividida em três grupos:

1. **Entidades:** representam mesas, produtos, itens e contas.
2. **Gerenciamento:** coordena as operações do restaurante e aplica as regras de negócio.
3. **Interface e persistência:** recebem comandos do operador e salvam ou carregam os dados.

A interface será inicialmente feita no terminal. A lógica ficará separada dela para permitir uma futura interface gráfica com Qt sem precisar reescrever as regras de negócio.

## 2. Classes e responsabilidades

### `Mesa`

Representa uma mesa do restaurante.

**Atributos:**
- `int id`: identificador permanente.
- `std::string nome`: nome da mesa.

**Responsabilidades:**
- Armazenar seu identificador e nome.
- Permitir a alteração do nome.

A ocupação não será armazenada diretamente na classe. Uma mesa será considerada ocupada quando existir uma conta aberta associada a ela.

### `Produto`

Representa um produto cadastrado no restaurante.

**Atributos:**
- `int id`: identificador permanente.
- `std::string nome`.
- `int preco`: preço em centavos.

**Responsabilidades:**
- Armazenar os dados do produto.
- Permitir a alteração do nome e do preço.

### `ItemConta`

Representa um produto que foi adicionado a uma conta.

**Atributos:**
- `std::string nome`.
- `int preco`.

O nome e o preço serão copiados do cadastro do produto no momento da inclusão. Assim, alterações ou exclusões posteriores no cadastro não afetarão os itens que já estão nas contas.

**Operador:**
- `operator<`: compara os nomes dos itens em ordem alfabética.

Esse operador permitirá utilizar `std::sort` diretamente sobre objetos `ItemConta`.

### `Conta`

Representa uma conta associada a uma mesa.

**Atributos:**
- `int id`: identificador interno.
- `int idMesa`: identificador da mesa associada.
- `std::vector<ItemConta> itens`: produtos presentes na conta.
- `bool aberta`: indica se a conta ainda pode ser modificada.
- Data e número utilizados para identificar o arquivo histórico.

**Responsabilidades:**
- Adicionar itens.
- Remover uma ocorrência de um item.
- Calcular o valor total.
- Retornar os itens em ordem alfabética.
- Fechar a conta.
- Impedir modificações depois do fechamento.

O total não será armazenado: será calculado a partir dos itens presentes na conta.

A consulta dos itens em ordem alfabética utilizará `std::sort`. Para não modificar a ordem original dos itens armazenados, a consulta poderá ordenar uma cópia do vetor.

### `Restaurante`

É a classe responsável por coordenar as operações do sistema.

**Atributos e containers:**

- `std::vector<Mesa> mesas`: armazena as mesas na ordem de exibição.
- `std::map<int, Produto> produtos`: armazena os produtos associados aos seus IDs.
- `std::vector<int> ordemProdutos`: guarda a ordem de exibição dos produtos por meio de seus IDs.
- `std::set<std::string> nomesProdutos`: mantém os nomes dos produtos cadastrados, impedindo duplicatas.
- `std::vector<Conta> contas`: armazena as contas abertas e fechadas.

Também será necessário manter os próximos identificadores disponíveis para mesas, produtos e contas.

**Responsabilidades:**
- Cadastrar, alterar e excluir mesas.
- Cadastrar, alterar e excluir produtos.
- Listar mesas e produtos.
- Abrir e fechar contas.
- Adicionar e remover produtos das contas.
- Transferir contas entre mesas.
- Consultar contas.
- Trocar posições de mesas e produtos.
- Verificar as regras de negócio antes de executar operações.

A interface não manipulará diretamente os containers. Todas as operações passarão pelos métodos de `Restaurante`.

### `TerminalUI`

Responsável exclusivamente pela interação com o operador.

**Responsabilidades:**
- Ler comandos do terminal.
- Interpretar os argumentos.
- Converter índices iniciados em 1 para índices iniciados em 0, quando necessário.
- Chamar os métodos de `Restaurante`.
- Exibir resultados e mensagens de erro.

As classes de lógica não utilizarão `std::cin` nem `std::cout`.

### Classes de persistência

Serão utilizadas três classes.

#### `MesaRepository`

Responsável por:
- Salvar as mesas em arquivo.
- Carregar as mesas ao iniciar o programa.

#### `ProdutoRepository`

Responsável por:
- Salvar os produtos em arquivo.
- Preservar seus IDs e sua ordem de exibição.
- Carregar os produtos ao iniciar o programa.
- Reconstruir o container de nomes cadastrados.

#### `ContaRepository`

Responsável por:
- Criar os arquivos das contas na pasta `histórico`.
- Atualizar os arquivos quando as contas forem modificadas.
- Registrar o estado aberto ou fechado.
- Controlar a numeração diária dos arquivos.
- Carregar o histórico de contas.

As classes de persistência cuidarão do acesso aos arquivos, mantendo as entidades independentes do armazenamento.

## 3. Containers e algoritmos da STL

Cada container será utilizado de acordo com a necessidade da funcionalidade.

| Local | Recurso | Justificativa |
|---|---|---|
| `Restaurante::mesas` | `std::vector<Mesa>` | Mantém a ordem das mesas e permite trocar suas posições. |
| `Restaurante::produtos` | `std::map<int, Produto>` | Permite localizar produtos pelo ID e manter seus identificadores associados aos objetos. |
| `Restaurante::ordemProdutos` | `std::vector<int>` | Mantém a ordem de exibição dos produtos sem depender da ordenação das chaves do mapa. |
| `Restaurante::nomesProdutos` | `std::set<std::string>` | Impede o cadastro de produtos com nomes duplicados. |
| `Restaurante::contas` | `std::vector<Conta>` | Armazena as contas e permite percorrê-las para localizar a conta associada a uma mesa. |
| `Conta::itens` | `std::vector<ItemConta>` | Permite repetir produtos, remover uma ocorrência e ordenar os itens. |

### Outros recursos da STL

- `std::string`: armazenamento de nomes e textos.
- `std::ifstream`: leitura de arquivos.
- `std::ofstream`: escrita de arquivos.
- `std::stringstream`: interpretação de linhas e argumentos.
- `std::swap`: troca de posições de elementos.
- `std::sort`: ordenação de objetos `ItemConta`.

### Requisitos específicos da STL

O projeto deverá demonstrar os seguintes requisitos:

**1. Utilização de `std::map`**

O mapa de produtos utilizará o ID como chave e o objeto `Produto` como valor.

Isso permitirá localizar um produto pelo seu identificador sem precisar percorrer todos os produtos cadastrados.

**2. Utilização de `std::set`**

O conjunto `nomesProdutos` armazenará os nomes dos produtos cadastrados.

Antes de cadastrar ou alterar um produto, o sistema verificará se o nome já está sendo utilizado. Ao alterar ou excluir um produto, o conjunto também será atualizado.

A comparação dos nomes será exata e sensível a maiúsculas e minúsculas, conforme as regras do sistema.

**3. Utilização de `std::sort` com operador de classe**

A classe `ItemConta` terá um `operator<` que comparará os nomes dos itens.

Assim, será possível utilizar `std::sort` diretamente sobre um vetor de objetos `ItemConta`, sem precisar fornecer uma função de comparação externa.

A ordenação será utilizada pelo comando `verconta`, inclusive quando houver produtos repetidos.

### Sobre os identificadores e a ordem dos produtos

A posição de um elemento em um container não será sua identidade permanente.

Cada mesa, produto e conta terá um ID próprio.

No caso dos produtos:
- O `map` será responsável por armazenar e localizar os produtos.
- O `vector` de IDs será responsável por manter a ordem de exibição.
- A troca de posições modificará somente o vetor de ordem, sem alterar os IDs dos produtos.

Dessa maneira, será possível utilizar o `map` sem perder a funcionalidade de `ordenarprodutos`.

Os índices apresentados ao operador começarão em 1. Internamente, a interface fará as conversões necessárias.

## 4. Etapas de implementação

Cada etapa deverá terminar com um programa que compile e possua funcionalidades que possam ser testadas antes de avançar.

### Etapa 1 — Estrutura inicial

Criar a estrutura de diretórios e os arquivos iniciais:

- `include/`
- `src/`
- `src/main.cpp`

Criar um programa mínimo que compile e execute.

**Teste:** executar o programa e verificar uma mensagem simples no terminal.

### Etapa 2 — Classe `Mesa`

Criar:
- `include/Mesa.hpp`
- `src/Mesa.cpp`

Implementar:
- Construtor.
- Getters.
- Alteração do nome.

**Teste:** criar uma mesa, consultar seu ID e nome e alterar seu nome.

### Etapa 3 — Classe `Produto`

Criar:
- `include/Produto.hpp`
- `src/Produto.cpp`

Implementar:
- Construtor.
- Getters.
- Alteração do nome.
- Alteração do preço.

**Teste:** criar um produto, consultar seus dados e alterar seu nome e preço.

### Etapa 4 — Classe `ItemConta`

Criar:
- `include/ItemConta.hpp`
- `src/ItemConta.cpp`

Implementar:
- Armazenamento do nome e preço.
- `operator<` para comparação alfabética.

**Teste:** criar vários itens, comparar objetos e utilizar `std::sort` para verificar a ordenação alfabética.

### Etapa 5 — Classe `Conta`: operações básicas

Criar:
- `include/Conta.hpp`
- `src/Conta.cpp`

Implementar:
- Adicionar itens.
- Remover uma ocorrência.
- Calcular o total.
- Consultar os itens.

**Teste:** adicionar produtos repetidos, remover apenas uma ocorrência e conferir o total.

### Etapa 6 — Classe `Conta`: fechamento e ordenação

Completar a classe com:
- Controle de estado aberto ou fechado.
- Impedimento de modificações após o fechamento.
- Consulta dos itens em ordem alfabética utilizando `std::sort`.

**Teste:** verificar a ordenação, fechar uma conta e confirmar que ela não aceita novas modificações. Testar também o fechamento de uma conta vazia.

### Etapa 7 — Classe `Restaurante`: gerenciamento de mesas

Criar:
- `include/Restaurante.hpp`
- `src/Restaurante.cpp`

Implementar o gerenciamento de mesas utilizando `std::vector<Mesa>`.

Implementar:
- Cadastro.
- Alteração.
- Exclusão.
- Listagem.
- Troca de posições.
- Verificação de nomes duplicados.

**Teste:** cadastrar várias mesas, alterar nomes, excluir mesas e trocar suas posições. Verificar também as operações inválidas.

### Etapa 8 — Classe `Restaurante`: gerenciamento de produtos

Implementar o gerenciamento de produtos utilizando:
- `std::map<int, Produto>`.
- `std::vector<int>`.
- `std::set<std::string>`.

Implementar:
- Cadastro.
- Alteração.
- Exclusão.
- Listagem.
- Troca de posições.

**Teste:** cadastrar produtos, localizar pelo ID, alterar preços e nomes, excluir produtos e trocar suas posições. Verificar que nomes duplicados não são aceitos e que a ordem de exibição é preservada.

### Etapa 9 — Classe `Restaurante`: gerenciamento de contas

Implementar:
- Abertura de contas.
- Fechamento de contas.
- Associação entre contas e mesas.
- Adição e remoção de itens.
- Transferência de contas entre mesas.
- Consulta de contas.
- Verificação da ocupação das mesas.

**Teste:** abrir uma conta, adicionar produtos, remover itens, transferi-la para outra mesa e fechá-la. Testar também as operações inválidas e a transferência de uma conta vazia.

### Etapa 10 — Persistência de mesas e produtos

Criar:
- `include/MesaRepository.hpp`
- `src/MesaRepository.cpp`
- `include/ProdutoRepository.hpp`
- `src/ProdutoRepository.cpp`

Implementar a gravação e leitura dos arquivos de mesas e produtos.

A persistência deverá preservar os IDs e a ordem de exibição dos produtos.

**Teste:** cadastrar dados, encerrar o programa, executá-lo novamente e verificar se os dados foram recuperados corretamente.

### Etapa 11 — Persistência das contas

Criar:
- `include/ContaRepository.hpp`
- `src/ContaRepository.cpp`

Implementar:
- Criação dos arquivos de histórico.
- Atualização dos arquivos quando as contas forem modificadas.
- Registro explícito do estado aberto ou fechado.
- Numeração diária sem reutilização.
- Carregamento do histórico.

**Teste:** abrir uma conta, modificá-la, fechar o programa e verificar os arquivos. Executar novamente e conferir a recuperação dos dados e a numeração diária.

### Etapa 12 — Interface de terminal

Criar:
- `include/TerminalUI.hpp`
- `src/TerminalUI.cpp`

Implementar a leitura e interpretação dos comandos descritos em `DESCRICAO.md`.

Implementar:
- Leitura dos argumentos na mesma linha.
- Reconhecimento dos comandos.
- Conversão dos índices.
- Exibição dos resultados.
- Exibição de mensagens de erro.

**Teste:** executar os comandos descritos nos exemplos do projeto e verificar as mensagens e os comportamentos esperados.

### Etapa 13 — Integração e testes finais

Integrar todas as classes e revisar o funcionamento geral.

Verificar:
- Regras de negócio.
- Persistência.
- Operações inválidas.
- Repetição e remoção de produtos.
- Transferência de contas.
- Fechamento de contas.
- Ordenação alfabética.
- Utilização de `map`, `set` e `sort` com `operator<`.

**Teste:** executar os exemplos completos do projeto e testar situações válidas e inválidas.

## 5. Organização dos arquivos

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
│   ├── main.cpp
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
├── README.md
├── DESCRICAO.md
├── AGENTS.md
└── PLANO.md
```

O comando de compilação continuará sendo:

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
```

## 6. Decisões gerais de implementação

- Utilizar C++11 e somente a biblioteca padrão.
- Não utilizar `new` nem `delete`.
- Preferir armazenar objetos diretamente nos containers.
- Manter uma classe por par de arquivos `.hpp` e `.cpp`.
- Não misturar persistência com entidades.
- Não misturar interface de terminal com lógica de negócio.
- Não criar classes desnecessárias apenas para encapsular containers.
- Não utilizar recursos ainda não estudados sem antes discutir sua necessidade.
- Testar cada funcionalidade antes de avançar.
- Não avançar para a próxima etapa enquanto a anterior não compilar e funcionar corretamente.
- Não alterar as regras descritas em `DESCRICAO.md` sem antes discutir a mudança.

## 7. Primeiro objetivo

Começar pela estrutura inicial do projeto e, em seguida, desenvolver as classes `Mesa`, `Produto` e `ItemConta`.

Essas classes são pequenas e independentes, ideais para praticar construtores, atributos privados, métodos, operadores e containers da STL antes de implementar o gerenciamento completo do restaurante.

A implementação deverá seguir o padrão C++11 definido nas instruções do projeto.
