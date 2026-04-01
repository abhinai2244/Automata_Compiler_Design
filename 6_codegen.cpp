#include "global.h"

// Phase 6: Code Generation
vector<string> generate_code(const vector<TAC> &tacs) {
  vector<string> assemblyCode;
  for (const auto &tac : tacs) {
    if (tac.op == "=") {
      assemblyCode.push_back("MOV " + tac.result + ", " + tac.arg1);
    } else {
      string opName;
      if (tac.op == "+")
        opName = "ADD";
      else if (tac.op == "-")
        opName = "SUB";
      else if (tac.op == "*")
        opName = "MUL";
      else if (tac.op == "/")
        opName = "DIV";

      assemblyCode.push_back("MOV R1, " + tac.arg1);
      assemblyCode.push_back(opName + " R1, " + tac.arg2);
      assemblyCode.push_back("MOV " + tac.result + ", R1");
    }
  }
  return assemblyCode;
}
