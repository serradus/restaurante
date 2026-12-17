# Descrição do sistema

O sistema serve pra organizar os pedidos de um restaurante, o programa não efetua os pagamentos, apenas registra.<br>
Ele deve poder registrar e deletar produtos, tal como também deve registrar e deletar mesas, já que isso são coisas mutaveis.<br>
Ele deve poder abrir contas associadas a uma mesa, também deve poder fechar a conta.<br>
Posteriormente pretendo que esse programa tenha uma GUI usando QT, mas isso será feito APENAS depois que toda a estrutura base estiver feita<br>
Devido a intenção de fazar uma GUI posteriormente, a interface deve ser separada da lógica.<br>
O programa deve ter persistencia

## Nome e ideia

O sistema é um programa de caixa de restaurante.<br>
Serve para que o operador do caixa possa organizar os pedidos.

## O que o sistema guarda

O sistema pode cadastrar:
- Mesas, que possuem:
  - nome
  - bool de ocupado ou livre
- Produtos, que possuem:
  - nome
  - preço
- Contas
  - mesa associada
  - produtos

## O que dá para fazer

Comando "registrarmesa" que cria uma mesa dentro de uma lista de mesas, pede um nome e mostra "mesa (nome) criada"<br>
Comando "alterarmesa" que pede a posição da lista de uma mesa existente que o usuario quer alterar e um novo nome, muda o nome da mesa para o novo nome e mostrar "mesa alterada"<br>
Comando "deletarmesa" que pede a posição da mesa que o usuario quer deletar e deleta essa mesa da lista de mesas, mostra "mesa deletada"<br>
Comando "listarmesas" que mostra a lista com todas as mesas dentro dela e diz quais estão livres e quais já tem contas associadas<br>
Comando "registrarproduto" que cria um produto dentro de uma lista de produtos, pede o nome e o preço do produto e mostra "produto (nome) - (preço) criado"<br>
Comando "alterarproduto" que muda o nome e preço do produto, pede apenas a posição do produto na lista e mostra "produto alterado"<br>
Comando "deletarproduto" que remove um produto da lista de produto, pede apenas a posição do produto na lista e mostra "produto deletado"<br>
Comando "listarprodutos" que mostra a lista com todos os produtos e o preço de cada um.<br>
Comando "abrirconta" que abre uma conta e pede a posição de uma mesa pra associar com a conta, mostra "conta da mesa (nome da mesa) aberta"<br>
Comando "fecharconta" que fecha uma conta, removendo da lista de contas abertas e pede a posição da mesa da conta, mostra "conta da mesa (nome da mesa) fechada"<br>
Comando "adicionarproduto" que pede primeiro um produto e depois uma mesa com conta aberta, adicionando o produto a conta dessa mesa, mostra "(produto) adicionado à mesa (nome da mesa)".<br>
Comando "removerproduto" que pede uma mesa com conta aberta e remove um produto da conta, mostra "Produto removido"<br>
Comando "mudarmesas" que troca a conta de uma mesa, pede uma mesa com conta e uma mesa livre, mostra "conta da mesa (mesa anterior) movida para (mesa nova)"<br>
Comando "verconta" que pede a posição de uma mesa e mostrar todos os produtos em orden alfabética e o valor total da conta associada a essa mesa<br>
Comando "ordenarmesas" que recebe o número de duas mesas e troca a posição delas na lista.<br>
Comando "ordenarprodutos" que recebe o númwro de dois produtos e troca a posição deles na lista.<br>
Todas as mesas ficam salvas e seus dados ficam salvas em um arquivo e não apenas na memória.<br>
Todos os produtos e seus dados ficam salvos em um arquivo.<br>
Os arquivos das mesas e dos produtos são arquivos diferentes.

## Regras

