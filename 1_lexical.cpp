#include "global.h"

// Phase 1: Lexical Analysis
vector<Token> lexical_analysis(const string &input) {
  vector<Token> tokens;
  int i = 0;
  while (i < input.length()) {
    char c = input[i];
    if (isspace(c)) {
      i++;
      continue;
    }
    if (c == '/' && i + 1 < input.length() && input[i + 1] == '/') {
      while (i < input.length() && input[i] != '\n')
        i++;
      continue;
    }
    if (c == '#') {
      while (i < input.length() && input[i] != '\n')
        i++;
      continue;
    }

    if (i + 5 <= input.length() && input.substr(i, 5) == "using") {
      while (i < input.length() && input[i] != ';')
        i++;
      if (i < input.length())
        i++;
      continue;
    }
    if (c == '"') {
      string val = "";
      i++; // open quote
      while (i < input.length() && input[i] != '"')
        val += input[i++];
      if (i < input.length())
        i++; // close quote
      tokens.push_back({STRING_LIT, val});
      continue;
    }
    if (c == '\'') {
      string val = "";
      i++; // open quote
      while (i < input.length() && input[i] != '\'')
        val += input[i++];
      if (i < input.length())
        i++; // close quote
      tokens.push_back({CHAR_LIT, val});
      continue;
    }
    if (c == '<' && i + 1 < input.length() && input[i + 1] == '<') {
      tokens.push_back({LSHIFT, "<<"});
      i += 2;
      continue;
    }
    if ((c == '+' || c == '-' || c == '*' || c == '/' || c == '%') &&
        i + 1 < input.length() && input[i + 1] == '=') {
      tokens.push_back({OP, string(1, c) + "="});
      i += 2;
      continue;
    }
    if (c == ':' && i + 1 < input.length() && input[i + 1] == ':') {
      tokens.push_back({OP, "::"});
      i += 2;
      continue;
    }
    if ((c == '+' || c == '-') && i + 1 < input.length() && input[i + 1] == c) {
      tokens.push_back({OP, string(1, c) + string(1, c)});
      i += 2;
      continue;
    }
    if ((c == '<' || c == '>' || c == '=') && i + 1 < input.length() &&
        input[i + 1] == '=') {
      tokens.push_back({OP, string(1, c) + "="});
      i += 2;
      continue;
    }
    if (c == '<' || c == '>') {
      tokens.push_back({OP, string(1, c)});
      i++;
      continue;
    }
    if (c == '|' && i + 1 < input.length() && input[i + 1] == '|') {
      tokens.push_back({OP, "||"});
      i += 2;
      continue;
    }

    if (isalpha(c)) {
      string val = "";
      while (i < input.length() && (isalnum(input[i]) || input[i] == '_')) {
        val += input[i++];
      }
      if (val == "int" || val == "float" || val == "return" || val == "void" ||
          val == "cout" || val == "endl" || val == "using" ||
          val == "namespace" || val == "std" || val == "char" || val == "if" ||
          val == "else" || val == "while" || val == "for" || val == "bool" ||
          val == "true" || val == "false") {
        tokens.push_back({KEYWORD, val});
      } else {
        tokens.push_back({ID, val});
      }
    } else if (isdigit(c)) {
      string val = "";
      while (i < input.length() && isdigit(input[i])) {
        val += input[i++];
      }
      tokens.push_back({CONST, val});
    } else if (c == '=') {
      tokens.push_back({ASSIGN, "="});
      i++;
    } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%') {
      tokens.push_back({OP, string(1, c)});
      i++;
    } else if (c == '(') {
      tokens.push_back({LPAREN, "("});
      i++;
    } else if (c == ')') {
      tokens.push_back({RPAREN, ")"});
      i++;
    } else if (c == ';') {
      tokens.push_back({SEMI, ";"});
      i++;
    } else if (c == '{') {
      tokens.push_back({LBRACE, "{"});
      i++;
    } else if (c == '}') {
      tokens.push_back({RBRACE, "}"});
      i++;
    } else if (c == ',') {
      tokens.push_back({COMMA, ","});
      i++;
    } else if (c == ':') {
      tokens.push_back({UNKNOWN, ":"});
      i++;
    } else if (c == '.') {
      tokens.push_back({UNKNOWN, "."});
      i++;
    } else {
      tokens.push_back({UNKNOWN, string(1, c)});
      i++;
    }
  }
  tokens.push_back({END, ""});
  return tokens;
}
