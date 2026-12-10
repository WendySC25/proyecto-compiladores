%option noyywrap yylineno nodefault

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "scanner.h"

int errores_lexicos = 0;

static int columna = 1;

#define YY_USER_ACTION                                  \
    yylloc.first_line   = yylloc.last_line = yylineno;  \
    yylloc.first_column = columna;                      \
    yylloc.last_column  = columna + yyleng - 1;         \
    columna += yyleng;

static void error_lexico(const char *fmt, const char *lexema)
{
    fprintf(stderr, "Error léxxico, línea %d, columna %d: ", yylineno, yylloc.first_column);
    fprintf(stderr, fmt, lexema);
    fprintf(stderr, "\n");
    errores_lexicos++;
}

static int a_numero(const char *txt, int base)
{
    errno = 0;
    long v = strtol(txt, NULL, base);
    if(errno == ERANGE || v > 1000000) return 1000000;
    return (int)v;
}
%}

ID          [a-zA-Z_][a-zA-Z0-9_]*
INT         [0-9]+
HEX         0x[0-9a-f]+
HEX_ERROR    0[xX][0-9a-zA-Z_]*

%%

 /* Espacios */
[ \t\r]+        { }
\n              { columna = 1; }

 /* Comentario:  # ... #  */
"#"[^#\n]*"#"   { }
"#"[^#\n]*      { error_lexico("Comentario sin cerrar, falta '#' al final: '%s'", yytext); }

 /* KW */
"calico"        { return TOK_T_CALICO; }
"tabby"         { return TOK_T_TABBY; }

"if"            { return TOK_IF; }
"box"           { return TOK_BOX; }
"jump_to"       { return TOK_JUMP_TO; }

"purrs"         { return TOK_PURRS; }
"meow"          { return TOK_MEOW; }

"AND"           { return TOK_AND; }
"OR"            { return TOK_OR; }
"XOR"           { return TOK_XOR; }

 /* OP relacionales */
"=="            { yylval.op = REL_EQ; return TOK_OP_REL; }
"!="            { yylval.op = REL_NE; return TOK_OP_REL; }

"<="            { yylval.op = REL_LE; return TOK_OP_REL; }
">="            { yylval.op = REL_GE; return TOK_OP_REL; }

"<"             { yylval.op = REL_LT; return TOK_OP_REL; }
">"             { yylval.op = REL_GT; return TOK_OP_REL; }

 /* OP aritméticos y paréntesis */
"+"             { return TOK_OP_MAS; }
"-"             { return TOK_OP_MENOS; }

"("             { return TOK_LPAREN; }
")"             { return TOK_RPAREN; }

 /* NUM */
{HEX}           { yylval.num = a_numero(yytext + 2, 16); return TOK_NUM; }
{HEX_ERROR}     { error_lexico("Hexadecimal inválido '%s'", yytext); }
{INT}           { yylval.num = a_numero(yytext, 10); return TOK_NUM; }

 /* Ids */
{ID}            { yylval.str = strdup(yytext); return TOK_ID; }

<<EOF>>         { return TOK_EOF; }

 /* c.o.c. error */
.               { error_lexico("Caracter no válido '%s'", yytext); }

%%
