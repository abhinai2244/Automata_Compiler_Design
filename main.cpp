#include "global.h"
#include <chrono>
#include <iostream>

using namespace std;
using namespace std::chrono;

void process_expression(const string &input) {
  cout << "========================================" << endl;
  cout << "INPUT: " << input << endl;
  cout << "========================================" << endl;

  // Phase 1: Lexical Analysis
  type_text("\n[1] LEXICAL OUTPUT:", 10);
  auto start1 = high_resolution_clock::now();
  vector<Token> tokens = lexical_analysis(input);
  auto end1 = high_resolution_clock::now();
  auto dur1 = duration_cast<microseconds>(end1 - start1).count();

  bool lexicalError = false;
  for (const auto &t : tokens) {
    if (t.type == UNKNOWN) {
      cerr << "Lexical Error: Invalid token '" << t.value << "'" << endl;
      lexicalError = true;
    } else if (t.type != END) {
      cout << "<";
      if (t.type == ID)
        cout << "ID";
      else if (t.type == CONST)
        cout << "CONST";
      else if (t.type == OP)
        cout << "OP";
      else if (t.type == ASSIGN)
        cout << "ASSIGN";
      else if (t.type == LPAREN)
        cout << "LPAREN";
      else if (t.type == RPAREN)
        cout << "RPAREN";
      cout << ", " << t.value << "> " << flush;
      delay_ms(150);
    }
  }
  cout << endl;

  if (lexicalError) {
    type_text("*** Compilation halted due to lexical error. ***\n");
    return;
  }

  // Phase 2: Syntax Analysis
  type_text("\n[2] SYNTAX TREE:", 10);
  auto start2 = high_resolution_clock::now();
  ASTNode *root = syntax_analysis(tokens);
  auto end2 = high_resolution_clock::now();
  auto dur2 = duration_cast<microseconds>(end2 - start2).count();

  if (!root) {
    type_text("*** Compilation halted due to syntax error. ***\n");
    return;
  }
  print_ast(root);

  // Phase 3: Semantic Analysis
  type_text("\n[3] SEMANTIC ANALYSIS:", 10);
  auto start3 = high_resolution_clock::now();
  bool sem_valid = semantic_analysis(root);
  auto end3 = high_resolution_clock::now();
  auto dur3 = duration_cast<microseconds>(end3 - start3).count();

  if (!sem_valid) {
    type_text("*** Compilation halted due to semantic error. ***\n");
    delete_ast(root);
    return;
  }
  type_text("Semantic analysis passed (Variables and Types verified).");
  delay_ms(400);

  // Phase 4: Intermediate Code Generation
  type_text("\n[4] TAC (Standard Normal):", 10);
  auto start4 = high_resolution_clock::now();
  vector<TAC> tac = generate_icg(root);
  auto end4 = high_resolution_clock::now();
  auto dur4 = duration_cast<microseconds>(end4 - start4).count();
  print_tac(tac);

  // Phase 4B: Innovation Twist (Minimized Temporaries)
  type_text("\n[4b] TAC (INNOVATION TWIST - Minimized Temps):", 10);
  auto start4b = high_resolution_clock::now();
  vector<TAC> tac_min = generate_icg_minimized(root);
  auto end4b = high_resolution_clock::now();
  auto dur4b = duration_cast<microseconds>(end4b - start4b).count();
  print_tac(tac_min);

  // Phase 5: Code Optimization
  type_text("\n[5] OPTIMIZED TAC (Based on Minimized TAC):", 10);
  delay_ms(500);
  auto start5 = high_resolution_clock::now();
  vector<TAC> opt_tac = optimize_icg(tac_min);
  auto end5 = high_resolution_clock::now();
  auto dur5 = duration_cast<microseconds>(end5 - start5).count();
  print_tac(opt_tac);

  // Phase 6: Target Code Generation
  type_text("\n[6] TARGET CODE (Assembly):", 10);
  auto start6 = high_resolution_clock::now();
  vector<string> assembly = generate_code(opt_tac);
  auto end6 = high_resolution_clock::now();
  auto dur6 = duration_cast<microseconds>(end6 - start6).count();

  for (const auto &inst : assembly) {
    cout << inst << endl;
    delay_ms(150);
  }

  // Print Execution Time
  cout << "\n========================================" << endl;
  cout << "      EXECUTION TIME SUMMARY (us)" << endl;
  cout << "========================================" << endl;
  cout << "1. Lexical Analysis   : " << dur1 << " us" << endl;
  cout << "2. Syntax Analysis    : " << dur2 << " us" << endl;
  cout << "3. Semantic Analysis  : " << dur3 << " us" << endl;
  cout << "4a. Standard TAC      : " << dur4 << " us" << endl;
  cout << "4b. Minimized TAC     : " << dur4b << " us" << endl;
  cout << "5. Code Optimization  : " << dur5 << " us" << endl;
  cout << "6. Target Code Gen    : " << dur6 << " us" << endl;
  cout << "----------------------------------------" << endl;
  cout << "TOTAL COMPILER TIME   : "
       << dur1 + dur2 + dur3 + dur4 + dur4b + dur5 + dur6 << " us" << endl;
  cout << "========================================\n" << endl;

  // Cleanup
  delete_ast(root);
  cout << "*** Compilation Successful! ***\n" << endl;
}

int main() {
  cout << "Compiler Phases Demonstration (C++)" << endl;
  cout << "===================================\n" << endl;

  cout << "Please select an option:" << endl;
  cout << "1. Run all predefined test cases" << endl;
  cout << "2. Enter your own custom expression" << endl;
  cout << "Choice (1 or 2): ";

  int choice;
  if (!(cin >> choice)) {
    cout << "Invalid input." << endl;
    return 1;
  }

  if (choice == 1) {
    vector<string> testCases = {
        "a = b + c * d - e",         // 1. Valid expression
        "a = b + * c d",             // 2. Syntax error
        "a = b + x",                 // 3. Undeclared variable 'x'
        "a = b + (c * d) - (e / f)", // 4. Complex nested expression
        "a = b + 5 * 2", // 5. Expression with constants (Constant folding)
        "a = b / 0",     // Bonus: Division by zero semantic check
        "a = b + c & d"  // Bonus: Lexical error (Invalid token)
    };

    for (int i = 0; i < testCases.size(); i++) {
      cout << "Test Case " << i + 1 << ":" << endl;
      process_expression(testCases[i]);
    }
  } else if (choice == 2) {
    cout << "\nEnter your expression (e.g., a = b + c * d):" << endl;
    cout << "> ";
    string input;
    cin.ignore(10000, '\n');
    getline(cin, input);
    process_expression(input);
  } else {
    cout << "Invalid choice. Exiting." << endl;
  }

  return 0;
}
