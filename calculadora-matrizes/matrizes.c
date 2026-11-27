
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EPSILON 1e-9

/* ==================== ESTRUTURA ==================== */
typedef struct {
    int rows;
    int cols;
    double **data;
} Matriz;

/* ==================== PROTÓTIPOS ==================== */
Matriz* alocarMatriz(int rows, int cols);
void liberarMatriz(Matriz *m);
Matriz* lerMatriz(int index);
void imprimirMatriz(const Matriz *m, const char *title);
int mesmasDimensoes(const Matriz *a, const Matriz *b);
int podeMultiplicar(const Matriz *a, const Matriz *b);
Matriz* somarMatrizes(const Matriz *a, const Matriz *b);
Matriz* subtrairMatrizes(const Matriz *a, const Matriz *b);
Matriz* multiplicarMatrizes(const Matriz *a, const Matriz *b);
Matriz* inverterMatriz(const Matriz *m);
Matriz* dividirMatrizes(const Matriz *a, const Matriz *b);

/* ==================== IMPLEMENTAÇÃO ==================== */

Matriz* alocarMatriz(int rows, int cols) {
    if (rows <= 0 || cols <= 0) return NULL;

    Matriz *m = malloc(sizeof(Matriz));

    if (m == NULL) return NULL;

    m->rows = rows;
    m->cols = cols;

    m->data = malloc(rows * sizeof(double *));

    if (m->data == NULL) {
        free(m);
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        m->data[i] = calloc(cols, sizeof(double));

        if (m->data[i] == NULL) {
            for (int k = 0; k < i; k++)
                free(m->data[k]);

            free(m->data);
            free(m);
            return NULL;
        }
    }

    return m;
}

void liberarMatriz(Matriz *m) {
    if (m == NULL) return;

    if (m->data != NULL) {
        for (int i = 0; i < m->rows; i++)
            free(m->data[i]);

        free(m->data);
    }

    free(m);
}

Matriz* lerMatriz(int index) {
    int rows, cols;

    printf("\n--- Matriz %d ---\n", index + 1);

    printf("Quantidade de linhas: ");

    if (scanf("%d", &rows) != 1)
        return NULL;

    printf("Quantidade de colunas: ");

    if (scanf("%d", &cols) != 1)
        return NULL;

    if (rows <= 0 || cols <= 0) {
        printf("Dimensoes invalidas!\n");
        return NULL;
    }

    Matriz *m = alocarMatriz(rows, cols);

    if (m == NULL) {
        printf("Erro de alocacao de memoria!\n");
        return NULL;
    }

    printf("Digite os elementos da matriz (%d x %d):\n", rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("[%d][%d] = ", i + 1, j + 1);

            if (scanf("%lf", &m->data[i][j]) != 1) {
                printf("Valor invalido!\n");
                liberarMatriz(m);
                return NULL;
            }
        }
    }

    return m;
}

void imprimirMatriz(const Matriz *m, const char *title) {
    if (m == NULL) {
        printf("%s: matriz nula\n", title);
        return;
    }

    printf("\n%s (%d x %d):\n", title, m->rows, m->cols);

    for (int i = 0; i < m->rows; i++) {
        printf("| ");

        for (int j = 0; j < m->cols; j++)
            printf("%10.4f ", m->data[i][j]);

        printf("|\n");
    }
}

int mesmasDimensoes(const Matriz *a, const Matriz *b) {
    return a != NULL && b != NULL &&
           a->rows == b->rows &&
           a->cols == b->cols;
}

int podeMultiplicar(const Matriz *a, const Matriz *b) {
    return a != NULL && b != NULL &&
           a->cols == b->rows;
}

Matriz* somarMatrizes(const Matriz *a, const Matriz *b) {
    if (!mesmasDimensoes(a, b))
        return NULL;

    Matriz *r = alocarMatriz(a->rows, a->cols);

    if (r == NULL) return NULL;

    for (int i = 0; i < a->rows; i++)
        for (int j = 0; j < a->cols; j++)
            r->data[i][j] = a->data[i][j] + b->data[i][j];

    return r;
}

