#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include "Analex.h"

int contLinha = 1;
char tabelaLiterais[MAX_LITERAIS][TAM_MAX_LEXEMA];
int contLiteral = 0;

void error(char msg[]) {
    printf("\nErro Lexico na linha %d: %s\n", contLinha, msg);
    exit(1);
}

int palavra_reservada(char lexema[]) {
    if (strcmp(lexema, "block") == 0 || strcmp(lexema, "BLOCK") == 0) return BLOCK;
    if (strcmp(lexema, "main") == 0 || strcmp(lexema, "MAIN") == 0) return MAIN;
    if (strcmp(lexema, "endblock") == 0 || strcmp(lexema, "ENDBLOCK") == 0) return ENDBLOCK;
    if (strcmp(lexema, "with") == 0 || strcmp(lexema, "WITH") == 0) return WITH;
    if (strcmp(lexema, "do") == 0 || strcmp(lexema, "DO") == 0) return DO;
    if (strcmp(lexema, "while") == 0 || strcmp(lexema, "WHILE") == 0) return WHILE;
    if (strcmp(lexema, "endwhile") == 0 || strcmp(lexema, "ENDWHILE") == 0) return ENDWHILE;
    if (strcmp(lexema, "if") == 0 || strcmp(lexema, "IF") == 0) return IF;
    if (strcmp(lexema, "elseif") == 0 || strcmp(lexema, "ELSEIF") == 0) return ELSEIF;
    if (strcmp(lexema, "else") == 0 || strcmp(lexema, "ELSE") == 0) return ELSE;
    if (strcmp(lexema, "endif") == 0 || strcmp(lexema, "ENDIF") == 0) return ENDIF;
    if (strcmp(lexema, "varying") == 0 || strcmp(lexema, "VARYING") == 0) return VARYING;
    if (strcmp(lexema, "from") == 0 || strcmp(lexema, "FROM") == 0) return FROM;
    if (strcmp(lexema, "to") == 0 || strcmp(lexema, "TO") == 0) return TO;
    if (strcmp(lexema, "downto") == 0 || strcmp(lexema, "DOWNTO") == 0) return DOWNTO;
    if (strcmp(lexema, "for") == 0 || strcmp(lexema, "FOR") == 0) return FOR;
    if (strcmp(lexema, "times") == 0 || strcmp(lexema, "TIMES") == 0) return TIMES;
    if (strcmp(lexema, "goback") == 0 || strcmp(lexema, "GOBACK") == 0) return GOBACK;
    if (strcmp(lexema, "getint") == 0 || strcmp(lexema, "GETINT") == 0) return GETINT;
    if (strcmp(lexema, "getreal") == 0 || strcmp(lexema, "GETREAL") == 0) return GETREAL;
    if (strcmp(lexema, "getchar") == 0 || strcmp(lexema, "GETCHAR") == 0) return GETCHAR;
    if (strcmp(lexema, "putint") == 0 || strcmp(lexema, "PUTINT") == 0) return PUTINT;
    if (strcmp(lexema, "putreal") == 0 || strcmp(lexema, "PUTREAL") == 0) return PUTREAL;
    if (strcmp(lexema, "putchar") == 0 || strcmp(lexema, "PUTCHAR") == 0) return PUTCHAR;
    if (strcmp(lexema, "int") == 0 || strcmp(lexema, "INT") == 0) return TIPO_INT;
    if (strcmp(lexema, "real") == 0 || strcmp(lexema, "REAL") == 0) return TIPO_REAL;
    if (strcmp(lexema, "char") == 0 || strcmp(lexema, "CHAR") == 0) return TIPO_CHAR;
    if (strcmp(lexema, "bool") == 0 || strcmp(lexema, "BOOL") == 0) return TIPO_BOOL;
    
    return 0;

}

