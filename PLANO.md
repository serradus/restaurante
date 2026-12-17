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
