#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

bool hadError = false;

void report(int line, std::string where, std::string message) {
  std::cerr << "[line" << line << "] Error" << where << ": " << message
            << std::endl;
  hadError = true;
}

void error(int line, std::string message) { report(line, "", message); }

void run(std::string source) { std::cout << "run(): " << source << std::endl; }

void runPrompt() {
  std::string line;

  std::cout << "Welcome to the pionk REPL.\n";
  while (true) {
    std::cout << "> ";
    if (!std::getline(std::cin, line)) {
      break;
    }

    if (line == "exit")
      break;

    run(line);
    hadError = false;
  }
}

void runFile(std::string filename) {
  std::ifstream sourceFile(filename);
  std::ostringstream strStream;
  if (sourceFile.is_open()) {
    strStream << sourceFile.rdbuf();
    run(strStream.str());
    if (hadError)
      std::exit(65);
    return;
  }
  std::cout << "Could not open file: " << filename << std::endl;
  std::exit(65);
}

int main(int argc, char *argv[]) {
  if (argc > 2) {
    std::cout << "Usage: pionk [file]\n";
    return 64; //
  } else if (argc == 2) {
    runFile(argv[1]);
  } else {
    runPrompt();
  }
  return 0;
}
