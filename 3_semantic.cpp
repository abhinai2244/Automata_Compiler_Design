#include "global.h"

// Phase 3: Semantic Analysis
bool check_node(ASTNode *node, unordered_set<string> &table, bool &hasError) {
  if (!node)
    return true;

  if (node->type == N_PROGRAM) {
    check_node(node->left, table, hasError);
    check_node(node->right, table, hasError);
    return !hasError;
  }

  if (node->type == N_DECL) {
    string varName;
    if (node->value.substr(0, 5) == "DECL_")
      varName = node->value.substr(5);
    else if (node->value.substr(0, 6) == "PARAM_")
      varName = node->value.substr(6);
    else
      varName = node->value;
    table.insert(varName);
    return true;
  }

  if (node->type == N_FUNC_DECL) {
    if (node->value.substr(0, 5) == "FUNC_") {
      unordered_set<string> newScope = table;
      check_node(node->left, newScope, hasError);
      check_node(node->right, newScope, hasError);
      return !hasError;
    } else {
      check_node(node->left, table, hasError);
      check_node(node->right, table, hasError);
      return !hasError;
    }
  }

  if (node->type == N_FUNC_CALL) {
    check_node(node->left, table, hasError);
    check_node(node->right, table, hasError);
    return !hasError;
  }

  if (node->type == N_COUT) {
    check_node(node->left, table, hasError);
    check_node(node->right, table, hasError);
    return !hasError;
  }

  if (node->type == N_STR)
    return true;

  if (node->type == N_ASSIGN) {
    // LHS
    string varName = node->left ? node->left->value : "";
    if (node->value == "RETURN") {
      // It's a return statement, no LHS
    } else if (varName.find("::") == string::npos &&
               table.find(varName) == table.end()) {
      cerr << "Semantic Error: Undeclared variable '" << varName << "'" << endl;
      hasError = true;
    }
    // RHS
    check_node(node->right, table, hasError);
    return !hasError;
  }

  if (node->type == N_VAR) {
    if (table.find(node->value) == table.end()) {
      cerr << "Semantic Error: Undeclared variable '" << node->value << "'"
           << endl;
      hasError = true;
    }
    return !hasError;
  }

  if (node->type == N_SCOPE) {
    cout << "Scope Analysis: Resolved identifier '" << node->value << "'"
         << endl;
    return true;
  }

  if (node->type == N_DIV) {
    if (node->right && node->right->type == N_NUM &&
        node->right->value == "0") {
      cerr << "Semantic Error: Division by zero detected" << endl;
      hasError = true;
    }
  }

  check_node(node->left, table, hasError);
  check_node(node->right, table, hasError);
  return !hasError;
}

bool semantic_analysis(ASTNode *root) {
  if (!root)
    return false;

  unordered_set<string> symbolTable;
  bool hasError = false;
  return check_node(root, symbolTable, hasError);
}
