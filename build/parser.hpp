/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     READ = 258,
     WRITE = 259,
     IF = 260,
     THEN = 261,
     ELSE = 262,
     END = 263,
     WHILE = 264,
     DO = 265,
     ASSIGN = 266,
     PLUS = 267,
     MINUS = 268,
     MUL = 269,
     DIV = 270,
     MOD = 271,
     EQ = 272,
     LT = 273,
     GT = 274,
     LE = 275,
     GE = 276,
     NE = 277,
     LPAREN = 278,
     RPAREN = 279,
     SEMICOLON = 280,
     NUMBER = 281,
     ID = 282,
     UMINUS = 283
   };
#endif
/* Tokens.  */
#define READ 258
#define WRITE 259
#define IF 260
#define THEN 261
#define ELSE 262
#define END 263
#define WHILE 264
#define DO 265
#define ASSIGN 266
#define PLUS 267
#define MINUS 268
#define MUL 269
#define DIV 270
#define MOD 271
#define EQ 272
#define LT 273
#define GT 274
#define LE 275
#define GE 276
#define NE 277
#define LPAREN 278
#define RPAREN 279
#define SEMICOLON 280
#define NUMBER 281
#define ID 282
#define UMINUS 283




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 25 "/Users/chinmayabharadwajhs/SSCD/tiny-codegen-cpp/parser.y"
{
    int num;
    std::string* str;
    tiny::ASTNode* node;
    tiny::Program* program;
    std::vector<tiny::ASTNodePtr>* stmtlist;
}
/* Line 1529 of yacc.c.  */
#line 113 "/Users/chinmayabharadwajhs/SSCD/tiny-codegen-cpp/build/parser.hpp"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

