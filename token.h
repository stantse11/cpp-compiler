#ifndef TOKEN_H
#define TOKEN_H

#include <variant>
#include <string>

using Literal = std::variant<std::monostate, double, std::string, bool>;

class Token {
  public:
    enum Type {
      // Single-character tokens.
      LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
      COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR,

      // One or two character tokens.
      BANG, BANG_EQUAL,
      EQUAL, EQUAL_EQUAL,
      GREATER, GREATER_EQUAL,
      LESS, LESS_EQUAL,

      // Literals.
      IDENTIFIER, STRING, NUMBER,

      // Keywords.
      AND, CLASS, ELSE, FALSE, FUN, FOR, IF, NIL, OR,
      PRINT, RETURN, SUPER, THIS, TRUE, VAR, WHILE,

      EOF_TOKEN
    };

    Type type;
    std::string lexeme;
    Literal literal;
    int line;
    Token(Type type, std::string lexeme, Literal literal, int line) :
      type(type), lexeme(std::move(lexeme)), literal(std::move(literal)), line(line) {}


};


#endif
