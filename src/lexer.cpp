#include "lexer.hpp"
#include <cassert>

namespace scripta
{
    std::vector<std::unique_ptr<const token>> lexer::parse(std::istream &is)
    {
        std::vector<std::unique_ptr<const token>> tokens;
        while (is.good())
            switch (auto c = is.get())
            {
            case '{':
                if (match(is, '{')) // Variable start
                {
                    assert(current_state == TEXT);
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<text_token>(std::move(text)));
                        text.clear();
                    }
                    current_state = ID;
                }
                else if (match(is, '%')) // Block start
                {
                    assert(current_state == TEXT);
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<text_token>(std::move(text)));
                        text.clear();
                    }
                    current_state = ID;
                }
                else
                    text.push_back(c);
                break;
            case '}':
                if (match(is, '}')) // Variable end
                {
                    assert(current_state == ID);
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<id_token>(std::move(text)));
                        text.clear();
                    }
                    current_state = TEXT;
                }
                else
                    text.push_back(c);
                break;
            case 'e':
                if (current_state == ID)
                {
                    text.push_back(c);
                    if (match(is, 'n'))
                        text.push_back('n');
                    else
                        break;
                    if (match(is, 'd'))
                        text.push_back('d');
                    else
                        break;
                    if (match(is, 'f'))
                        text.push_back('f');
                    else
                        break;
                    if (match(is, 'o'))
                        text.push_back('o');
                    else
                        break;
                    if (match(is, 'r'))
                    {
                        tokens.push_back(std::make_unique<token>(ENDFOR));
                        text.clear();
                    }
                    else
                        text.push_back(c);
                }
                else
                    text.push_back(c);
                break;
            case 'f':
                if (current_state == ID)
                {
                    text.push_back(c);
                    if (match(is, 'o'))
                        text.push_back('o');
                    else
                        break;
                    if (match(is, 'r'))
                    {
                        tokens.push_back(std::make_unique<token>(FOR));
                        text.clear();
                    }
                    else
                        text.push_back(c);
                }
                else
                    text.push_back(c);
                break;
            case 'i':
                if (current_state == ID)
                {
                    if (match(is, 'n'))
                    {
                        tokens.push_back(std::make_unique<token>(IN));
                        text.clear();
                    }
                    else
                        text.push_back(c);
                }
                else
                    text.push_back(c);
                break;
            case '%':
                if (match(is, '}')) // Block end
                {
                    assert(current_state == ID);
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<id_token>(std::move(text)));
                        text.clear();
                    }
                    current_state = TEXT;
                }
                else
                    text.push_back(c);
                break;
            case '.':
                if (current_state == ID)
                {
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<id_token>(std::move(text)));
                        text.clear();
                    }
                    tokens.push_back(std::make_unique<token>(DOT));
                }
                else
                    text.push_back(c);
                break;
            case ',':
                if (current_state == ID)
                {
                    if (!text.empty())
                    {
                        tokens.push_back(std::make_unique<id_token>(std::move(text)));
                        text.clear();
                    }
                    tokens.push_back(std::make_unique<token>(COMMA));
                }
                else
                    text.push_back(c);
                break;
            case '\r':
            case '\n':
            case ' ':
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
            case EOF:
                if (!text.empty())
                {
                    tokens.push_back(std::make_unique<text_token>(std::move(text)));
                    text.clear();
                }
                tokens.push_back(std::make_unique<token>(EoF));
                break;
            default:
                text.push_back(c);
                break;
            }
        return tokens;
    }

    bool lexer::match(std::istream &is, char expected) noexcept
    {
        if (is.peek() == expected)
        {
            is.ignore();
            return true;
        }
        return false;
    }
} // namespace scripta
