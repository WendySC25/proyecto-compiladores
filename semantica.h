#ifndef SEMANTICA_H
#define SEMANTICA_H

#include <stdio.h>

typedef enum {
    T_S,
    T_U,
    T_LIT,
    T_ERR
} Tipo;

typedef struct {
    char lugar[32];
    Tipo tipo;
    int  es_literal;
} Expr;

typedef struct {
    Expr a;
    int  rel;
    Expr b;
} Cond;

extern int errores_semanticos;

void ts_declarar(const char *id, Tipo t, int linea);
Expr ts_usar(const char *id, int linea);

Expr literal(int valor, int linea);
Expr op_binaria(const char *op, Expr a, Expr b, int linea);

void asignar(const char *id, Expr e, int linea);
void condicional(Cond c, const char *etq, int linea);
void salto(const char *etq, int linea);
void definir_etiqueta(const char *etq, int linea);

void fin_programa(void);
void tac_imprimir(FILE *out);

#endif