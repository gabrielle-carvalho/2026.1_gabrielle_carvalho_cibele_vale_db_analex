# Analisador Léxico - Linguagem Do::Block

Este repositório contém a implementação do analisador léxico para a linguagem de programação **Do::Block**, desenvolvido como parte da disciplina de Fundamentos de Compiladores (2026.1) na Universidade do Estado da Bahia (UNEB).

## Descrição do Projeto

O analisador léxico é responsável por ler o código-fonte escrito na linguagem Do::Block, caractere a caractere, e agrupá-lo em unidades lógicas chamadas **Tokens**. Ele identifica palavras reservadas, identificadores, números, cadeias de caracteres, caracteres isolados e operadores.

## Estrutura

* `analisador_lexico/Analex.c`: Implementação principal do analisador léxico na linguagem C.
* `analisador_lexico/Analex.h`: Cabeçalho com as definições das estruturas de dados (Tokens, categorias e palavras reservadas).
* `analisador_lexico/testes/`: Diretório contendo arquivos de teste (`.dat` e `.doblock`) para validar cenários de sucesso e deteção de erros.
* `analisador_lexico/afds/`: Autómatos Finitos Determinísticos (AFDs) construídos no JFLAP e esboços em papel que modelam matematicamente as regras léxicas.
* `especificacoes_do_block/`: Documentação oficial com a especificação sintática e léxica da linguagem.

 ## Pré-requisitos

Para compilar e executar o projeto, necessita de ter um compilador C (como o `gcc`) instalado no seu sistema.

## Compilação e Execução

Para compilar o analisador léxico, abra o terminal no diretório onde se encontra o arquivo `Analex.c` e execute o seguinte comando:
```bash
gcc Analex.c -o analisador
```
Para executar o analisador, passe o arquivo de teste como argumento:
```bash
./analisador testes/sucesso.doblock
```
## Funcionalidades Implementadas

  Reconhecimento de Tokens: Identificação precisa de todas as categorias léxicas (ID, PR, SN, CT_I, CT_R, CT_C, CT_S).

  Gestão de Erros Léxicos: Deteção de identificadores mal formatados, números inválidos, cadeias não fechadas e caracteres não reconhecidos, com indicação precisa da linha do erro.

  Tabela de Literais: Armazenamento otimizado de cadeias de caracteres.

  Ignora Comentários e Espaços: Processamento correto de espaços em branco, tabulações e comentários de linha (//).

