#include "../../include/parser.hpp"
#include "../../include/astnode.hpp"


 
const Token& Parser::peek() {

    // return example {var, keywork}
    // get the element on the vector using position 
    // to begin get the first element 

    if (position >= tokens.size()) throw std::runtime_error("There no more token , it is the end");
    return tokens[position];
}


bool Parser::isAtEnd() const {

    //tokens is a vector that holder data that return token 
    // token returned is a struct {VALUE, TOKENTPYE} = {"var", "KEYWORK"};
    // position = 0;
    // it return false to begin with

    return position >= tokens.size();
}


const Token& Parser::consume(TokenType type, const std::string& value) {

    // this allow to check  if the token type is valided 
    
    const Token& tok = peek();  // {token(keyworkd), value(var)}
    if (tok.token != type || (!value.empty() && tok.value != value)) {
        throw std::runtime_error("Token inattendu: " + tok.value);
    }
    ++position;
    return tok;  
}



bool Parser::match(TokenType type, const std::string& value) {

    if (position >= tokens.size()) return false;
    
    const Token& tok = tokens[position];
    if (tok.token == type && (value.empty() || tok.value == value)) {
        ++position;
        return true;
    }
    return false;
}


std::unique_ptr<VariableDefinition> Parser::parseVariableDefinition() {
    Token keyword = consume(TokenType::KEYWORD);

    if (keyword.value != "let" && keyword.value != "var" && keyword.value != "const" && keyword.value != "define") {
        throw std::runtime_error("Mot-clé de déclaration attendu");
    }

    Token ident = consume(TokenType::IDENTIFIER);

    std::optional<std::string> value;
    if (match(TokenType::OPERATOR, "=")) {
        Token val = consume(TokenType::LITERAL);
        value = val.value;
    }

    consume(TokenType::SYMBOL, ";");

    return std::make_unique<VariableDefinition>(keyword.value, ident.value, value);
}

