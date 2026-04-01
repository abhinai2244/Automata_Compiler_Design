#include "global.h"

// Check if string represents an integer
bool isNumber(const string &s) {
  if (s.empty())
    return false;
  // Allow negative numbers
  int start = 0;
  if (s[0] == '-')
    start = 1;
  for (int i = start; i < s.length(); i++) {
    if (!isdigit(s[i]))
      return false;
  }
  return true;
}

// Phase 5: Code Optimization
vector<TAC> optimize_icg(const vector<TAC> &tacs) {
  vector<TAC> opt1;
  unordered_map<string, string> constVals;

  // Step 1: Constant folding and propagation
  for (const auto &tac : tacs) {
    string arg1 = tac.arg1;
    string arg2 = tac.arg2;

    if (constVals.count(arg1))
      arg1 = constVals[arg1];
    if (constVals.count(arg2))
      arg2 = constVals[arg2];

    if (tac.op == "=") {
      if (isNumber(arg1)) {
        constVals[tac.result] = arg1; // variable takes constant value
      } else {
        constVals.erase(tac.result);
      }
      opt1.push_back({"=", arg1, "", tac.result});
    } else {
      // Constant folding
      if (isNumber(arg1) && isNumber(arg2)) {
        int val1 = stoi(arg1);
        int val2 = stoi(arg2);
        int res = 0;

        if (tac.op == "+")
          res = val1 + val2;
        else if (tac.op == "-")
          res = val1 - val2;
        else if (tac.op == "*")
          res = val1 * val2;
        else if (tac.op == "/")
          res = (val2 != 0) ? (val1 / val2) : 0;

        string resStr = to_string(res);
        constVals[tac.result] = resStr;
        opt1.push_back({"=", resStr, "", tac.result});
      } else {
        // Algebraic simplification
        if (tac.op == "+" && arg2 == "0") {
          opt1.push_back({"=", arg1, "", tac.result});
        } else if (tac.op == "*" && arg2 == "1") {
          opt1.push_back({"=", arg1, "", tac.result});
        } else if (tac.op == "*" && arg2 == "0") {
          opt1.push_back({"=", "0", "", tac.result});
          constVals[tac.result] = "0";
        } else {
          constVals.erase(tac.result);
          opt1.push_back({tac.op, arg1, arg2, tac.result});
        }
      }
    }
  }

  // Step 2: Dead Code Elimination
  vector<TAC> opt2;
  unordered_set<string> usedVars;

  // Find used variables working backwards
  for (int i = opt1.size() - 1; i >= 0; i--) {
    bool resultUsed = false;

    // Output variable of expression is always used (e.g., 'a' in a = ...)
    // Temporaries start with 't'. Variables that do not start with 't' are
    // used.
    if (opt1[i].result.length() == 1 ||
        (isalpha(opt1[i].result[0]) && opt1[i].result[0] != 't')) {
      resultUsed = true;
    } else if (usedVars.find(opt1[i].result) != usedVars.end()) {
      resultUsed = true;
    }

    if (resultUsed) {
      if (!isNumber(opt1[i].arg1) && !opt1[i].arg1.empty())
        usedVars.insert(opt1[i].arg1);
      if (!isNumber(opt1[i].arg2) && !opt1[i].arg2.empty())
        usedVars.insert(opt1[i].arg2);
    }
  }

  for (const auto &tac : opt1) {
    if (tac.result.length() == 1 ||
        (isalpha(tac.result[0]) && tac.result[0] != 't') ||
        usedVars.find(tac.result) != usedVars.end()) {
      opt2.push_back(tac);
    }
  }

  return opt2;
}
