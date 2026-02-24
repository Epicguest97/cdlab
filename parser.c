#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "token.h"

/* Lexer functions */
void initLexer(const char *filename);
int getNextToken(struct token *t);

/* Global lookahead */
struct token lookahead;

void syntaxError(const char *expected)
{
    printf("Syntax Error at line %d, column %d\n",
           lookahead.row, lookahead.col);
    printf("Expected: %s\n", expected);
    printf("Found: %s\n", lookahead.token_name);
    exit(1);
}

void match(const char *expected)
{
    if (strcmp(lookahead.token_name, expected) == 0 ||
        strcmp(lookahead.type, expected) == 0)
    {
        if (!getNextToken(&lookahead))
            strcpy(lookahead.token_name, "EOF");
    }
    else
    {
        syntaxError(expected);
    }
}

/* Forward declarations */
void Program();
void declarations();
void data_type();
void identifier_list();
void assign_stat();

/* Program → main () { declarations assign_stat } */
void Program()
{
    if (strcmp(lookahead.token_name, "main") == 0)
        match("main");
    else
        syntaxError("main");

    match("(");
    match(")");
    match("{");

    declarations();
    assign_stat();

    match("}");

    printf("Parsing Successful\n");
}

/* declarations → data-type identifier-list ; declarations | ε */
void declarations()
{
    if (strcmp(lookahead.token_name, "int") == 0 ||
        strcmp(lookahead.token_name, "char") == 0)
    {
        data_type();
        identifier_list();
        match(";");
        declarations();
    }
    /* else epsilon */
}

/* data-type → int | char */
void data_type()
{
    if (strcmp(lookahead.token_name, "int") == 0)
        match("int");
    else if (strcmp(lookahead.token_name, "char") == 0)
        match("char");
    else
        syntaxError("int or char");
}

/* identifier-list → id | id , identifier-list */
void identifier_list()
{
    if (strcmp(lookahead.type, "id") == 0)
    {
        match("id");

        if (strcmp(lookahead.token_name, ",") == 0)
        {
            match(",");
            identifier_list();
        }
    }
    else
    {
        syntaxError("identifier");
    }
}

/* assign_stat → id = id ; | id = num ; */
void assign_stat()
{
    if (strcmp(lookahead.type, "id") == 0)
    {
        match("id");
        match("=");

        if (strcmp(lookahead.type, "id") == 0)
            match("id");
        else if (strcmp(lookahead.type, "num") == 0)
            match("num");
        else
            syntaxError("identifier or number");

        match(";");
    }
    else
    {
        syntaxError("identifier");
    }
}

int main()
{
    initLexer("test.input");

    if (!getNextToken(&lookahead))
    {
        printf("Empty File\n");
        return 0;
    }

    Program();

    return 0;
}