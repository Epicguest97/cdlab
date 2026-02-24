#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "token.h"

#define MAX_LEX 100


static const char *keywords[] = {
    "int", "float", "char", "if", "else",
    "for", "while", "return", "void", "switch"
};

#define KEYWORD_COUNT (sizeof(keywords) / sizeof(keywords[0]))


static FILE *sourceFile = NULL;
static unsigned int row = 1, col = 0;
static int currentChar = 0;


void initLexer(const char *filename)
{
    sourceFile = fopen(filename, "r");
    if (!sourceFile)
    {
        perror("Cannot open file");
        exit(1);
    }

    currentChar = fgetc(sourceFile);
    row = 1;
    col = 1;
}

static int nextChar()
{
    if (currentChar == EOF)
        return EOF;

    int c = currentChar;
    currentChar = fgetc(sourceFile);

    if (c == '\n')
    {
        row++;
        col = 1;
    }
    else
    {
        col++;
    }

    return c;
}

static void skipSpace()
{
    while (isspace(currentChar))
        nextChar();
}

static void skipSingleLineComment()
{
    while (currentChar != '\n' && currentChar != EOF)
        nextChar();
}

static void skipMultiLineComment()
{
    nextChar();
    while (currentChar != EOF)
    {
        if (currentChar == '*')
        {
            nextChar();
            if (currentChar == '/')
            {
                nextChar();
                break;
            }
        }
        else
        {
            nextChar();
        }
    }
}

static void readAlnum(char *lexeme)
{
    int i = 0;
    while (isalnum(currentChar) || currentChar == '_')
    {
        if (i < MAX_LEX - 1)
            lexeme[i++] = nextChar();
        else
            nextChar();
    }
    lexeme[i] = '\0';
}

static void readOperator(char *lexeme)
{
    int i = 0;
    lexeme[i++] = nextChar();

    if ((lexeme[0] == '+' && currentChar == '+') ||
        (lexeme[0] == '-' && currentChar == '-') ||
        (lexeme[0] == '=' && currentChar == '=') ||
        (lexeme[0] == '!' && currentChar == '=') ||
        (lexeme[0] == '<' && currentChar == '=') ||
        (lexeme[0] == '>' && currentChar == '=') ||
        (lexeme[0] == '&' && currentChar == '&') ||
        (lexeme[0] == '|' && currentChar == '|'))
    {
        lexeme[i++] = nextChar();
    }

    lexeme[i] = '\0';
}

static void readSpecial(char *lexeme)
{
    lexeme[0] = nextChar();
    lexeme[1] = '\0';
}

int getNextToken(struct token *t)
{
    char lexeme[MAX_LEX];

    while (currentChar != EOF)
    {
        skipSpace();

        int c = currentChar;
        if (c == EOF)
            return 0;

        if (c == '#') {
            while (currentChar != '\n' && currentChar != EOF)
                nextChar();
            if (currentChar == '\n')
                nextChar();
            continue;
        }

        if (c == '/')
        {
            nextChar();
            if (currentChar == '/')
            {
                skipSingleLineComment();
                continue;
            }
            else if (currentChar == '*')
            {
                skipMultiLineComment();
                continue;
            }
            else
            {
                lexeme[0] = '/';
                lexeme[1] = '\0';
                t->row = row;
                t->col = col - 1;
                strcpy(t->token_name, lexeme);
                idTokenType(t);
                return 1;
            }
        }

        if (strchr("+-*%=<>!&|", c))
        {
            t->row = row;
            t->col = col;
            readOperator(lexeme);
            strcpy(t->token_name, lexeme);
            idTokenType(t);
            return 1;
        }

        if (isSpecSym(c))
        {
            t->row = row;
            t->col = col;
            readSpecial(lexeme);
            strcpy(t->token_name, lexeme);
            idTokenType(t);
            return 1;
        }

        if (isalnum(c) || c == '_')
        {
            t->row = row;
            t->col = col;
            readAlnum(lexeme);
            strcpy(t->token_name, lexeme);
            idTokenType(t);
            return 1;
        }

        nextChar();
    }

    return 0;
}

/* -------------------- TOKEN CLASSIFICATION -------------------- */

int isArithOp(const char *lexeme)
{
    return (!strcmp(lexeme, "+") || !strcmp(lexeme, "-") ||
            !strcmp(lexeme, "*") || !strcmp(lexeme, "/") ||
            !strcmp(lexeme, "%") || !strcmp(lexeme, "++") ||
            !strcmp(lexeme, "--"));
}

int isRelOp(const char *lexeme)
{
    return (!strcmp(lexeme, "<") || !strcmp(lexeme, ">") ||
            !strcmp(lexeme, "<=") || !strcmp(lexeme, ">=") ||
            !strcmp(lexeme, "==") || !strcmp(lexeme, "!=") ||
            !strcmp(lexeme, "="));
}

int isLogOp(const char *lexeme)
{
    return (!strcmp(lexeme, "&&") || !strcmp(lexeme, "||") ||
            !strcmp(lexeme, "!"));
}

int isNum(const char *lexeme)
{
    int i = 0, dot = 0;

    if (lexeme[i] == '+' || lexeme[i] == '-')
        i++;

    for (; lexeme[i]; i++)
    {
        if (lexeme[i] == '.')
        {
            dot++;
            if (dot > 1)
                return 0;
        }
        else if (!isdigit(lexeme[i]))
            return 0;
    }

    return (i > 0);
}

int isStringLit(const char *lexeme)
{
    int len = strlen(lexeme);
    if (len < 2 || lexeme[0] != '"' || lexeme[len - 1] != '"')
        return 0;
    return 1;
}

int isKey(const char *lexeme)
{
    for (int i = 0; i < KEYWORD_COUNT; i++)
        if (strcmp(lexeme, keywords[i]) == 0)
            return 1;
    return 0;
}

int isIden(const char *lexeme)
{
    if (!isalpha(lexeme[0]) && lexeme[0] != '_')
        return 0;

    for (int i = 1; lexeme[i]; i++)
        if (!isalnum(lexeme[i]) && lexeme[i] != '_')
            return 0;

    return !isKey(lexeme);
}

int isSpecSym(char ch)
{
    return (ch == ';' || ch == ',' || ch == '(' || ch == ')' ||
            ch == '{' || ch == '}' || ch == '[' || ch == ']' ||
            ch == ':' || ch == '?');
}

void idTokenType(struct token *t)
{
    if (isKey(t->token_name))
        strcpy(t->type, "kw");
    else if (isArithOp(t->token_name))
        strcpy(t->type, "arithop");
    else if (isRelOp(t->token_name))
        strcpy(t->type, "relop");
    else if (isLogOp(t->token_name))
        strcpy(t->type, "logop");
    else if (isNum(t->token_name))
        strcpy(t->type, "num");
    else if (isStringLit(t->token_name))
        strcpy(t->type, "literal");
    else if (isIden(t->token_name))
        strcpy(t->type, "id");
    else
        strcpy(t->type, "specsym");
}