# Descrição do sistema

O sistema serve pra organizar os pedidos de um restaurante, o programa não efetua os pagamentos, apenas registra.
Ele deve poder registrar e deletar produtos, tal como também deve registrar e deletar mesas, já que isso são coisas mutaveis.
Ele deve poder abrir contas associadas a uma mesa, também deve poder fechar a conta.
Posteriormente pretendo que esse programa tenha uma GUI usando QT, mas isso será feito APENAS depois que toda a estrutura base estiver feita
Devido a intenção de fazar uma GUI posteriormente, a interface deve ser separada da lógica.

## Nome e ideia

O sistema é um programa de caixa de restaurante.
Serve para que o operador do caixa possa organizar os pedidos.

## O que o sistema guarda

O sistema pode cadastrar:
    Mesas, que possuem:
        nome
        bool de ocupado ou livre
    Produtos, que possuem:
        nome
        preço
    Contas
        mesa associada
        produtos

## O que dá para fazer

Comando "registrarmesa" que cria uma mesa dentro de uma lista de mesas, pede um nome e mostra "mesa (nome) criada"
Comando "alterarmesa" que pede a posição da lista de uma mesa existente que o usuario quer alterar e um novo nome, muda o nome da mesa para o novo nome e mostrar "mesa alterada"
Comando "deletarmesa" que pede a posição da mesa que o usuario quer deletar e deleta essa mesa da lista de mesas, mostra "mesa deletada"
Comando "listarmesas" que mostra a lista com todas as mesas dentro dela e diz quais estão livres e quais já tem contas associadas
Comando "registrarproduto" que cria um produto dentro de uma lista de produtos, pede o nome e o preço do produto e mostra "produto (nome) - (preço) criado"
Comando "alterarproduto" que muda o nome e preço do produto, pede apenas a posição do produto na lista e mostra "produto alterado"
Comando "deletarproduto" que remove um produto da lista de produto, pede apenas o nome do produto e mostra "produto deletado"
Comando "listarproduto" que mostra a lista com todos os produtos e o preço de cada um.
Comando "abrirconta" que abre uma conta e pede uma mesa pra associar com a conta, mostra "conta da mesa (nome da mesa) aberta"
Comando "fecharconta" que fecha uma conta e pede a posição da mesa da conta, mostra "conta da mesa (nome da mesa) fechada"
Comando "adicionarproduto" que pede uma mesa com conta aberta e adiciona um produto a conta dessa mesa, mostra "(produto) adicionado à mesa (nome da mesa)".
Comando "removerproduto" que pede uma mesa com conta aberta e remove um produto da conta, mostra "Produto removido"
Comando "mudarmesas" que troca a conta de uma mesa, pede uma mesa com conta e uma mesa livre, mostra "conta da mesa (mesa anterior) movida para (mesa nova)"
Comando "verconta" que pede a posição de uma mesa e mostrar todos os produtos em orden alfabética e o valor total da conta associada a essa mesa

Alguma forma pra mudar a posição das mesas e produtos na lista também deve existir

## Regras

Quando um produto é registrado, ele deve ter um nome e um preço.
Não pode existir mais de um produto com o mesmo nome.
Produtos diferentes podem ter o mesmo preço.
O nome e o preço de um produto podem ser alterados.
Só um produto que existe pode ser deletado.
Quando uma mesa é registrada, ela deve ter um nome.
Não pode existir mais de uma mesa com o mesmo nome
O nome de uma mesa pode ser alterado.
Uma mesa que existe pode ser deletada.
Quando uma conta vai ser aberta, ela deve ser associada a uma mesa.
Não se pode abrir uma conta sem associar ela a uma mesa.
Uma conta é associada a uma mesa e guarda uma quantidade de produtos.
Produtos são colocados em contas e as contas são associadas a uma mesa.
Um produto pode ser colocado em uma conta mais de uma vez.
As contas devem permitir que vários produtos sejam colocados nela.
Só um produto que está na conta pode ser removido
A conta calcula um valor somando o preço de todos os produtos nela, incluindo os que aparecem mais de uma vez.
Toda conta deve ter uma mesa associada.
Apenas uma conta por mesa.
Uma mesa com uma conta associada é uma mesa livre.
Uma mesa pode não ter uma conta associada, nesse caso ela está livre para que uma conta seja associada a ela.
Só é possivel criar uma conta para uma mesa caso já não exista uma conta associada a ela.
Não se pode associar uma conta a uma mesa que não existe.
Uma conta já associada a uma mesa pode ser associada a outra mesa, nesse caso, a conta deixa de ser associada a mesa antiga e passa a ser associada a outra mesa.

## Quando algo dá errado

Quando o operador tenta fazer algo que não é permitido, o programa deve retornar uma mensagem simples dizendo qual foi o problema
por exemplo, caso o usuario tente associar um pedido a uma mesa que não existe, o programa retorna uma mensagem dizendo "Erro: mesa não existe" e não associar o pedido a uma mesa.

## Classes que eu imagino

Mesa: classe que cuida da organização das mesas
Produto: classe que cuida da organização de produtos
Conta: classe que cuida do controle das contas

## Exemplo de uso

_todas as linhas que iniciam com ">" representam um input do usuario._

>registrarmesa M10
mesa "M10" criada
>registrarmesa M20
mesa "M20" criada
>alterarmesa M20 M11
mesa alterada
>listarmesa
1: M10 livre
2: M11 livre
>registrarproduto
>água 500ml
>4.99
produto "água 500ml - R$4.99" criado
>listarproduto
1: água 500ml - R$4.99
>abrirconta M11
conta da mesa M11 aberta
>adicionarproduto 1 2
água 500ml - R$4.99 adicionado à mesa M11
>trocarmesa 2 1
conta da mesa M11 movida para M10
>verconta 1
água 500ml
valor total: R$4.99
>listarmesa
1: M10 ocupada
2: M11 livre
