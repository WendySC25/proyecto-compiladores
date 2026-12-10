#ifndef SCANNER_H
#define SCANNER_H

#include "parser.tab.h"

#define TOK_EOF 0

enum { 
   REL_EQ, 
   REL_NE, 
   REL_LT, 
   REL_LE, 
   REL_GT,
   REL_GE
};

extern int errores_lexicos;

const char *scanner_token_name(int token);

#endif // SCANNER_H
