#include "scripta.hpp"
#include <cassert>

namespace scripta
{
    scripta::scripta(std::istream &is) : lex(), tokens(lex.parse(is)) {}

    std::string scripta::render(const json::json &ctx)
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

    std::string scripta::parse_expression(const json::json &ctx, json::json &vars)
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

    std::string scripta::parse_for_loop(const json::json &ctx, json::json &vars)
    {
        if (!match(FOR))
            throw std::runtime_error("Expected 'for'");
        if (!match(ID))
            throw std::runtime_error("Expected identifier after 'for'");
        std::string loop_var = static_cast<const id_token *>(tokens.at(pos - 1).get())->name;
        if (vars.contains(loop_var))
            throw std::runtime_error("Loop variable already defined: " + loop_var);
        if (match(COMMA))
        { // Key, Value pair
            if (!match(ID))
                throw std::runtime_error("Expected identifier after ','");
            std::string value_var = static_cast<const id_token *>(tokens.at(pos - 1).get())->name;
            if (vars.contains(value_var))
                throw std::runtime_error("Loop variable already defined: " + value_var);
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
            std::string result;
            std::size_t loop_index = 0;
            json::json loop{{"length", collection->as_object().size()}};
            auto obj = collection->as_object();
            for (auto it = obj.begin(); it != obj.end(); ++it)
            {
                loop_index++;
                loop["index"] = loop_index;
                loop["first"] = (loop_index == 1);
                loop["last"] = (loop_index == collection->as_object().size());
                vars["loop"] = loop;
                vars[loop_var] = it->first;
                vars[value_var] = it->second;
                std::size_t loop_start = pos;
                while (!match(ENDFOR))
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
                        throw std::runtime_error("Unexpected token in for loop body");
                    }
                if (std::next(it) != obj.end())
                    pos = loop_start; // Reset position to the start of the loop body for the next iteration
            }
            vars.erase(loop_var);
            vars.erase(value_var);
            vars.erase("loop");
            return result;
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
            std::string result;
            std::size_t loop_index = 0;
            json::json loop{{"length", collection->as_array().size()}};
            auto obj = collection->as_array();
            for (auto it = obj.begin(); it != obj.end(); ++it)
            {
                loop_index++;
                loop["index"] = loop_index;
                loop["first"] = (loop_index == 1);
                loop["last"] = (loop_index == collection->as_array().size());
                vars["loop"] = loop;
                vars[loop_var] = *it;
                std::size_t loop_start = pos;
                while (!match(ENDFOR))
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
                        throw std::runtime_error("Unexpected token in for loop body");
                    }
                if (std::next(it) != obj.end())
                    pos = loop_start; // Reset position to the start of the loop body for the next iteration
            }
            vars.erase(loop_var);
            vars.erase("loop");
            return result;
        }
    }

    bool scripta::match(const symbol &sym)
    {
        if (tokens.at(pos)->sym == sym)
        {
            pos++;
            return true;
        }
        return false;
    }
} // namespace scripta
