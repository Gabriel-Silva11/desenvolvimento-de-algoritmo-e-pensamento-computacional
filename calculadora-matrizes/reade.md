Calculadora de Matrizes em Linguagem C
1. Objetivo do Sistema

O objetivo deste projeto é desenvolver um sistema de calculadora de matrizes utilizando a linguagem de programação C, permitindo realizar operações matemáticas entre duas ou mais matrizes.

O sistema utiliza alocação dinâmica de memória, estruturas (struct) e programação modular por meio de funções, proporcionando uma organização melhor do código e facilitando sua manutenção.

Além disso, o programa realiza verificações de dimensões e condições matemáticas necessárias para garantir que as operações sejam executadas corretamente.

2. Funcionalidades

O sistema possui as seguintes funcionalidades:

Cadastro de matrizes: permite informar a quantidade de matrizes, suas dimensões (linhas e colunas) e seus respectivos elementos.
Adição de matrizes: realiza a soma de duas ou mais matrizes, desde que todas possuam as mesmas dimensões.
Subtração de matrizes: realiza a subtração sequencial entre matrizes de mesmas dimensões.
Multiplicação de matrizes: realiza a multiplicação matricial, verificando se o número de colunas da primeira matriz é igual ao número de linhas da próxima.
Divisão matricial: realiza a operação por meio da multiplicação da primeira matriz pela inversa da segunda matriz (A × B⁻¹).
Cálculo da matriz inversa: utiliza o método de Gauss-Jordan com pivotamento parcial para calcular a inversa de uma matriz quadrada.
Validação de dimensões: verifica se as matrizes possuem dimensões compatíveis com a operação escolhida.
Verificação de matriz singular: identifica quando uma matriz não possui inversa.
Gerenciamento de memória: utiliza alocação dinâmica e libera a memória após a utilização.
Reutilização das matrizes: permite realizar diferentes operações com as mesmas matrizes cadastradas, sem precisar inseri-las novamente.
3. Tecnologias e Recursos Utilizados
Linguagem de programação C.
Biblioteca stdio.h: entrada e saída de dados.
Biblioteca stdlib.h: gerenciamento e alocação dinâmica de memória.
Biblioteca math.h: utilização de funções matemáticas, como fabs().
Estrutura struct: organização dos dados das matrizes.
Ponteiros: manipulação dinâmica das matrizes.
Funções: organização modular do programa.
Algoritmo de Gauss-Jordan: cálculo da matriz inversa.
4. Estrutura da Matriz

O programa utiliza uma estrutura chamada Matriz, responsável por armazenar as informações de cada matriz:

c
typedef struct {
    int rows;
    int cols;
    double **data;
} Matriz;


A estrutura possui três atributos:

rows: quantidade de linhas.
cols: quantidade de colunas.
data: ponteiro para armazenar os elementos da matriz.

A memória é alocada dinamicamente, permitindo trabalhar com matrizes de diferentes dimensões.

5. Funções Implementadas

O programa foi desenvolvido utilizando programação modular, separando as responsabilidades em funções específicas.

Gerenciamento de memória
Função	Descrição
alocarMatriz()	Aloca dinamicamente a memória necessária para uma matriz.
liberarMatriz()	Libera a memória utilizada pela matriz.
Entrada e saída
Função	Descrição
lerMatriz()	Solicita ao usuário as dimensões e os elementos da matriz.
imprimirMatriz()	Exibe os elementos de uma matriz na tela.
Verificação de condições
Função	Descrição
mesmasDimensoes()	Verifica se duas matrizes possuem as mesmas dimensões.
podeMultiplicar()	Verifica se duas matrizes possuem dimensões compatíveis para multiplicação.
Operações matemáticas
Função	Descrição
somarMatrizes()	Realiza a adição entre duas matrizes.
subtrairMatrizes()	Realiza a subtração entre duas matrizes.
multiplicarMatrizes()	Realiza a multiplicação matricial.
inverterMatriz()	Calcula a matriz inversa utilizando Gauss-Jordan.
dividirMatrizes()	Realiza a divisão matricial utilizando a inversa da segunda matriz.
Função principal
Função	Descrição
main()	Controla a execução do sistema, apresenta o menu, recebe a opção do usuário e gerencia as operações.
6. Procedimentos de Compilação

