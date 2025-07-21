#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>

#include "../include/lexer.hpp"
#include "../include/parser.hpp"
#include "../include/astnode.hpp"

int main() {

    ManagerToken lexer;
    std::ifstream file("../../src/index.abi");   // check if the file exist 
    std::string line                             // line of file
    std::vector<Token> allTokens;     

    // stocker token { tokentype, value} => {keyword, const}
    // token structur is define into parser file 

    try {
        if (!file.is_open()) {
            throw std::runtime_error("File could not be opened.");
        }

        // Étape 1 : Lecture ligne par ligne et création des tokens
        while (std::getline(file, line)) {
            std::cout << line << std::endl;

            std::vector<std::string> words = lexer.splitTokens(line);

            for (const std::string& word : words) {
                Token token = lexer.tokenValue(word);
                allTokens.push_back(token);
                std::cout << "value is: "<<token.value << " -> " << lexer.typeTokenToString(token.token) << std::endl;
            }
        }

        file.close();
        

        //run parser 
        Parser parser(allTokens);

      while (!parser.isAtEnd()) {
            std::unique_ptr<VariableDefinition> var = parser.parseVariableDefinition();

            std::cout << "Variable définie : " << var->type << " " << var->identifier;
            if (var->value.has_value()) {
                std::cout << " = " << var->value.value();
            }
            std::cout << std::endl;
        }


    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
    }

    return 0;
}
