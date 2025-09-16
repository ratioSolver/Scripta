#include "parser.hpp"

namespace scripta
{
    parser::parser(std::istream &is) : lex(), tokens(lex.parse(is)) {}

    std::string parser::render(const json::json &ctx)
    {
        std::string result;
        json::json vars;
        while (!match(EoF))
            switch (tokens.at(pos)->sym)
            {
            case TEXT:
                result += static_cast<const text_token *>(tokens.at(pos).get())->text;
                pos++;
                break;
            case ID:
                result += parse_expression(ctx, vars);
                break;
            case FOR:
                result += parse_for_loop(ctx, vars);
                break;
            default:
                throw std::runtime_error("Unexpected token");
            }
        return result;
    }

    std::string parser::parse_expression(const json::json &ctx, json::json &vars)
    {
        std::string result;
        std::string id = static_cast<const id_token *>(tokens.at(pos).get())->name;
        const json::json *current = nullptr;
        if (vars.contains(id))
            current = &vars[id];
        else if (ctx.contains(id))
            current = &ctx[id];
        else
            throw std::runtime_error("Undefined variable: " + id);
        pos++;
        while (match(DOT))
        {
            if (!match(ID))
                throw std::runtime_error("Expected identifier after '.'");
            id = static_cast<const id_token *>(tokens.at(pos - 1).get())->name;
            if (current->is_object() && current->contains(id))
                current = &(*current)[id];
            else
                throw std::runtime_error("Undefined property: " + id);
        }
        if (current->is_string())
            result = current->get<std::string>();
        else if (current->is_number())
            result = std::to_string(current->get<int64_t>());
        else if (current->is_boolean())
            result = current->get<bool>() ? "true" : "false";
        else
            throw std::runtime_error("Unsupported variable type for rendering");
        return result;
    }

    std::string parser::parse_for_loop(const json::json &ctx, json::json &vars)
    {
        if (!match(FOR))
            throw std::runtime_error("Expected 'for'");
        if (!match(ID))
            throw std::runtime_error("Expected identifier after 'for'");
        std::string loop_var = static_cast<const id_token *>(tokens.at(pos - 1).get())->name;
        if (match(COMMA))
        { // Key, Value pair
            if (!match(ID))
                throw std::runtime_error("Expected identifier after ','");
            std::string value_var = static_cast<const id_token *>(tokens.at(pos - 1).get())->name;
            if (!match(IN))
                throw std::runtime_error("Expected 'in'");
            if (!match(ID))
                throw std::runtime_error("Expected identifier after 'in'");
            std::string collection_id = static_cast<const id_token *>(tokens.at(pos - 1).get())->name;
            const json::json *collection = nullptr;
            if (vars.contains(collection_id))
                collection = &vars[collection_id];
            else if (ctx.contains(collection_id))
                collection = &ctx[collection_id];
            else
                throw std::runtime_error("Undefined variable: " + collection_id);
            if (!collection->is_object())
                throw std::runtime_error("Expected object for key-value iteration");
        }
        else
        { // Single value iteration
            if (!match(IN))
                throw std::runtime_error("Expected 'in'");
            if (!match(ID))
                throw std::runtime_error("Expected identifier after 'in'");
            std::string collection_id = static_cast<const id_token *>(tokens.at(pos - 1).get())->name;
            const json::json *collection = nullptr;
            if (vars.contains(collection_id))
                collection = &vars[collection_id];
            else if (ctx.contains(collection_id))
                collection = &ctx[collection_id];
            else
                throw std::runtime_error("Undefined variable: " + collection_id);
            if (!collection->is_array())
                throw std::runtime_error("Expected array for iteration");
        }
    }

    bool parser::match(const symbol &sym)
    {
        if (tokens.at(pos)->sym == sym)
        {
            pos++;
            return true;
        }
        return false;
    }
} // namespace scripta
