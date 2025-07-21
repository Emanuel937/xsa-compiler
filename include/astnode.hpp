#ifndef ASTNODE_HPP 
#define ASTNODE_HPP 

#include <optional>
#include <string>

#include <optional>
#include <string>

struct VariableDefinition {
    std::string type;                  // "let", "var", "const", "define"
    std::string identifier;            // Nom de la variable
    std::optional<std::string> value; // Valeur optionnelle

    VariableDefinition(std::string t, std::string id, std::optional<std::string> val = std::nullopt)
        : type(std::move(t)), identifier(std::move(id)), value(std::move(val)) {}
};

#endif