Matriz* subtrairMatrizes(const Matriz *a, const Matriz *b) {
    if (!mesmasDimensoes(a, b))
        return NULL;

    Matriz *r = alocarMatriz(a->rows, a->cols);

    if (r == NULL) return NULL;

    for (int i = 0; i < a->rows; i++)
        for (int j = 0; j < a->cols; j++)
            r->data[i][j] = a->data[i][j] - b->data[i][j];

    return r;
}

Matriz* multiplicarMatrizes(const Matriz *a, const Matriz *b) {
    if (!podeMultiplicar(a, b))
        return NULL;

    Matriz *r = alocarMatriz(a->rows, b->cols);

    if (r == NULL) return NULL;

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            double soma = 0.0;

            for (int k = 0; k < a->cols; k++)
                soma += a->data[i][k] * b->data[k][j];

            r->data[i][j] = soma;
        }
    }

    return r;
}

/* ==================== INVERSAO ==================== */

Matriz* inverterMatriz(const Matriz *m) {
    if (m == NULL || m->rows != m->cols)
        return NULL;

    int n = m->rows;

    if (n > 2147483647 / 2)
        return NULL;

    Matriz *aug = alocarMatriz(n, 2 * n);

    if (aug == NULL)
        return NULL;

    /* Monta a matriz aumentada [A | I] */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            aug->data[i][j] = m->data[i][j];

        for (int j = n; j < 2 * n; j++)
            aug->data[i][j] = (j - n == i) ? 1.0 : 0.0;
    }

    /* Eliminacao de Gauss-Jordan */
    for (int col = 0; col < n; col++) {

        int pivot = col;

        /* Pivotamento parcial */
        for (int i = col + 1; i < n; i++) {
            if (fabs(aug->data[i][col]) >
                fabs(aug->data[pivot][col])) {
                pivot = i;
            }
        }

        if (fabs(aug->data[pivot][col]) < EPSILON) {
            liberarMatriz(aug);
            return NULL;
        }

        /* Troca de linhas */
        if (pivot != col) {
            double *temp = aug->data[col];
            aug->data[col] = aug->data[pivot];
            aug->data[pivot] = temp;
        }

        /* Normalizacao do pivo */
        double piv = aug->data[col][col];

        for (int j = 0; j < 2 * n; j++)
            aug->data[col][j] /= piv;

        /* Eliminacao das outras linhas */
        for (int i = 0; i < n; i++) {

            if (i == col) continue;

            double fator = aug->data[i][col];

            for (int j = 0; j < 2 * n; j++)
                aug->data[i][j] -= fator * aug->data[col][j];
        }
    }

    /* Extrai a matriz inversa */
    Matriz *inv = alocarMatriz(n, n);

    if (inv == NULL) {
        liberarMatriz(aug);
        return NULL;
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            inv->data[i][j] = aug->data[i][j + n];

    liberarMatriz(aug);

    return inv;
}

/* ==================== DIVISAO ==================== */

Matriz* dividirMatrizes(const Matriz *a, const Matriz *b) {
    /* A / B = A * B^-1 */

    Matriz *invB = inverterMatriz(b);

    if (invB == NULL)
        return NULL;

    Matriz *resultado = multiplicarMatrizes(a, invB);

    liberarMatriz(invB);

    return resultado;
}

/* ==================== MAIN ==================== */

