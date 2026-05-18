%{
#include <cstdio>
#include <cstdlib>
#include <string>
#include <memory>
#include <vector>
#include <iostream>
#include <map>
#include "include/parser_types.h"
#include "include/ast_nodes.h"
#include "include/code_generator.h"
#include "include/symbol_table.h"

extern int yylex();
extern int yylineno;
extern char* yytext;

void yyerror(const char* s);

// Global AST root
std::shared_ptr<tiny::Program> g_program;

%}

%union {
    int num;
    std::string* str;
    tiny::ASTNode* node;
    tiny::Program* program;
    std::vector<tiny::ASTNodePtr>* stmtlist;
}

/* Token declarations */
%token READ WRITE IF THEN ELSE END WHILE DO
%token ASSIGN PLUS MINUS MUL DIV MOD
%token EQ LT GT LE GE NE
%token LPAREN RPAREN SEMICOLON
%token <num> NUMBER
%token <str> ID

/* Type declarations */
%type <program> program
%type <stmtlist> statement_list
%type <node> statement
%type <node> assignment_stmt
%type <node> read_stmt
%type <node> write_stmt
%type <node> if_stmt
%type <node> while_stmt
%type <node> expression
%type <node> simple_expression
%type <node> term
%type <node> factor
%type <str> relop

/* Operator precedence and associativity */
%left PLUS MINUS
%left MUL DIV MOD
%nonassoc UMINUS

%%

program
    : statement_list
        {
            g_program = std::make_shared<tiny::Program>(*($1));
            delete $1;
        }
    | /* empty */
        {
            g_program = std::make_shared<tiny::Program>(std::vector<tiny::ASTNodePtr>{});
        }
    ;

statement_list
    : statement
        {
            $$ = new std::vector<tiny::ASTNodePtr>();
            if ($1) {
                $$->push_back(std::shared_ptr<tiny::ASTNode>($1));
            }
        }
    | statement_list statement
        {
            if ($2) {
                $1->push_back(std::shared_ptr<tiny::ASTNode>($2));
            }
            $$ = $1;
        }
    ;

statement
    : assignment_stmt { $$ = $1; }
    | read_stmt { $$ = $1; }
    | write_stmt { $$ = $1; }
    | if_stmt { $$ = $1; }
    | while_stmt { $$ = $1; }
    ;

assignment_stmt
    : ID ASSIGN expression SEMICOLON
        {
            $$ = new tiny::AssignmentStatement(
                *$1,
                std::shared_ptr<tiny::ASTNode>($3)
            );
            delete $1;
        }
    ;

read_stmt
    : READ ID SEMICOLON
        {
            $$ = new tiny::ReadStatement(*$2);
            delete $2;
        }
    ;

write_stmt
    : WRITE expression SEMICOLON
        {
            $$ = new tiny::WriteStatement(std::shared_ptr<tiny::ASTNode>($2));
        }
    ;

if_stmt
    : IF expression THEN statement_list END SEMICOLON
        {
            $$ = new tiny::IfStatement(
                std::shared_ptr<tiny::ASTNode>($2),
                *$4
            );
            delete $4;
        }
    | IF expression THEN statement_list ELSE statement_list END SEMICOLON
        {
            $$ = new tiny::IfStatement(
                std::shared_ptr<tiny::ASTNode>($2),
                *$4,
                *$6
            );
            delete $4;
            delete $6;
        }
    ;

while_stmt
    : WHILE expression DO statement_list END SEMICOLON
        {
            $$ = new tiny::WhileStatement(
                std::shared_ptr<tiny::ASTNode>($2),
                *$4
            );
            delete $4;
        }
    ;

expression
    : simple_expression
        { $$ = $1; }
    | simple_expression relop simple_expression
        {
            $$ = new tiny::BinaryOp(
                *$2,
                std::shared_ptr<tiny::ASTNode>($1),
                std::shared_ptr<tiny::ASTNode>($3)
            );
            delete $2;
        }
    ;

relop
    : EQ { $$ = new std::string("="); }
    | LT { $$ = new std::string("<"); }
    | GT { $$ = new std::string(">"); }
    | LE { $$ = new std::string("<="); }
    | GE { $$ = new std::string(">="); }
    | NE { $$ = new std::string("!="); }
    ;

simple_expression
    : term
        { $$ = $1; }
    | simple_expression PLUS term
        {
            $$ = new tiny::BinaryOp(
                "+",
                std::shared_ptr<tiny::ASTNode>($1),
                std::shared_ptr<tiny::ASTNode>($3)
            );
        }
    | simple_expression MINUS term
        {
            $$ = new tiny::BinaryOp(
                "-",
                std::shared_ptr<tiny::ASTNode>($1),
                std::shared_ptr<tiny::ASTNode>($3)
            );
        }
    ;

term
    : factor
        { $$ = $1; }
    | term MUL factor
        {
            $$ = new tiny::BinaryOp(
                "*",
                std::shared_ptr<tiny::ASTNode>($1),
                std::shared_ptr<tiny::ASTNode>($3)
            );
        }
    | term DIV factor
        {
            $$ = new tiny::BinaryOp(
                "/",
                std::shared_ptr<tiny::ASTNode>($1),
                std::shared_ptr<tiny::ASTNode>($3)
            );
        }
    | term MOD factor
        {
            $$ = new tiny::BinaryOp(
                "%",
                std::shared_ptr<tiny::ASTNode>($1),
                std::shared_ptr<tiny::ASTNode>($3)
            );
        }
    ;

factor
    : NUMBER
        { $$ = new tiny::Number($1); }
    | ID
        {
            $$ = new tiny::Identifier(*$1);
            delete $1;
        }
    | LPAREN expression RPAREN
        { $$ = $2; }
    | MINUS factor %prec UMINUS
        {
            $$ = new tiny::BinaryOp(
                "-",
                std::shared_ptr<tiny::ASTNode>(new tiny::Number(0)),
                std::shared_ptr<tiny::ASTNode>($2)
            );
        }
    ;

%%

void yyerror(const char* s) {
    std::cerr << "Parse error at line " << yylineno << ": " << s << std::endl;
}

std::shared_ptr<tiny::Program> parse_file(const char* filename) {
    extern FILE* yyin;
    yyin = fopen(filename, "r");
    if (!yyin) {
        perror("fopen");
        return nullptr;
    }
    
    g_program = nullptr;
    int result = yyparse();
    fclose(yyin);
    
    if (result != 0) {
        return nullptr;
    }
    
    return g_program;
}
