#ifndef GLOBAL_H
#define GLOBAL_H

#include <cctype>
#include <iostream>
#include <stack>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

// Tokens
enum TokenType {
  ID,
  CONST,
  OP,
  ASSIGN,
  LPAREN,
  RPAREN,
  KEYWORD,
  SEMI,
  LBRACE,
  RBRACE,
  COMMA,
  LSHIFT,
  STRING_LIT,
  CHAR_LIT,
  UNKNOWN,
  END
};

struct Token {
  TokenType type;
  string value;
};

// AST Nodes
enum NodeType {
  N_PROGRAM,
  N_DECL,
  N_ASSIGN,
  N_ADD,
  N_SUB,
  N_MUL,
  N_DIV,
  N_VAR,
  N_NUM,
  N_FUNC_DECL,
  N_FUNC_CALL,
  N_COUT,
  N_STR,
  N_CHAR,
  N_IF,
  N_SCOPE
};

struct ASTNode {
  NodeType type;
  string value;
  ASTNode *left;
  ASTNode *right;

  ASTNode(NodeType t, string v, ASTNode *l = nullptr, ASTNode *r = nullptr)
      : type(t), value(v), left(l), right(r) {}
};

// Three Address Code (TAC) Structure
struct TAC {
  string op;
  string arg1;
  string arg2;
  string result;
};

// Function prototypes for all 6 phases
vector<Token> lexical_analysis(const string &input);
ASTNode *syntax_analysis(const vector<Token> &tokens);
bool semantic_analysis(ASTNode *root);
vector<TAC> generate_icg(ASTNode *root);
vector<TAC> generate_icg_minimized(ASTNode *root);
vector<TAC> optimize_icg(const vector<TAC> &tac);
vector<string> generate_code(const vector<TAC> &tac);

// Helper functions declared in phase files but used elsewhere
void print_ast(ASTNode *root);
void print_ast_json(ASTNode *root);
void delete_ast(ASTNode *root);
void print_tac(const vector<TAC> &tac);

#endif
