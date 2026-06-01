#ifndef  ANALEX_DO_BLOCK
#define  ANALEX_DO_BLOCK
#define TAM_MAX_LEXEMA 100
#define MAX_LITERAIS 500
#define MAX_SIMBOLOS 500

enum TOKEN_CAT {
    ID = 1,     // Identificadores e Palavras Reservadas
    PR,         // Palavras Reservadas
    SN,         // Sinais (Operadores e Delimitadores)
    CT_I,       // Constante numérica inteira (intcon)
    CT_R,       // Constante numérica real (realcon)
    CT_C,       // Constante de caractere (charcon)
    CT_S,       // Constante de cadeia (stringcon)
    FIM_ARQ     // Fim do arquivo fonte
}; //Categorias de Token

enum SINAIS {
    ADICAO = 1, SUBTRACAO, MULTIPLIC, DIVISAO,
    AND, OR_LOG, NOT,          // sendo OR_LOG o operador duplo(||)

    IGUAL, DIFERENTE, MENOR_IGUAL, MENOR, MAIOR_IGUAL, MAIOR,

    ATRIB, // =
    DP_PONTOS, // ::
    ABRE_PAR, FECHA_PAR,
    ABRE_COL, FECHA_COL,
    ABRE_CHAV, FECHA_CHAV,
    VIRGULA, 
    REF // &
}; // Sinais válidos da linguagem


enum PALAVRAS_RES {
    BLOCK = 1, MAIN, ENDBLOCK, WITH,
    DO, WHILE, ENDWHILE, IF, ELSEIF,
    ELSE, ENDIF, VARYING, FROM, TO,
    DOWNTO, FOR, TIMES, GOBACK,
    GETINT, GETREAL, GETCHAR,
    PUTINT, PUTREAL, PUTCHAR,
    TIPO_INT, TIPO_REAL, TIPO_CHAR, TIPO_BOOL
};

typedef

    struct {
        enum TOKEN_CAT cat;    // deve receber uma das constantes de enum TOKEN_CAT
        union { // parte variável do registro
            int codigo;  // SN e PR (sinal e palavra reservada)
            char lexema[TAM_MAX_LEXEMA];  // ID, CT_S (id, string)
            int valInt; // CT_I e CT_C (int e caracter)
            float valReal; // CT_R (real)
        };

    } TOKEN; // Tipo TOKEN

#endif

/* Contador de linhas do código fonte */

extern int contLinha;
extern char tabelaLiterais[MAX_LITERAIS][TAM_MAX_LEXEMA];
extern int contLiteral;