#include <stdio.h>
#include <string.h>
#include "scanner.h"
#include "semantica.h"

// Ari, este main es temporal, yo digo que después podemos ponerle una mejor estructura
extern FILE *yyin;
extern int   yyparse(void);
extern int   errores_sintacticos;

typedef struct yy_buffer_state *YY_BUFFER_STATE;
extern YY_BUFFER_STATE yy_scan_string(const char *str);

int main(int argc, char **argv) {

    if(argc == 3 && strcmp(argv[1], "-e") == 0) yy_scan_string(argv[2]);
    else if (argc == 2) {
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror(argv[1]); return 2; }
    } else if (argc != 1) {
        fprintf(stderr, "%s [file | -e \"codigo\"]\n", argv[0]);
        return 1;
    }

    yyparse();
    fin_programa();

    int total = errores_lexicos + errores_sintacticos + errores_semanticos;
    if(total > 0) {
        fprintf(stderr, "ERROR. Hay %d errores léxicos, %d sintácticos y %d semánticos. No se genera código.\n",
                errores_lexicos, errores_sintacticos, errores_semanticos);
        return 1;
    }

    printf("Pasa análisis léxico, sintáctico y semántico ^^\n\nCódigo de tres direcciones:\n");
    tac_imprimir(stdout);
    return 0;
}