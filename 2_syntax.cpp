#include "global.h"

class Parser {
  vector<Token> tokens;
  int pos;

  Token current() {
    if (pos >= tokens.size())
      return {END, ""};
    return tokens[pos];
  }

  void advance() {
    if (pos < tokens.size())
      pos++;
  }

  Token peek() {
    if (pos + 1 >= tokens.size())
      return {END, ""};
    return tokens[pos + 1];
  }

  ASTNode *parse_function_call(Token idToken) {
    advance(); // consume '('
    ASTNode *funcCallNode = new ASTNode(N_FUNC_CALL, idToken.value);
    ASTNode *currParam = funcCallNode;
    while (current().type != RPAREN && current().type != END) {
      ASTNode *argExpr = parse_expression();
      currParam->left = argExpr;
      if (current().type == COMMA) {
        advance();
        currParam->right = new ASTNode(N_FUNC_CALL, "NEXT_PARAM");
        currParam = currParam->right;
      } else if (current().type != RPAREN) {
        throw runtime_error(
            "Syntax error: expected ',' or ')' in function call");
      }
    }
    if (current().type == RPAREN)
      advance();
    return funcCallNode;
  }

  ASTNode *parse_factor() {
    Token t = current();
    if (t.type == OP && (t.value == "++" || t.value == "--")) {
      string op = t.value;
      advance();
      ASTNode *factor = parse_factor();
      return new ASTNode(N_ASSIGN, "PRE_" + op, factor, nullptr);
    }
    if (t.type == OP && t.value == "::") {
      advance(); // consume ::
      Token idToken = current();
      if (idToken.type == ID) {
        advance();
        return new ASTNode(N_SCOPE, "GLOBAL::" + idToken.value);
      }
      throw runtime_error("Syntax error: expected identifier after '::'");
    }
    if (t.type == ID) {
      Token idToken = t;
      if (peek().type == OP && peek().value == "::") {
        advance(); // consume first ID
        advance(); // consume ::
        Token secondId = current();
        if (secondId.type == ID) {
          advance();
          return new ASTNode(N_SCOPE, idToken.value + "::" + secondId.value);
        }
        throw runtime_error("Syntax error: expected identifier after '::'");
      }
      advance();
      if (current().type == LPAREN) {
        return parse_function_call(idToken);
      }
      return new ASTNode(N_VAR, idToken.value);
    } else if (t.type == CONST) {
      advance();
      return new ASTNode(N_NUM, t.value);
    } else if (t.type == STRING_LIT) {
      advance();
      return new ASTNode(N_STR, "\"" + t.value + "\"");
    } else if (t.type == CHAR_LIT) {
      advance();
      return new ASTNode(N_CHAR, "'" + t.value + "'");
    } else if (t.type == KEYWORD && (t.value == "true" || t.value == "false")) {
      advance();
      return new ASTNode(N_NUM, t.value == "true" ? "1" : "0");
    } else if (t.type == LPAREN) {
      advance();
      ASTNode *node = parse_expression();
      if (current().type != RPAREN) {
        throw runtime_error("Syntax error: missing closing parenthesis");
      }
      advance();
      return node;
    }
    throw runtime_error(
        "Syntax error: expected identifier, constant or '(' but found '" +
        t.value + "'");
    return nullptr;
  }

  ASTNode *parse_term() {
    ASTNode *node = parse_factor();
    while (current().type == OP &&
           (current().value == "*" || current().value == "/")) {
      Token t = current();
      advance();
      ASTNode *right = parse_factor();
      NodeType type = (t.value == "*") ? N_MUL : N_DIV;
      node = new ASTNode(type, t.value, node, right);
    }
    return node;
  }

