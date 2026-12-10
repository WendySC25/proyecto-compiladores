#include "scanner.h"

const char *scanner_token_name(int token)
{
    switch (token) {
        // Fin
        case TOK_EOF: return "EOF";

        case TOK_T_CALICO:  return "T_CALICO";
        case TOK_T_TABBY:   return "T_TABBY";

        case TOK_ID:        return "ID";
        case TOK_NUM:       return "NUM";

        case TOK_OP_MAS:    return "OP_MAS";
        case TOK_OP_MENOS:  return "OP_MENOS";

        case TOK_AND:       return "AND";
        case TOK_OR:        return "OR";
        case TOK_XOR:       return "XOR";

        case TOK_OP_REL:    return "OP_REL";

        case TOK_PURRS:     return "PURRS";
        
        case TOK_IF:        return "IF";
        case TOK_JUMP_TO:   return "JUMP_TO";
        case TOK_BOX:       return "BOX";

        case TOK_MEOW:      return "MEOW";

        case TOK_LPAREN:    return "LPAREN";
        case TOK_RPAREN:    return "RPAREN";

        default:            return "UNKNOWN";
    }
}
