#include "../../include/lexer.hpp"
#include <regex>
#include <string>
#include <unordered_set>
#include <vector>


const std::unordered_set<std::string> ManagerToken::keywords {

    "let", "print", "for", "while","var"
};

const std::unordered_set<std::string>ManagerToken::symbols{
    ",", ";", "(", ")", "{", "}"
};



const std::unordered_set<std::string> ManagerToken::operatorToken{
    "+", "-", "%", "/", "=", "*"
};



std::vector<std::string> ManagerToken::splitTokens(const std::string &line) {
    std::string symbols = ";=+*/-(){}";  
    std::vector<std::string> tokens;
    std::string current;
    bool inQuotes = false;
    char quoteChar = '\0'; // Soit ' ou "

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];

        // Début ou fin de chaîne entre guillemets
        if ((c == '"' || c == '\'') && !inQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            inQuotes = true;
            quoteChar = c;
            current += c;
        }
        else if (c == quoteChar && inQuotes) {
            current += c;
            tokens.push_back(current);
            current.clear();
            inQuotes = false;
            quoteChar = '\0';
        }
        else if (inQuotes) {
            current += c;
        }
        else if (std::isspace(c)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        }
        else if (symbols.find(c) != std::string::npos) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            tokens.push_back(std::string(1, c));
        }
        else {
            current += c;
        }
    } 

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}

 
Literal ManagerToken::checkLiteralType(const std::string &word) {

    static const std::regex literalAlphaRegex(R"(^(['"])[a-zA-Z ]+\1$)");     // check if the literal is an strin , string start with quote or double quoite  
    static const std::regex literalDigitRegex(R"(^\d+$)");

    if (std::regex_match(word, literalAlphaRegex)) return {true, "alpha"};
    if (std::regex_match(word, literalDigitRegex)) return {true, "digit"};

    return {false, "unknown"};
}



bool ManagerToken::isSymbol(const std::string &word){
    
    if(symbols.find(word) != symbols.end()) return true;

    return false;
}

bool ManagerToken::isIdentifier(const std::string &word) {

        static const std::regex identifierRegex(R"(^[a-zA-Z]+$)");
        return std::regex_match(word, identifierRegex);
    }


bool ManagerToken::isKeyword(const std::string &word){

        if(keywords.find(word) != keywords.end()){
            return true;
        }

        return false;
    }

bool ManagerToken::isOperator(const std::string &word){

    if(operatorToken.find(word) != operatorToken.end()) return true;

    return false;

}


Token ManagerToken::tokenValue(const std::string &word) {

    using enum TokenType;

    if(checkLiteralType(word).status)    return {LITERAL, word};
    if(isOperator(word))                 return {OPERATOR, word};
    if(isKeyword(word))                  return  {KEYWORD, word};
    if(isIdentifier(word))               return {IDENTIFIER, word};
    if(isSymbol(word))                   return  {SYMBOL, word};


    return {UNKNOWN, word};
}


std::string ManagerToken::typeTokenToString(TokenType type) {
    switch (type) {
        case OPERATOR    : return "operator";
        case IDENTIFIER  : return "identifier";
        case KEYWORD     : return "keyword";
        case LITERAL     : return "literal";
        case COMMENT     : return "comment";
        case SYMBOL      : return "symbol";
        case UNKNOWN     : return "unknown";
    }
    return "unknown";
}