int main(void) {

    int n;

    printf("=== SISTEMA DE CALCULADORA DE MATRIZES ===\n");

    printf("Quantidade de matrizes (minimo 2): ");

    if (scanf("%d", &n) != 1 || n < 2) {
        printf("E necessario cadastrar pelo menos duas matrizes.\n");
        return 1;
    }

    Matriz **mats = malloc(n * sizeof(Matriz *));

    if (mats == NULL) {
        printf("Erro de alocacao!\n");
        return 1;
    }

    /* Cadastro das matrizes */
    for (int i = 0; i < n; i++) {

        mats[i] = lerMatriz(i);

        if (mats[i] == NULL) {
            printf("Falha ao ler a matriz %d. Encerrando.\n", i + 1);

            for (int k = 0; k < i; k++)
                liberarMatriz(mats[k]);

            free(mats);

            return 1;
        }

        imprimirMatriz(mats[i], "Matriz cadastrada");
    }

    int opcao;

    do {

        printf("\n========== MENU DE OPERACOES ==========\n");
        printf("1 - Adicao\n");
        printf("2 - Subtracao\n");
        printf("3 - Multiplicacao\n");
        printf("4 - Divisao matricial (A x B^-1)\n");
        printf("0 - Encerrar\n");

        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida!\n");
            break;
        }

        if (opcao == 0)
            break;

        if (opcao < 1 || opcao > 4) {
            printf("Opcao invalida!\n");
            continue;
        }

        Matriz *resultado = alocarMatriz(
            mats[0]->rows,
            mats[0]->cols
        );

        if (resultado == NULL) {
            printf("Erro de memoria!\n");
            continue;
        }

        /* Copia a primeira matriz */
        for (int i = 0; i < mats[0]->rows; i++)
            for (int j = 0; j < mats[0]->cols; j++)
                resultado->data[i][j] = mats[0]->data[i][j];

        int ok = 1;

        /* Operacoes sequenciais */
        for (int i = 1; i < n && ok; i++) {

            Matriz *temp = NULL;

            switch (opcao) {

                case 1:
                    if (!mesmasDimensoes(resultado, mats[i])) {
                        printf("Erro: dimensoes diferentes para adicao.\n");
                        ok = 0;
                    } else {
                        temp = somarMatrizes(resultado, mats[i]);
                    }
                    break;

                case 2:
                    if (!mesmasDimensoes(resultado, mats[i])) {
                        printf("Erro: dimensoes diferentes para subtracao.\n");
                        ok = 0;
                    } else {
                        temp = subtrairMatrizes(resultado, mats[i]);
                    }
                    break;

                case 3:
                    if (!podeMultiplicar(resultado, mats[i])) {
                        printf("Erro: dimensoes incompativeis para multiplicacao.\n");
                        ok = 0;
                    } else {
                        temp = multiplicarMatrizes(resultado, mats[i]);
                    }
                    break;

                case 4:
                    if (mats[i]->rows != mats[i]->cols) {
                        printf("Erro: a matriz divisora precisa ser quadrada.\n");
                        ok = 0;
                    } else if (resultado->cols != mats[i]->rows) {
                        printf("Erro: dimensoes incompativeis para divisao.\n");
                        ok = 0;
                    } else {
                        temp = dividirMatrizes(resultado, mats[i]);

                        if (temp == NULL) {
                            printf("Erro: matriz divisora singular ou erro de memoria.\n");
                            ok = 0;
                        }
                    }
                    break;
            }

            liberarMatriz(resultado);
            resultado = temp;

            if (ok && resultado == NULL) {
                printf("Erro ao realizar a operacao.\n");
                ok = 0;
            }
        }

        if (ok && resultado != NULL)
            imprimirMatriz(resultado, ">>> MATRIZ RESULTANTE");

        liberarMatriz(resultado);

        printf("\nDeseja realizar outra operacao com as mesmas matrizes? (1 = sim / 0 = nao): ");

        int cont;

        if (scanf("%d", &cont) != 1 || cont != 1)
            opcao = 0;

    } while (opcao != 0);

    /* Libera a memoria */
    for (int i = 0; i < n; i++)
        liberarMatriz(mats[i]);

    free(mats);

    printf("\nPrograma encerrado. Obrigado!\n");

    return 0;
}
