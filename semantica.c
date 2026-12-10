#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "semantica.h"
#include "scanner.h"   
int errores_semanticos = 0;


//Errores
static void error_sem(int linea, const char *fmt, ...)
{
    va_list ap;
    fprintf(stderr, "Error semántico, línea %d: ", linea);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fprintf(stderr, "\n");
    errores_semanticos++;
}

static const char *nombre_tipo(Tipo t)
{
    switch (t) {
        case T_S:   return "calico (s)";
        case T_U:   return "tabby (u)";
        case T_LIT: return "literal";
        default:    return "error";
    }
}

static char letra(Tipo t) { return t == T_S ? 's' : 'u'; }

//tablas
#define MAX_SIM 512

typedef struct { char nombre[32]; Tipo tipo; int linea; } Variable;
typedef struct { char nombre[32]; int definida, linea_def, linea_uso; } Etiqueta;

static Variable vars[MAX_SIM];  static int n_vars = 0;
static Etiqueta etqs[MAX_SIM];  static int n_etqs = 0;

static Variable *buscar_var(const char *id)
{
    for (int i = 0; i < n_vars; i++)
        if (strcmp(vars[i].nombre, id) == 0) return &vars[i];
    return NULL;
}

static Etiqueta *buscar_etq(const char *id)
{
    for (int i = 0; i < n_etqs; i++)
        if (strcmp(etqs[i].nombre, id) == 0) return &etqs[i];
    return NULL;
}

static Etiqueta *nueva_etq(const char *id)
{
    if (n_etqs >= MAX_SIM) { fprintf(stderr, "Demasiadas etiquetas\n"); exit(3); }
    Etiqueta *e = &etqs[n_etqs++];
    snprintf(e->nombre, sizeof e->nombre, "%s", id);
    e->definida = e->linea_def = e->linea_uso = 0;
    return e;
}

void ts_declarar(const char *id, Tipo t, int linea)
{
    Variable *v = buscar_var(id);
    if (v) {
        error_sem(linea, "redeclaración de la variable '%s' (ya declarada en la línea %d)",
                  id, v->linea);
        return;
    }
    if (n_vars >= MAX_SIM) { fprintf(stderr, "Demasiadas variables\n"); exit(3); }
    v = &vars[n_vars++];
    snprintf(v->nombre, sizeof v->nombre, "%s", id);
    v->tipo = t;
    v->linea = linea;
}

Expr ts_usar(const char *id, int linea)
{
    Expr e;
    snprintf(e.lugar, sizeof e.lugar, "%s", id);
    e.es_literal = 0;
    Variable *v = buscar_var(id);
    if (!v) {
        error_sem(linea, "la variable '%s' no está declarada", id);
        e.tipo = T_ERR;
    } else {
        e.tipo = v->tipo;
    }
    return e;
}

//tac
static char **tac = NULL;
static int n_tac = 0, cap_tac = 0;
static int n_temps = 0;

static void emitir(const char *fmt, ...)
{
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (n_tac == cap_tac) {
        cap_tac = cap_tac ? cap_tac * 2 : 64;
        tac = realloc(tac, cap_tac * sizeof *tac);
        if (!tac) { perror("realloc"); exit(3); }
    }
    tac[n_tac++] = strdup(buf);
}

void tac_imprimir(FILE *out)
{
    for (int i = 0; i < n_tac; i++) {
        size_t len = strlen(tac[i]);
        if (len > 0 && tac[i][len - 1] == ':') fprintf(out, "%s\n", tac[i]);
        else                                   fprintf(out, "    %s\n", tac[i]);
    }
}

static Expr nuevo_temp(Tipo t)
{
    Expr e;
    snprintf(e.lugar, sizeof e.lugar, "t%d", ++n_temps);
    e.tipo = t;
    e.es_literal = 0;
    return e;
}

//literales
Expr literal(int valor, int linea)
{
    Expr e;
    snprintf(e.lugar, sizeof e.lugar, "%d", valor);
    e.es_literal = 1;
    if (valor < -128 || valor > 255) {
        error_sem(linea, "constante %d fuera del rango de 8 bits (-128 a 255)", valor);
        e.tipo = T_ERR;
    } else if (valor < 0)  e.tipo = T_S;
    else if (valor <= 127) e.tipo = T_LIT;
    else                   e.tipo = T_U;
    return e;
}

//operaciones
static int es_aritmetica(const char *op)
{
    return strcmp(op, "+") == 0 || strcmp(op, "-") == 0;
}

Expr op_binaria(const char *op, Expr a, Expr b, int linea)
{
    Tipo r;

    if (a.tipo == T_ERR || b.tipo == T_ERR) {
        Expr e = { "?", T_ERR, 0 };
        return e;
    }

    if (a.tipo == T_LIT && b.tipo == T_LIT) {
        r = T_LIT;
    } else if (a.tipo == T_LIT) {
        r = b.tipo;
    } else if (b.tipo == T_LIT) {
        r = a.tipo;
    } else if (es_aritmetica(op)) {
        if (a.tipo != b.tipo) {
            error_sem(linea, "'%s' exige operandos del mismo tipo: %s %s %s",
                      op, nombre_tipo(a.tipo), op, nombre_tipo(b.tipo));
            Expr e = { "?", T_ERR, 0 };
            return e;
        }
        r = a.tipo;
    } else {
        r = (a.tipo == T_U || b.tipo == T_U) ? T_U : T_S;
    }

    Expr t = nuevo_temp(r == T_LIT ? T_U : r);
    emitir("%s (%c) = %s %s %s", t.lugar, letra(t.tipo), a.lugar, op, b.lugar);
    if (r == T_LIT) t.tipo = T_LIT;
    return t;
}