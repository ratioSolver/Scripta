#include "lexer.hpp"

namespace scripta
{
    std::vector<std::unique_ptr<token>> lexer::parse(std::istream &is)
    {
        std::vector<std::unique_ptr<token>> tokens;
        while (is.good())
        {
        }
        return tokens;
    }
} // namespace scripta