Para compilar e executar o projeto, é necessário possuir um compilador C, como o GCC.

6.1. Pré-requisitos
GCC instalado.
Terminal ou prompt de comando.
Sistema operacional compatível com a execução de programas em C.
6.2. Compilação

Primeiramente, salve o código-fonte em um arquivo chamado matrizes.c.

No terminal, acesse a pasta onde o arquivo está localizado e execute o seguinte comando:

bash
gcc matrizes.c -o matrizes -lm


Explicação do comando:

gcc: compilador da linguagem C.
matrizes.c: arquivo com o código-fonte.
-o matrizes: define o nome do executável.
-lm: vincula a biblioteca matemática utilizada pelo programa.

Se não houver erros, o executável será gerado.

7. Procedimentos de Execução

Após a compilação, execute o programa pelo terminal.

Linux:

bash
./matrizes


Windows:

bash
matrizes.exe


Ao iniciar, o sistema solicitará a quantidade de matrizes que serão cadastradas, sendo obrigatório informar pelo menos duas.

Em seguida, o usuário deverá informar a quantidade de linhas, a quantidade de colunas e os elementos de cada matriz.

Após o cadastro, será apresentado um menu com as operações disponíveis.

8. Exemplos de Utilização
Exemplo 1 – Adição de matrizes

Considere as seguintes matrizes:

Matriz A:

text
1  2
3  4


Matriz B:

text
5  6
7  8


Operação escolhida: 1 - Adição

Resultado:

text
6   8
10  12

Exemplo 2 – Subtração de matrizes

Considere:

Matriz A:

text
8  6
4  2


Matriz B:

text
3  2
1  1


Operação escolhida: 2 - Subtração

Resultado:

text
5  4
3  1

Exemplo 3 – Multiplicação de matrizes

Considere:

Matriz A:

text
1  2
3  4


Matriz B:

text
5  6
7  8


Operação escolhida: 3 - Multiplicação

Resultado:

text
19  22
43  50

Exemplo 4 – Divisão matricial

A divisão matricial é realizada por meio da seguinte expressão:

text
A / B = A × B⁻¹


Considere:

Matriz A:

text
2  0
0  2


Matriz B:

text
1  0
0  2


Operação escolhida: 4 - Divisão matricial

Resultado:

text
2  0
0  1


Observação: para realizar a divisão, a matriz divisora precisa ser quadrada, possuir inversa e apresentar dimensões compatíveis com a multiplicação matricial.

9. Organização e Modularização

O projeto utiliza o conceito de programação modular, organizando o código em funções com responsabilidades específicas.

Essa abordagem proporciona:

Melhor organização do código.
Facilidade na identificação e correção de erros.
Reutilização de funções.
Facilidade de manutenção.
Separação das operações matemáticas e do controle principal do sistema.

Embora as funções estejam organizadas em um único arquivo .c, o programa apresenta divisão lógica de responsabilidades por meio da modularização.

10. Considerações Finais

O desenvolvimento deste projeto possibilitou aplicar conceitos fundamentais da linguagem C, como estruturas, ponteiros, alocação dinâmica de memória, funções e modularização.

Além disso, foram utilizados conceitos de álgebra linear para implementar operações matemáticas com matrizes, incluindo o cálculo da matriz inversa pelo método de Gauss-Jordan.

O sistema atende ao objetivo de oferecer uma calculadora matricial capaz de realizar operações de adição, subtração, multiplicação e divisão matricial, com verificações de compatibilidade e gerenciamento dinâmico de memória.