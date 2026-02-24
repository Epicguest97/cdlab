#ifndef TOKEN_H
#define TOKEN_H

#define MAX 100

struct token
{
    char token_name[MAX];
    int index;
    unsigned int row, col;
    char type[MAX];
};

/* Function declarations only */

void initLexer(const char *filename);
int getNextToken(struct token *t);

int isArithOp(const char *lexeme);
int isRelOp(const char *lexeme);
int isLogOp(const char *lexeme);
int isNum(const char *lexeme);
int isStringLit(const char *lexeme);
int isKey(const char *lexeme);
int isIden(const char *lexeme);
int isSpecSym(char ch);
void idTokenType(struct token *t);

#endif