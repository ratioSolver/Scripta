#include "lexer.hpp"
#include <cassert>

namespace scripta
{
    std::vector<std::unique_ptr<token>> lexer::parse(std::istream &is)
    {
        std::vector<std::unique_ptr<token>> tokens;
        while (is.good())
            switch (auto c = is.get())
            {
            case '{':
                switch (is.peek())
                {
                case '{': // Variable start
                    is.get();
                    assert(current_state == TEXT);
                    tokens.push_back(std::make_unique<text_token>(std::move(text)));
                    text.clear();
                    current_state = ID;
                    break;
                case '%': // Block start
                    is.get();
                    assert(current_state == TEXT);
                    tokens.push_back(std::make_unique<text_token>(std::move(text)));
                    text.clear();
                    current_state = ID;
                    break;
                default:
                    text.push_back(c);
                    break;
                }
                break;
            case '}':
                switch (is.peek())
                {
                case '}': // Variable end
                    is.get();
                    assert(current_state == ID);
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<id_token>(std::move(text)));
                        text.clear();
                    }
                    current_state = TEXT;
                    break;
                default:
                    text.push_back(c);
                    break;
                }
                break;
            case '%':
                switch (is.peek())
                {
                case '}': // Block end
                    is.get();
                    assert(current_state == ID);
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<id_token>(std::move(text)));
                        text.clear();
                    }
                    current_state = TEXT;
                    break;
                default:
                    text.push_back(c);
                    break;
                }
                break;
            case ' ':
            case '\n':
            case '\t':
                if (current_state == ID)
                {
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<id_token>(std::move(text)));
                        text.clear();
                    }
                }
                else
                    text.push_back(c);
                break;
            case '.':
                if (current_state == ID)
                {
                    tokens.push_back(std::make_unique<id_token>(std::move(text)));
                    text.clear();
                    tokens.push_back(std::make_unique<token>(DOT));
                }
                else
                    text.push_back(c);
                break;
            default:
                text.push_back(c);
                break;
            }
        assert(current_state == TEXT);
        if (!text.empty())
            tokens.push_back(std::make_unique<text_token>(std::move(text)));
        text.clear();
        return tokens;
    }
} // namespace scripta