Quando um produto é registrado, ele deve ter um nome e um preço.<br>
Não pode existir mais de um produto com o mesmo nome.<br>
Produtos diferentes podem ter o mesmo preço.<br>
O nome e o preço de um produto podem ser alterados.<br>
Só um produto que existe pode ser deletado.<br>
Quando uma mesa é registrada, ela deve ter um nome.<br>
Não pode existir mais de uma mesa com o mesmo nome<br>
O nome de uma mesa pode ser alterado.<br>
Uma mesa que existe pode ser deletada.<br>
Quando uma conta vai ser aberta, ela deve ser associada a uma mesa.<br>
Não se pode abrir uma conta sem associar ela a uma mesa.<br>
Uma conta é associada a uma mesa e guarda uma quantidade de produtos.<br>
Produtos são colocados em contas e as contas são associadas a uma mesa.<br>
Um produto pode ser colocado em uma conta mais de uma vez.<br>
As contas devem permitir que vários produtos sejam colocados nela.<br>
Só um produto que está na conta pode ser removido<br>
A conta calcula um valor somando o preço de todos os produtos nela, incluindo os que aparecem mais de uma vez.<br>
Toda conta deve ter uma mesa associada.<br>
Apenas uma conta por mesa.<br>
Uma mesa com uma conta associada é uma mesa ocupada.<br>
Uma mesa sem uma conta associada é uma mesa livre.<br>
Se o preço de um produto é alterado mas já existe uma conta com esse produto, o preço do produto na conta deve ser preservado.<br>
Se um produto for deletado mas já existe uma conta com esse produto, o produto deve permanecer na conta.<br>
Não é possível deletar uma mesa ocupada.<br>
Uma mesa pode não ter uma conta associada, nesse caso ela está livre para que uma conta seja associada a ela.<br>
Só é possivel criar uma conta para uma mesa caso já não exista uma conta associada a ela.<br>
Não se pode associar uma conta a uma mesa que não existe.<br>
Uma conta já associada a uma mesa pode ser associada a outra mesa, nesse caso, a conta deixa de ser associada a mesa antiga e passa a ser associada a outra mesa.<br>
Uma conta vazia pode ser fechada como qualquer outra conta.<br>
Quando uma conta é fechada, a mesa associada a ela deve se tornar livre<br>
Quando uma conta é aberta, ela deve ser salva em um arquivo dentro de uma pasta chamada "histórico".<br>
Os nomes dos arquivos salvos na pasta "histórico" devem seguir um padrão com a data e um número crescente, exemplo: "04122026_7" seria a sétima conta aberta no dia 04/12/2026.<br>
O arquivo da conta é atualizado sempre que a conta é modificada.<br>
Uma conta fechada não pode ser modificada.<br>
Os argumentos de um comando sempre devem estar na mesma linha.<br>
O comando "removerproduto" remove apenas uma únidade.<br>
Nomes de produtos e mesas podem ter expaço se o nome for escrito entre aspas.<br>
O preço dos produtos é guardado como um int, quando for mostrado, os dois últimos dígitos representam os decimais.<br>
O preço de um produto não pode ser menor ou igual a zero.<br>
O nome de uma mesa ou de um produto podem ser compostos apenas por espaços, ou compostos por números.<br>
O nome de uma mesa ou de um produto não pode ser vazio.<br>
O programa aceita apenas o nome exato dos comandos.<br>
Letras maiusculas e minusculas são consideradas diferentes, então "Água" e "água" são produtos diferentes e "m10" e "M10" mesas diferentes.<br>
Não é permitido alterar um nome para um nome já utilizado.<br>
É possível remover o último produto de uma conta.<br>
Não é permitido adicionar um produto cujo cadastro foi posteriormente excluído.<br>
O valor total de uma conta é calculado a partir dos produtos presentes nela.<br>
Contas não possuem nome, apenas mesas associadas.<br>
Ao usar o comando "mudarmesas" a mesa de destino precisa estar livre e ser diferente da mesa antiga.<br>
O conteúdo de uma conta não é alterado ao usar o comando "mudarmesas" e a transferencia pode acontecer se a conta estiver vazia.<br>
Os índices começam em 1 na interface, convertendo para índices começando em 0 internamente.<br>
O comando "verconta" deve ordenar os produtos alfabeticamente mesmo quando existem repetições.<br>


## Quando algo dá errado

Quando o operador tenta fazer algo que não é permitido, o programa deve retornar uma mensagem simples dizendo qual foi o problema<br>
por exemplo, caso o usuario tente associar um pedido a uma mesa que não existe, o programa retorna uma mensagem dizendo "Erro: mesa não existe" e não associar o pedido a uma mesa.

## Classes que eu imagino

Mesa: classe que cuida da organização das mesas<br>
Produto: classe que cuida da organização de produtos<br>
Conta: classe que cuida do controle das contas

## Exemplo de uso

_todas as linhas que iniciam com "$" representam um input do usuario._<br>

$registrarmesa M10<br>
mesa "M10" criada<br>
$registrarmesa M20<br>
mesa "M20" criada<br>
$alterarmesa M20 M11<br>
mesa alterada<br>
$listarmesas<br>
1: M10 livre<br>
2: M11 livre<br>
$registrarproduto "água 500ml" 499<br>
$água 500ml<br>
produto "água 500ml - R$4.99" criado<br>
$listarprodutos<br>
1: água 500ml - R$4.99<br>
$abrirconta 2<br>
conta da mesa M11 aberta<br>
$adicionarproduto 1 2<br>
água 500ml - R$4.99 adicionado à mesa M11<br>
$mudarmesas 2 1<br>
conta da mesa M11 movida para M10<br>
$verconta 1<br>
água 500ml<br>
valor total: R$4.99<br>
$listarmesas<br>
1: M10 ocupada<br>
2: M11 livre
