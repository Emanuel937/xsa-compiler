#ifndef PARSER_HPP
#define PARSER_HPP
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <stdexcept>
#include "lexer.hpp"        // For Token and TokenType
#include "astnode.hpp"      // For ASTNode, VariableDefinition

// The Parser class converts a list of tokens into an abstract syntax tree (AST)
class Parser {
public:
    // Constructor: takes a reference to the token list
    Parser(const std::vector<Token>& tokens) 
        : tokens(tokens), position(0) {}

    // Parses a variable definition like: let x = 42;
    std::unique_ptr<VariableDefinition> parseVariableDefinition();

    // Checks if we have reached the end of the token stream
    bool isAtEnd() const;

private:
    const std::vector<Token>& tokens;  // Token stream to be parsed
    size_t position;                   // Current position in the token stream

    // Returns the current token without advancing
    const Token& peek();

    // Consumes the next token if it matches the expected type and value
    // Otherwise throws a runtime error
    const Token& consume(TokenType type, const std::string& value = "");

    // Checks and consumes the next token if it matches
    bool match(TokenType type, const std::string& value = "");
};

#endif // PARSER_HPP