  ASTNode *parse_expression() {
    ASTNode *node = parse_term();
    while (current().type == OP &&
           (current().value == "+" || current().value == "-" ||
            current().value == "==" || current().value == "||" ||
            current().value == "<" || current().value == ">" ||
            current().value == "<=" || current().value == ">=" ||
            current().value == "%" || current().value == ">>" ||
            current().value == "<<")) {
      Token t = current();
      advance();
      ASTNode *right = parse_term();
      NodeType type = N_ADD;
      if (t.value == "-")
        type = N_SUB;
      else if (t.value == "%")
        type = N_DIV; // Map % to DIV for simplicity in representation
      node = new ASTNode(type, t.value, node, right);
    }
    return node;
  }

public:
  Parser(const vector<Token> &t) : tokens(t), pos(0) {}

  ASTNode *parse_statement() {
    Token t = current();

    while (t.type == RBRACE || t.type == SEMI) {
      advance();
      t = current();
    }
    if (t.type == END)
      return nullptr;

    if (t.type == LBRACE) {
      advance();
      ASTNode *blockStart = new ASTNode(N_PROGRAM, "BLOCK");
      ASTNode *curr = blockStart;
      while (current().type != RBRACE && current().type != END) {
        ASTNode *stmt = parse_statement();
        if (stmt) {
          curr->left = stmt;
          curr->right = new ASTNode(N_PROGRAM, "STMT");
          curr = curr->right;
        }
      }
      if (current().type == RBRACE)
        advance();
      return blockStart;
    }

    if (t.type == KEYWORD && t.value == "if") {
      advance();
      if (current().type == LPAREN)
        advance();
      ASTNode *cond = parse_expression();
      if (current().type == RPAREN)
        advance();

      ASTNode *ifBody = parse_statement();
      ASTNode *ifNode = new ASTNode(N_IF, "IF", cond, ifBody);

      if (current().type == KEYWORD && current().value == "else") {
        advance();
        ASTNode *elseBody = parse_statement();
        ASTNode *elseWrap = new ASTNode(N_IF, "ELSE", nullptr, elseBody);

        // Find end of ifBody children to attach else cleanly
        ASTNode *attach = ifNode;
        while (attach->right)
          attach = attach->right;
        attach->right = elseWrap;
      }
      return ifNode;
    }

    if (t.type == KEYWORD && t.value == "while") {
      advance();
      if (current().type == LPAREN)
        advance();
      ASTNode *cond = parse_expression();
      if (current().type == RPAREN)
        advance();
      ASTNode *body = parse_statement();
      return new ASTNode(N_IF, "WHILE", cond, body);
    }

    if (t.type == KEYWORD && t.value == "for") {
      advance();
      if (current().type == LPAREN)
        advance();
      ASTNode *init = parse_statement();
      ASTNode *cond = parse_expression();
      if (current().type == SEMI)
        advance();
      ASTNode *inc = parse_expression();
      if (current().type == RPAREN)
        advance();
      ASTNode *body = parse_statement();
      ASTNode *forNode = new ASTNode(N_PROGRAM, "FOR");
      forNode->left = init;
      ASTNode *forCond = new ASTNode(N_PROGRAM, "FOR_COND", cond);
      ASTNode *forStep = new ASTNode(N_PROGRAM, "FOR_STEP", inc, body);
      forCond->right = forStep;
      forNode->right = forCond;
      return forNode;
    }

    if (t.type == KEYWORD &&
        (t.value == "int" || t.value == "float" || t.value == "void" ||
         t.value == "char" || t.value == "bool")) {
      advance();
      ASTNode *header = new ASTNode(N_PROGRAM, "DECL_LIST");
      ASTNode *curr = header;

      while (true) {
        Token idToken = current();
        advance();

        if (current().type == LPAREN) {
          // Function declaration handling
          advance();
          ASTNode *funcDecl =
              new ASTNode(N_FUNC_DECL, "PARAMS_" + idToken.value);
          ASTNode *currP = funcDecl;
          while (current().type != RPAREN && current().type != END) {
            if (current().type == KEYWORD &&
                (current().value == "int" || current().value == "float" ||
                 current().value == "char" || current().value == "bool")) {
              advance();
              if (current().type == ID) {
                currP->left = new ASTNode(N_DECL, "PARAM_" + current().value);
                advance();
              }
              if (current().type == COMMA) {
                advance();
                currP->right = new ASTNode(N_FUNC_DECL, "NEXT");
                currP = currP->right;
              }
            } else
              advance();
          }
          if (current().type == RPAREN)
            advance();
          if (current().type == LBRACE) {
            ASTNode *body = parse_statement();
            ASTNode *wrap = new ASTNode(N_FUNC_DECL, "FUNC_" + idToken.value,
                                        funcDecl, body);
            return wrap;
          }
        }

        // Variable declaration
        ASTNode *decl = new ASTNode(N_DECL, "DECL_" + idToken.value);
        curr->left = decl;

        if (current().type == ASSIGN) {
          advance();
          ASTNode *expr = parse_expression();
          ASTNode *assign = new ASTNode(
              N_ASSIGN, "=", new ASTNode(N_VAR, idToken.value), expr);
          curr->right = new ASTNode(N_PROGRAM, "STMT", assign);
          curr = curr->right;
        }

        if (current().type == COMMA) {
          advance();
          curr->right = new ASTNode(N_PROGRAM, "DECL_LIST");
          curr = curr->right;
        } else
          break;
      }
      if (current().type == SEMI)
        advance();
      return header;
    } else if (t.type == KEYWORD && t.value == "cout") {
      advance();
      ASTNode *coutStart = new ASTNode(N_COUT, "COUT");
      ASTNode *curr = coutStart;

      while (current().type == LSHIFT) {
        advance();
        if (current().type == KEYWORD && current().value == "endl") {
          curr->left = new ASTNode(N_STR, "endl");
          advance();
        } else if (current().type == STRING_LIT) {
          curr->left = new ASTNode(N_STR, "\"" + current().value + "\"");
          advance();
        } else {
          curr->left = parse_expression();
        }

        if (current().type == LSHIFT) {
          curr->right = new ASTNode(N_COUT, "COUT");
          curr = curr->right;
        }
      }
      if (current().type == SEMI) {
        advance();
      } else if (current().type != END && current().type != RBRACE) {
        throw runtime_error("Syntax error: missing ';'");
      }
      return coutStart;
    } else if (t.type == ID) {
      Token idToken = t;
      advance();
      if (current().type == LPAREN) {
        ASTNode *call = parse_function_call(idToken);
        if (current().type == SEMI)
          advance();
        return call;
      }
      if (current().type == ASSIGN ||
          (current().type == OP &&
           (current().value == "+=" || current().value == "-=" ||
            current().value == "*=" || current().value == "/=" ||
            current().value == "%="))) {
        string opStr = current().value;
        advance();
        ASTNode *expr = parse_expression();
        if (current().type == SEMI)
          advance();
        return new ASTNode(N_ASSIGN, opStr, new ASTNode(N_VAR, idToken.value),
                           expr);
      }
      if (current().type == OP &&
          (current().value == "++" || current().value == "--")) {
        string opStr = current().value;
        advance();
        if (current().type == SEMI)
          advance();
        return new ASTNode(N_ASSIGN, opStr + "_POST",
                           new ASTNode(N_VAR, idToken.value), nullptr);
      }
      throw runtime_error("Syntax error: expected '=' or '(' after identifier");
    } else if (t.type == KEYWORD && t.value == "return") {
      advance();
      ASTNode *expr = parse_expression();

      if (current().type == SEMI) {
        advance();
      } else if (current().type != END && current().type != RBRACE) {
        throw runtime_error("Syntax error: missing ';'");
      }

      // Using N_ASSIGN with "RETURN" as a clever hack for the AST without
      // adding a new node type
      return new ASTNode(N_ASSIGN, "RETURN", nullptr, expr);
    }

    throw runtime_error("Syntax error: unexpected token '" + t.value + "'");
    return nullptr;
  }

