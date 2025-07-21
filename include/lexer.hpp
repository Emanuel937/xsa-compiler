#ifndef  LEXER_HPP
#define  LEXER_HPP
#include <string>
#include <string>
#include <unordered_set>
#include <vector>


enum TokenType {
    KEYWORD,
    IDENTIFIER,
    LITERAL,
    OPERATOR,
    COMMENT,
    UNKNOWN,
    SYMBOL
};

struct Token {
    TokenType token{};
    std::string value{};
};

struct Literal {
    bool status{};
    std::string name{};
};

class ManagerToken {


    public:
        Literal checkLiteralType(const std::string &word);

        bool isIdentifier(const std::string &word);
        
        bool isKeyword(const std::string &word);

        bool isSymbol(const std::string &word);

        bool isOperator(const std::string &word);

        Token tokenValue(const std::string &word);


        std::string typeTokenToString(TokenType type);

        std::vector<std::string> splitTokens(const std::string &line);


    private:
        const static std::unordered_set<std::string> keywords;
        const static std::unordered_set<std::string> symbols;
        const static std::unordered_set<std::string> operatorToken;

};

#endif 
