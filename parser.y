
%{
#include <stdio.h>
#include <stdlib.h>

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

%%

programa
    : declaraciones sentencias
    ;

declaraciones
    : declaraciones declaracion
    | %empty
    ;

declaracion
    : tipo TOK_ID TOK_MEOW
    | tipo TOK_ID TOK_PURRS expr TOK_MEOW
    | error TOK_MEOW                      { yyerrok; }
    ;

sentencias
    : sentencias sentencia
    | %empty
    ;

tipo
    : TOK_T_CALICO                        /* signed   */
    | TOK_T_TABBY                         /* unsigned */
    ;

sentencia
    : TOK_ID TOK_PURRS expr TOK_MEOW                    
    | TOK_BOX TOK_ID TOK_MEOW                           /* etiqueta  */
    | TOK_JUMP_TO TOK_ID TOK_MEOW                       /* goto     */
    | TOK_IF condicion TOK_JUMP_TO TOK_ID TOK_MEOW      /* goto condicional  */
    | error TOK_MEOW                      { yyerrok; }  
    ;

condicion
    : expr TOK_OP_REL expr
    ;

expr
    : expr TOK_OP_MAS   expr
    | expr TOK_OP_MENOS expr
    | expr TOK_AND      expr
    | expr TOK_XOR      expr
    | expr TOK_OR       expr
    | termino
    ;

termino
    : TOK_NUM
    | TOK_OP_MENOS TOK_NUM
    | TOK_ID
    | TOK_LPAREN expr TOK_RPAREN
    ;

%%

void yyerror(const char *msg){
    fprintf(stderr, "Error sintáctico, línea %d, columna %d: %s\n", yylloc.first_line, yylloc.first_column, msg);
    errores_sintacticos++;
}