TOKEN AnaLex(FILE *fd) {
    char lexema[TAM_MAX_LEXEMA] = "";
    int tamLex = 0;
    TOKEN t;
    char c;

    while (true) {
        c = fgetc(fd);

        if (c == ' ' || c == '\t') {
            continue;
        }
        if (c == '\n') {
            contLinha++;
            continue;
        }
        if (c == EOF) {
            t.cat = FIM_ARQ;
            return t;
        }

        if (isalpha(c) || c == '_') { // verifica se string consiste em letras ou sublinhado
            lexema[tamLex++] = c;
            int temLetra = isalpha(c) ? 1 : 0;
            int primeiroNaoSublinhadoEhDigito = 0;
            
            while (true) {
                c = fgetc(fd);
                if (isalnum(c) || c == '_') { // verifica se é alfanum ou caracter
                    if (!temLetra && isdigit(c)) {
                        primeiroNaoSublinhadoEhDigito = 1;
                    }
                    if (isalpha(c)) temLetra = 1;
                    if (tamLex < TAM_MAX_LEXEMA - 1) lexema[tamLex++] = c;
                } else {
                    ungetc(c, fd); // Devolve OUTRO*
                    break;
                }
            }
            lexema[tamLex] = '\0';
            
            if (primeiroNaoSublinhadoEhDigito) {
                error("Identificador mal formatado (a primeira letra apos sublinhados nao pode ser um numero)!");
            }
            if (!temLetra) {
                error("Identificador mal formatado (deve conter pelo menos uma letra)!");
            }
            
            int codigoPR = palavra_reservada(lexema);
            if (codigoPR > 0) { //é palavra reservada
                t.cat = PR;
                t.codigo = codigoPR;
            } else { // é id
                t.cat = ID;
                strcpy(t.lexema, lexema);
            }
            return t;
        }

        if (isdigit(c)) {
            lexema[tamLex++] = c;
            bool ehReal = false;
            
            while (true) {
                c = fgetc(fd);
                if (isdigit(c)) {
                    if (tamLex < TAM_MAX_LEXEMA - 1) lexema[tamLex++] = c;
                } else if (c == '.' && !ehReal) {
                    ehReal = true;
                    if (tamLex < TAM_MAX_LEXEMA - 1) lexema[tamLex++] = c;
                } else if (isalpha(c) || c == '_') {
                    error("Identificador invalido ou numero mal formatado (numero seguido de letra/sublinhado)!");
                } else {
                    ungetc(c, fd);
                    break;
                }
            }
            lexema[tamLex] = '\0';

            if (ehReal) {
                if (lexema[tamLex - 1] == '.') {
                    error("Numero real mal formatado (faltam digitos apos o ponto)!");
                }
                t.cat = CT_R;
                t.valReal = atof(lexema);
            } else {
                t.cat = CT_I;
                t.valInt = atoi(lexema);
            }
            return t;
        }

        switch (c) {
            case '+': t.cat = SN; t.codigo = ADICAO; return t;
            case '-': t.cat = SN; t.codigo = SUBTRACAO; return t;
            case '*': t.cat = SN; t.codigo = MULTIPLIC; return t;
            case '(': t.cat = SN; t.codigo = ABRE_PAR; return t;
            case ')': t.cat = SN; t.codigo = FECHA_PAR; return t;
            case '[': t.cat = SN; t.codigo = ABRE_COL; return t;
            case ']': t.cat = SN; t.codigo = FECHA_COL; return t;
            case '{': t.cat = SN; t.codigo = ABRE_CHAV; return t;
            case '}': t.cat = SN; t.codigo = FECHA_CHAV; return t;
            case ',': t.cat = SN; t.codigo = VIRGULA; return t;

            case '/':
                c = fgetc(fd);
                if (c == '/') {
                    while ((c = fgetc(fd)) != '\n' && c != EOF);
                    if (c == '\n') contLinha++;
                    continue; // continua, nao é mais comentario
                } else {
                    ungetc(c, fd); // divisao
                    t.cat = SN;
                    t.codigo = DIVISAO;
                    return t;
                }

            case '=':
                c = fgetc(fd);
                if (c == '=') {
                    t.cat = SN; t.codigo = IGUAL;
                } else {
                    ungetc(c, fd);
                    t.cat = SN; t.codigo = ATRIB;
                }
                return t;

            case '<':
                c = fgetc(fd);
                if (c == '=') {
                    t.cat = SN; t.codigo = MENOR_IGUAL;
                } else {
                    ungetc(c, fd);
                    t.cat = SN; t.codigo = MENOR;
                }
                return t;

            case '>':
                c = fgetc(fd);
                if (c == '=') {
                    t.cat = SN; t.codigo = MAIOR_IGUAL;
                } else {
                    ungetc(c, fd);
                    t.cat = SN; t.codigo = MAIOR;
                }
                return t;

            case '!':
                c = fgetc(fd);
                if (c == '=') {
                    t.cat = SN; t.codigo = DIFERENTE;
                } else {
                    ungetc(c, fd);
                    t.cat = SN; t.codigo = NOT;
                }
                return t;

            case '&':
                c = fgetc(fd);
                if (c == '&') {
                    t.cat = SN; t.codigo = AND; //caso o operador seja duplo (&&)
                } else {
                    ungetc(c, fd);
                    t.cat = SN; t.codigo = REF; //caso o operador seja bitwise (&), que também é usado para referência
                }
                return t;

            case '|':
                c = fgetc(fd);
                if (c == '|') {
                    t.cat = SN; t.codigo = OR_LOG; //caso o operador seja duplo (||)
                    return t;
                } else {
                    error("Caractere inválido: esperado '|' após '|'");
                }

                case ':':
                c = fgetc(fd);
                if (c == ':') {
                    t.cat = SN; t.codigo = DP_PONTOS;
                    return t;
                } else {
                    ungetc(c, fd);
                    error("Caractere inválido: esperado ':' após ':'");
                }
                break;

            case '"':
                tamLex = 0;
                while (true) {
                    c = fgetc(fd);
                    if (c == '"') {
                        break;
                    } else if (c == '\n') {
                        error("String mal formatada (quebra de linha nao permitida)!");
                    } else if (c == EOF) {
                        error("String mal formatada (fim de arquivo inesperado)!");
                    } else if (!isprint(c)) {
                        error("String contem caractere nao imprimivel!");
                    }
                    if (tamLex < TAM_MAX_LEXEMA - 1) lexema[tamLex++] = c;
                }
                lexema[tamLex] = '\0';
                if (contLiteral>=MAX_LITERAIS){
                    error("Erro: Tabela de literais cheia!");
                }
                strcpy(tabelaLiterais[contLiteral], lexema); // armazena string lida na tabela dos literais
                t.valInt = contLiteral; // salva o indice da string
                t.cat = CT_S;
                contLiteral++; // incrementa o contador de literais
                return t;

            case '\'': //apostrofo
                c = fgetc(fd); // lê o caractere interno
                if (c == '\\') {
                    char esc = fgetc(fd);
                    if (esc == 'n') {
                        c = '\n';
                    } else if (esc == '0') {
                        c = '\0';
                    } else {
                        error("Constante de caractere mal formatada (escape invalido)!");
                    }
                } else if (!isprint(c) || c == '\'' || c == '\\') {
                    error("Constante de caractere mal formatada ou invalida!");
                }

                char proximo = fgetc(fd);
                if (proximo == '\'') {
                    t.cat = CT_C;
                    t.valInt = (int)c; // transferencia de valor para um codigo interno
                    return t; // se fechou termina a leitura
                } else {
                    error("Constante de caractere mal formatada (esperado apostrofo final)!");
                }
                break;

            default:
                error("Caracter invalido na expressao!");
        }
    }
}



