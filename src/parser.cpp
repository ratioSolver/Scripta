#include "parser.hpp"

namespace scripta
{
    parser::parser(std::istream &is) : lex(), tokens(lex.parse(is)) {}

    std::string parser::render(const json::json &ctx)
    {
        std::string result;
        while (!match(EoF))
            switch (tokens.at(pos)->sym)
            {
            case TEXT:
                result += static_cast<const text_token *>(tokens.at(pos).get())->text;
                pos++;
                break;
            case ID:
            {
                json::json &current = const_cast<json::json &>(ctx[static_cast<const id_token *>(tokens.at(pos).get())->name]);
                pos++;
                while (match(DOT))
                {
                    if (!match(ID))
                        throw std::runtime_error("Expected identifier after '.'");
                    current = current[static_cast<const id_token *>(tokens.at(pos - 1).get())->name];
                }
                result += current.get<std::string>();
                break;
            }
            default:
                throw std::runtime_error("Unexpected token");
            }
        return result;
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
