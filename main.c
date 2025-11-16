#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "expressao.h"
#include <string.h>
static void print_float(const char *label, float v) {
    if (isnan(v)) printf("%s: NaN\n", label);
    else printf("%s: %.6f\n", label, v);
}

int main(void) {
    
    const char *tests[] = {
        /*1*/ "3 4 + 5 *",
        /*2*/ "7 2 * 4 +",
        /*3*/ "8 5 2 4 + * +",
        /*4*/ "6 2 / 3 + 4 *",
        /*5*/ "9 5 2 8 * 4 + * +",
        /*6*/ "2 3 + log 5 /",              
        /*7*/ "10 log 3 ^ 2 +",            
        /*8*/ "45 60 + 30 cos *",          
        /*9*/ "0.5 45 sen 2 ^ +",          
        NULL
    };

    printf("Executando testes (postfix -> infix e valor):\n\n");

    for (int i = 0; tests[i] != NULL; ++i) {
        char copy[512];
        strncpy(copy, tests[i], sizeof(copy)-1);
        copy[sizeof(copy)-1] = '\0';
        char *in = getFormaInFixa(copy);
        char evalcopy[512];
        strncpy(evalcopy, tests[i], sizeof(evalcopy)-1);
        evalcopy[sizeof(evalcopy)-1] = '\0';
        float val = getValorPosFixa(evalcopy);
        printf("Teste %d\n", i+1);
        if (in) {
            printf(" Infixa: %s\n", in);
            free(in);
        } else {
            printf(" Infixa: (erro na conversao)\n");
        }
        if (isnan(val)) printf(" Valor: NaN (erro na avaliacao)\n");
        else printf(" Valor: %.6f\n", val);
        printf("\n");
    }

   
    printf("Observacoes: trigonometria usa graus; aceita ',' ou '.' em numeros.\n");

    return 0;
}
