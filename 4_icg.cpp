#include "global.h"

class ICGGeneratorNormal {
  int tempCount = 1;
  vector<TAC> tacList;

  string newTemp() { return "t" + to_string(tempCount++); }

  string traverse(ASTNode *node) {
    if (!node)
      return "";
    if (node->type == N_VAR || node->type == N_NUM) {
      return node->value;
    }

    string leftStr = traverse(node->left);
    string rightStr = traverse(node->right);

    if (node->type == N_ASSIGN) {
      tacList.push_back({"=", rightStr, "", leftStr});
      return leftStr;
    } else {
      string opStr = node->value;
      string t = newTemp();
      tacList.push_back({opStr, leftStr, rightStr, t});
      return t;
    }
  }

public:
  vector<TAC> generate(ASTNode *root) {
    traverse(root);
    return tacList;
  }
};

class ICGGeneratorMinimized {
  int maxTemp = 0;
  vector<int> freeTemps;
  vector<TAC> tacList;

  string getTemp() {
    if (!freeTemps.empty()) {
      int t = freeTemps.back();
      freeTemps.pop_back();
      return "t" + to_string(t);
    }
    return "t" + to_string(++maxTemp);
  }

  void freeTemp(const string &t) {
    if (t.length() > 1 && t[0] == 't') {
      int num = stoi(t.substr(1));
      freeTemps.push_back(num);
    }
  }

  string traverse(ASTNode *node) {
    if (!node)
      return "";
    if (node->type == N_VAR || node->type == N_NUM) {
      return node->value;
    }

    string leftStr = traverse(node->left);
    string rightStr = traverse(node->right);

    if (node->type == N_ASSIGN) {
      tacList.push_back({"=", rightStr, "", leftStr});
      freeTemp(rightStr);
      return leftStr;
    } else {
      string opStr = node->value;
      string resultTemp;

      // Innovation: Minimize Temporaries by reusing operand temporaries
      if (leftStr.length() > 1 && leftStr[0] == 't') {
        resultTemp = leftStr;
        freeTemp(rightStr);
      } else if (rightStr.length() > 1 && rightStr[0] == 't') {
        resultTemp = rightStr;
        freeTemp(leftStr);
      } else {
        resultTemp = getTemp();
      }

      tacList.push_back({opStr, leftStr, rightStr, resultTemp});
      return resultTemp;
    }
  }

public:
  vector<TAC> generate(ASTNode *root) {
    traverse(root);
    return tacList;
  }
};

// Phase 4: Intermediate Code Generation
vector<TAC> generate_icg(ASTNode *root) {
  ICGGeneratorNormal gen;
  return gen.generate(root);
}

// Phase 4 (Bonus): Minimized Intermediate Code Generation
vector<TAC> generate_icg_minimized(ASTNode *root) {
  ICGGeneratorMinimized gen;
  return gen.generate(root);
}

void print_tac(const vector<TAC> &tac) {
  for (const auto &t : tac) {
    if (t.op == "=") {
      cout << t.result << " = " << t.arg1 << endl;
    } else {
      cout << t.result << " = " << t.arg1 << " " << t.op << " " << t.arg2
           << endl;
    }
    delay_ms(150);
  }
}
