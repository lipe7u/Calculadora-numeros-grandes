#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//funcoes auxiliares

char* criar_string(int tamanho) {
    char* s = (char*) malloc((tamanho + 1) * sizeof(char));
    s[tamanho] = '\0';
    return s;
}


//funcao que utilizei para remover zero a esquerda
char* remover_zeros(char* num) {
    int i = 0;

    while (num[i] == '0' && num[i + 1] != '\0') {
        i++;
    }

    char* resultado = strdup(num + i);
    free(num);
    return resultado;
}

//verificar se o numero eh negativo
int eh_negativo(char* num) {
    return num[0] == '-';
}

// No caso do numero ser negativo, fiz essa funcao para remover o sinal
char* remover_sinal(char* num) {
    if (num[0] == '-') {
        return strdup(num + 1);
    }

    return strdup(num);
}
// fiz essa funcao para comparar qual numero positivo eh maior
int comparar_positivos(char* a, char* b) {
    a = remover_zeros(strdup(a));
    b = remover_zeros(strdup(b));

    int lenA = strlen(a);
    int lenB = strlen(b);

    if (lenA > lenB) {
        free(a);
        free(b);
        return 1;
    }

    if (lenA < lenB) {
        free(a);
        free(b);
        return -1;
    }

    int cmp = strcmp(a, b);

    free(a);
    free(b);

    if (cmp > 0) return 1;
    if (cmp < 0) return -1;
    return 0;
}

//operacoes

//Soma de numeros positivos
char* soma_positivos(char* a, char* b) {
    int lenA = strlen(a);
    int lenB = strlen(b);

    int maior = lenA > lenB ? lenA : lenB;

    char* resultado = criar_string(maior + 1);

    int i = lenA - 1;
    int j = lenB - 1;
    int k = maior;
    int carry = 0;

    while (i >= 0 || j >= 0 || carry > 0) {
        int digA = i >= 0 ? a[i] - '0' : 0;
        int digB = j >= 0 ? b[j] - '0' : 0;

        int soma = digA + digB + carry;

        resultado[k] = (soma % 10) + '0';
        carry = soma / 10;

        i--;
        j--;
        k--;
    }

    while (k >= 0) {
        resultado[k] = '0';
        k--;
    }

    return remover_zeros(resultado);
}

//Subtracao de positivos, considerando(a >= b)
char* subtrair_positivos(char* a, char* b) {
    int lenA = strlen(a);
    int lenB = strlen(b);

    char* resultado = criar_string(lenA);

    int i = lenA - 1;
    int j = lenB - 1;
    int k = lenA - 1;
    int emprestimo = 0;

    while (i >= 0) {
        int digA = a[i] - '0' - emprestimo;
        int digB = j >= 0 ? b[j] - '0' : 0;

        if (digA < digB) {
            digA += 10;
            emprestimo = 1;
        } else {
            emprestimo = 0;
        }

        resultado[k] = (digA - digB) + '0';

        i--;
        j--;
        k--;
    }

    return remover_zeros(resultado);
}

//Soma com sinal
char* soma(char* a, char* b) {
    int negA = eh_negativo(a);
    int negB = eh_negativo(b);

    char* A = remover_sinal(a);
    char* B = remover_sinal(b);

    char* resultado;

    if (!negA && !negB) {
        resultado = soma_positivos(A, B);
    } 
    else if (negA && negB) {
        char* temp = soma_positivos(A, B);
        resultado = criar_string(strlen(temp) + 1);
        resultado[0] = '-';
        strcpy(resultado + 1, temp);
        free(temp);
    } 
    else {
        int cmp = comparar_positivos(A, B);

        if (cmp == 0) {
            resultado = strdup("0");
        } 
        else if (cmp > 0) {
            resultado = subtrair_positivos(A, B);

            if (negA) {
                char* temp = resultado;
                resultado = criar_string(strlen(temp) + 1);
                resultado[0] = '-';
                strcpy(resultado + 1, temp);
                free(temp);
            }
        } 
        else {
            resultado = subtrair_positivos(B, A);

            if (negB) {
                char* temp = resultado;
                resultado = criar_string(strlen(temp) + 1);
                resultado[0] = '-';
                strcpy(resultado + 1, temp);
                free(temp);
            }
        }
    }

    free(A);
    free(B);

    return resultado;
}

//SUBTRAÇÃO(a - b)
char* subtracao(char* a, char* b) {
    char* b_invertido;

    if (b[0] == '-') {
        b_invertido = strdup(b + 1);
    } else {
        b_invertido = criar_string(strlen(b) + 1);
        b_invertido[0] = '-';
        strcpy(b_invertido + 1, b);
    }

    char* resultado = soma(a, b_invertido);

    free(b_invertido);

    return resultado;
}