  ASTNode *parse_program() {
    ASTNode *first = new ASTNode(N_PROGRAM, "PROGRAM");
    ASTNode *curr = first;

    while (current().type != END) {
      ASTNode *stmt = parse_statement();
      if (!stmt)
        continue;

      curr->left = stmt;

      // Peek ahead to see if we need another link
      bool hasMore = false;
      int tempPos = pos;
      while (tempPos < tokens.size()) {
        if (tokens[tempPos].type != LBRACE && tokens[tempPos].type != RBRACE &&
            tokens[tempPos].type != END) {
          hasMore = true;
          break;
        }
        tempPos++;
      }

      if (hasMore && current().type != END) {
        curr->right = new ASTNode(N_PROGRAM, "STMT");
        curr = curr->right;
      } else {
        break;
      }
    }
    return first;
  }

  ASTNode *parse() {
    try {
      if (current().type == END)
        return nullptr;
      return parse_program();
    } catch (const exception &e) {
      cerr << e.what() << endl;
      return nullptr;
    }
  }
};

// Phase 2: Syntax Analysis
ASTNode *syntax_analysis(const vector<Token> &tokens) {
  Parser parser(tokens);
  return parser.parse();
}

#include <cmath>
#include <deque>

int get_depth(ASTNode *node) {
  if (!node)
    return 0;
  return 1 + max(get_depth(node->left), get_depth(node->right));
}

