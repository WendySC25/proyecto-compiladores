%code requires {
#include "semantica.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include "semantica.h"

int  yylex(void);
void yyerror(const char *msg);

int errores_sintacticos = 0;
%}

%expect 1

%locations
%define parse.error verbose

%union {
    int   num;    
    char *str;
    int   op;  
    Tipo  tipo;
    Expr  expr;
    Cond  cond;
}

%token <str> TOK_ID
%token <num> TOK_NUM

%token <op>  TOK_OP_REL

%token TOK_T_CALICO TOK_T_TABBY

%token TOK_IF TOK_BOX TOK_JUMP_TO

%token TOK_PURRS TOK_MEOW

%token TOK_OP_MAS TOK_OP_MENOS

%token TOK_AND TOK_OR TOK_XOR

%token TOK_LPAREN TOK_RPAREN

%left TOK_OR
%left TOK_XOR
%left TOK_AND

%left TOK_OP_MAS TOK_OP_MENOS

%type <tipo> tipo
%type <expr> expr termino
%type <cond> condicion

%%

programa
    : declaraciones sentencias
    ;

declaraciones
    : declaraciones declaracion
    | %empty
    ;

declaracion
    : tipo TOK_ID TOK_MEOW                { ts_declarar($2, $1, @2.first_line); free($2); }
    | tipo TOK_ID TOK_PURRS expr TOK_MEOW {
                                            ts_declarar($2, $1, @2.first_line);
                                            asignar($2, $4, @3.first_line);
                                            free($2);
                                          }
    | error TOK_MEOW                      { yyerrok; }
    ;

sentencias
    : sentencias sentencia
    | %empty
    ;

tipo
    : TOK_T_CALICO                        { $$ = T_S; }
    | TOK_T_TABBY                         { $$ = T_U; }
    ;

sentencia
    : TOK_ID TOK_PURRS expr TOK_MEOW                { asignar($1, $3, @2.first_line); free($1); }
    | TOK_BOX TOK_ID TOK_MEOW                       { definir_etiqueta($2, @2.first_line); free($2); }
    | TOK_JUMP_TO TOK_ID TOK_MEOW                   { salto($2, @2.first_line); free($2); }
    | TOK_IF condicion TOK_JUMP_TO TOK_ID TOK_MEOW  { condicional($2, $4, @1.first_line); free($4); }
    | error TOK_MEOW                      { yyerrok; }
    ;

condicion
    : expr TOK_OP_REL expr                { $$.a = $1; $$.rel = $2; $$.b = $3; }
    ;

expr
    : expr TOK_OP_MAS   expr              { $$ = op_binaria("+",   $1, $3, @2.first_line); }
    | expr TOK_OP_MENOS expr              { $$ = op_binaria("-",   $1, $3, @2.first_line); }
    | expr TOK_AND      expr              { $$ = op_binaria("AND", $1, $3, @2.first_line); }
    | expr TOK_XOR      expr              { $$ = op_binaria("XOR", $1, $3, @2.first_line); }
    | expr TOK_OR       expr              { $$ = op_binaria("OR",  $1, $3, @2.first_line); }
    | termino                             { $$ = $1; }
    ;

termino
    : TOK_NUM                             { $$ = literal($1,  @1.first_line); }
    | TOK_OP_MENOS TOK_NUM                { $$ = literal(-$2, @1.first_line); }
    | TOK_ID                              { $$ = ts_usar($1,  @1.first_line); free($1); }
    | TOK_LPAREN expr TOK_RPAREN          { $$ = $2; }
    ;

%%

void yyerror(const char *msg){
    fprintf(stderr, "Error sintáctico, línea %d, columna %d: %s\n", yylloc.first_line, yylloc.first_column, msg);
    errores_sintacticos++;
}