int main( int argc, char *argv[]) {
    FILE *fd;
    TOKEN tk;

    
    if (argc < 2) {
        // verifca se usuário passou o nome do arquivo (argumento)
        printf("Erro: Uso correto: %s <nome_do_arquivo>\n", argv[0]);
        exit(1);
    }

    if ((fd = fopen(argv[1], "r")) == NULL) {    //tenta abrir o arquivo passado
        printf("Erro: Arquivo '%s' nao encontrado.\n", argv[1]);
        exit(1);
    }

    printf("LINHA %d: ", contLinha);
    int linhaAtual = 1;

    while (1) {
        tk = AnaLex(fd);

        if (contLinha != linhaAtual && tk.cat != FIM_ARQ) {
            printf("\nLINHA %d: ", contLinha);
            linhaAtual = contLinha;
        }

        switch (tk.cat) {
            case ID:
                printf("<ID, %s> ", tk.lexema);
                break;
            case PR:
                printf("<PR, codigo_%d> ", tk.codigo);
                break;
            case CT_I:
                printf("<CT_I, %d> ", tk.valInt);
                break;
            case CT_R:
                printf("<CT_R, %.2f> ", tk.valReal);
                break;
            case CT_C:
                printf("<CT_C, '%c'> ", (char)tk.valInt);
                break;
            case CT_S:
                printf("<CT_S, indice_%d> ", tk.valInt);
                break;
            case SN:
                printf("<SN, codigo_%d> ", tk.codigo);
                break;
            case FIM_ARQ:
                printf("\n<Fim do arquivo>\n");
                break;
        } 

        if (tk.cat == FIM_ARQ) break;
    }

    fclose(fd);
    return 0;
}