void print_ast(ASTNode *root) {
  if (!root)
    return;
  int treeHeight = get_depth(root);
  int space = (1 << treeHeight) * 2;

  deque<ASTNode *> Q;
  Q.push_back(root);

  for (int i = 1; i <= treeHeight; i++) {
    int currentNodes = (1 << (i - 1));
    int frontSpace = space / 2;
    int betweenSpace = space;

    // --- PRINT NODES ---
    for (int j = 0; j < currentNodes; j++) {
      ASTNode *curr = Q.front();
      Q.pop_front();

      int spacing = (j == 0) ? frontSpace : betweenSpace;
      for (int k = 0; k < spacing - 1; k++)
        cout << " ";

      if (curr) {
        cout << curr->value;
        Q.push_back(curr->left);
        Q.push_back(curr->right);
      } else {
        cout << " ";
        Q.push_back(nullptr);
        Q.push_back(nullptr);
      }
    }
    cout << endl;

    // --- PRINT BRANCHES ---
    if (i < treeHeight) {
      for (int j = 0; j < currentNodes; j++) {
        int leftSpacing =
            (j == 0) ? (frontSpace - space / 8) : (betweenSpace - space / 4);

        for (int k = 0; k < leftSpacing - 1; k++)
          cout << " ";
        ASTNode *leftChild = Q[j * 2];
        cout << (leftChild ? "/" : " ");

        int rightSpacing = space / 4;
        for (int k = 0; k < rightSpacing - 1; k++)
          cout << " ";
        ASTNode *rightChild = Q[j * 2 + 1];
        cout << (rightChild ? "\\" : " ");
      }
      cout << endl;
    }

    space /= 2;
  }
}

void print_ast_json(ASTNode *root) {
  if (!root) {
    cout << "null";
    return;
  }
  cout << "{\"name\":\"";
  for (char c : root->value) {
    if (c == '"')
      cout << "\\\"";
    else if (c == '\\')
      cout << "\\\\";
    else if (c == '\n')
      cout << "\\n";
    else
      cout << c;
  }
  cout << "\",\"left\":";
  print_ast_json(root->left);
  cout << ",\"right\":";
  print_ast_json(root->right);
  cout << "}";
}

void delete_ast(ASTNode *root) {
  if (!root)
    return;
  delete_ast(root->left);
  delete_ast(root->right);
  delete root;
}