//multiplicacao
char* multiplicacao(char* a, char* b) {
    int negA = eh_negativo(a);
    int negB = eh_negativo(b);

    char* A = remover_sinal(a);
    char* B = remover_sinal(b);

    int lenA = strlen(A);
    int lenB = strlen(B);

    int* temp = (int*) calloc(lenA + lenB, sizeof(int));

    for (int i = lenA - 1; i >= 0; i--) {
        for (int j = lenB - 1; j >= 0; j--) {
            int mult = (A[i] - '0') * (B[j] - '0');
            int pos1 = i + j;
            int pos2 = i + j + 1;

            int somaTemp = mult + temp[pos2];

            temp[pos2] = somaTemp % 10;
            temp[pos1] += somaTemp / 10;
        }
    }

    char* resultado = criar_string(lenA + lenB + 1);

    int k = 0;

    if (negA != negB) {
        resultado[k++] = '-';
    }

    int inicio = 0;
    while (inicio < lenA + lenB - 1 && temp[inicio] == 0) {
        inicio++;
    }

    for (int i = inicio; i < lenA + lenB; i++) {
        resultado[k++] = temp[i] + '0';
    }

    resultado[k] = '\0';

    if (strcmp(resultado, "-0") == 0) {
        free(resultado);
        resultado = strdup("0");
    }

    free(temp);
    free(A);
    free(B);

    return resultado;
}

// divisao inteira
char* divisao(char* a, char* b) {
    if (strcmp(b, "0") == 0) {
        return strdup("Erro: divisao por zero");
    }

    int negA = eh_negativo(a);
    int negB = eh_negativo(b);

    char* A = remover_sinal(a);
    char* B = remover_sinal(b);

    char* contador = strdup("0");
    char* resto = strdup(A);

    while (comparar_positivos(resto, B) >= 0) {
        char* novo_resto = subtrair_positivos(resto, B);
        free(resto);
        resto = novo_resto;

        char* novo_contador = soma(contador, "1");
        free(contador);
        contador = novo_contador;
    }

    if (negA != negB && strcmp(contador, "0") != 0) {
        char* temp = contador;
        contador = criar_string(strlen(temp) + 1);
        contador[0] = '-';
        strcpy(contador + 1, temp);
        free(temp);
    }

    free(A);
    free(B);
    free(resto);

    return contador;
}

//exponencial
char* exponenciacao(char* a, char* b) {
    char* resultado = strdup("1");
    char* contador = strdup("0");

    while (comparar_positivos(contador, b) < 0) {
        char* novo_resultado = multiplicacao(resultado, a);
        free(resultado);
        resultado = novo_resultado;

        char* novo_contador = soma(contador, "1");
        free(contador);
        contador = novo_contador;
    }

    free(contador);

    return resultado;
}

//fatorial
char* fatorial(char* a) {
    if (eh_negativo(a)) {
        return strdup("Erro: fatorial de numero negativo");
    }

    char* resultado = strdup("1");
    char* contador = strdup("1");

    while (comparar_positivos(contador, a) <= 0) {
        char* novo_resultado = multiplicacao(resultado, contador);
        free(resultado);
        resultado = novo_resultado;

        char* novo_contador = soma(contador, "1");
        free(contador);
        contador = novo_contador;
    }

    free(contador);

    return resultado;
}


int main() {
    char a[1000], b[1000];
    int opcao;

    do {
        printf("\n========== CALCULADORA DE NUMEROS GRANDES ==========\n");
        printf("1 - Soma\n");
        printf("2 - Subtracao\n");
        printf("3 - Multiplicacao\n");
        printf("4 - Divisao\n");
        printf("5 - Exponenciacao\n");
        printf("6 - Fatorial\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        char* resultado = NULL;

        switch (opcao) {
            case 1:
                printf("Digite o primeiro numero: ");
                scanf("%s", a);

                printf("Digite o segundo numero: ");
                scanf("%s", b);

                resultado = soma(a, b);
                printf("Resultado: %s\n", resultado);
                free(resultado);
                break;

            case 2:
                printf("Digite o primeiro numero: ");
                scanf("%s", a);

                printf("Digite o segundo numero: ");
                scanf("%s", b);

                resultado = subtracao(a, b);
                printf("Resultado: %s\n", resultado);
                free(resultado);
                break;

            case 3:
                printf("Digite o primeiro numero: ");
                scanf("%s", a);

                printf("Digite o segundo numero: ");
                scanf("%s", b);

                resultado = multiplicacao(a, b);
                printf("Resultado: %s\n", resultado);
                free(resultado);
                break;

            case 4:
                printf("Digite o primeiro numero: ");
                scanf("%s", a);

                printf("Digite o segundo numero: ");
                scanf("%s", b);

                resultado = divisao(a, b);
                printf("Resultado: %s\n", resultado);
                free(resultado);
                break;

            case 5:
                printf("Digite a base: ");
                scanf("%s", a);

                printf("Digite o expoente: ");
                scanf("%s", b);

                resultado = exponenciacao(a, b);
                printf("Resultado: %s\n", resultado);
                free(resultado);
                break;

            case 6:
                printf("Digite o numero: ");
                scanf("%s", a);

                resultado = fatorial(a);
                printf("Resultado: %s\n", resultado);
                free(resultado);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}