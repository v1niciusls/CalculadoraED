#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

//
// Funções auxiliares internas (NÃO vão para o .h)
//

typedef struct {
    float dados[512];
    int topo;
} PilhaNum;

typedef struct {
    char dados[512][64];
    int topo;
} PilhaStr;

static void pushNum(PilhaNum *p, float v) {
    p->dados[++p->topo] = v;
}

static float popNum(PilhaNum *p) {
    return p->dados[p->topo--];
}

static void pushStr(PilhaStr *p, const char *s) {
    strcpy(p->dados[++p->topo], s);
}

static char *popStr(PilhaStr *p) {
    return p->dados[p->topo--];
}

static int isOp(const char *s) {
    return (
        strcmp(s, "+")==0 || strcmp(s, "-")==0 ||
        strcmp(s, "*")==0 || strcmp(s, "/")==0 ||
        strcmp(s, "^")==0
    );
}

static int isFunc(const char *s) {
    return (
        strcmp(s, "sin")==0 ||
        strcmp(s, "cos")==0 ||
        strcmp(s, "tan")==0 ||
        strcmp(s, "log")==0 ||
        strcmp(s, "sen")==0 // aceitando sen = sin
    );
}


// -------------------------------------------------------
//    getValorPosFixa()
// -------------------------------------------------------
float getValorPosFixa(char *StrPosFixa) {
    PilhaNum p; p.topo = -1;

    char temp[512];
    strncpy(temp, StrPosFixa, sizeof(temp)-1);
    temp[sizeof(temp)-1] = 0;

    char *tok = strtok(temp, " ");
    while(tok) {

        if (isOp(tok)) {
            float b = popNum(&p);
            float a = popNum(&p);
            float r = 0;

            if (strcmp(tok, "+")==0) r = a + b;
            else if (strcmp(tok, "-")==0) r = a - b;
            else if (strcmp(tok, "*")==0) r = a * b;
            else if (strcmp(tok, "/")==0) r = a / b;
            else if (strcmp(tok, "^")==0) r = pow(a, b);

            pushNum(&p, r);
        }
        else if (isFunc(tok)) {
            float a = popNum(&p);
            float r = 0;
            // PI literal para evitar M_PI
            double PI = 3.14159265358979323846;

            if (strcmp(tok, "sin")==0 || strcmp(tok, "sen")==0)
                r = sin(a * PI / 180.0);
            else if (strcmp(tok, "cos")==0)
                r = cos(a * PI / 180.0);
            else if (strcmp(tok, "tan")==0)
                r = tan(a * PI / 180.0);
            else if (strcmp(tok, "log")==0)
                r = log10(a);

            pushNum(&p, r);
        }
        else {
            pushNum(&p, atof(tok));  // número
        }

        tok = strtok(NULL, " ");
    }

    return popNum(&p);
}


// -------------------------------------------------------
//    getFormaInFixa()
// -------------------------------------------------------
char *getFormaInFixa(char *Str) {

    static char saida[512];
    PilhaStr p; 
    p.topo = -1;

    char temp[512];
    strncpy(temp, Str, sizeof(temp)-1);
    temp[sizeof(temp)-1] = 0;

    char *tok = strtok(temp, " ");
    while(tok) {

        if (isOp(tok)) {
            if (p.topo < 1) return NULL; // erro

            char *b = popStr(&p);
            char *a = popStr(&p);

            char novo[512];
            snprintf(novo, sizeof(novo), "(%s%s%s)", a, tok, b);

            pushStr(&p, novo);
        }
        else if (isFunc(tok)) {
            if (p.topo < 0) return NULL;

            char *a = popStr(&p);

            char novo[512];
            snprintf(novo, sizeof(novo), "%s(%s)", tok, a);

            pushStr(&p, novo);
        }
        else {
            pushStr(&p, tok); // número
        }

        tok = strtok(NULL, " ");
    }

    if (p.topo != 0) return NULL;

    strcpy(saida, p.dados[p.topo]);
    return saida;
}
