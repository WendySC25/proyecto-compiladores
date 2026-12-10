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