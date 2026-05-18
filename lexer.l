%{
#include <cstdlib>
#include <string>
#include "include/parser_types.h"
#include "parser.hpp"

#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-parameter"
%}

%option yylineno
%option noyywrap

%%

[ \t\r]+             { /* Skip whitespace */ }
\n                   { /* Skip newline */ }
"{"[^}]*"}"          { /* Skip comments */ }

"read"               { return READ; }
"write"              { return WRITE; }
"if"                 { return IF; }
"then"               { return THEN; }
"else"               { return ELSE; }
"end"                { return END; }
"while"              { return WHILE; }
"do"                 { return DO; }

":="                 { return ASSIGN; }
"<="                 { return LE; }
">="                 { return GE; }
"!="                 { return NE; }
"="                  { return EQ; }
"<"                  { return LT; }
">"                  { return GT; }
"+"                  { return PLUS; }
"-"                  { return MINUS; }
"*"                  { return MUL; }
"/"                  { return DIV; }
"%"                  { return MOD; }

"("                  { return LPAREN; }
")"                  { return RPAREN; }
";"                  { return SEMICOLON; }

[0-9]+               { yylval.num = atoi(yytext); return NUMBER; }
[a-zA-Z]+            { yylval.str = new std::string(yytext); return ID; }

<<EOF>>              { return 0; }

%%
