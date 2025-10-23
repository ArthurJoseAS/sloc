# Introduction

O Sloc conta a quantidade de linhas de código e comentário de arquivos e diretórios e exibe em uma tabela os resultados.

Breve descrição do projeto.

# Author(s)

Alunos :

Arthur José Arruda Skeete - arthurjoskeete@gmail.com

Osvaldo Heitor de Andrade Tavares de Souza - heitorosvaldo@gmail.com


# Problems found or limitations

Suportamos por enquanto apenas c e c++, e nomes muito grandes de caminho/de arquivo podem acabar sendo cortados e dificultar a compreensão.


# Grading

<!-- TODO -->

Preencha os itens que você implementou, indicando qual a nota esperada para cada item.

| Item                                                | Valor máximo | Valor esperado |
| --------------------------------------------------- | :----------: | :------------: |
| Read a single source file                           |      10      |       ??       |
| Read a list of files from a directory               |      15      |       ??       |
| Show help as requested `-h`                         |      4       |       ??       |
| Treat error situations                              |      8       |       ??       |
| Show correct number of blank lines                  |      5       |       ??       |
| Show correct number of comment lines                |      10      |       ??       |
| Show correct number of code lines                   |      10      |       ??       |
| Show correct number of total lines                  |      5       |       ??       |
| Show the type of source file                        |      5       |       ??       |
| Show percentages as requested                       |      10      |       ??       |
| Show consolidation at the bottom of a table         |      5       |       ??       |
| Table is formatted as requested                     |      8       |       ??       |
| The project contains at least one struct or classes |      5       |       ??       |

# Compiling and Runnig

Dentro da pasta src, executar o seguinte comando:
    ' ```g++ -std=c++17 main.cpp filehandler.cpp -o sloc``` '
Após criar o executável, execute:
    ' ```./sloc -h ```'

