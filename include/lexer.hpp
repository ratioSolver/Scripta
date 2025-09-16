#pragma once
#include <string>
#include <vector>
#include <memory>
#include <istream>

namespace scripta
{
  enum symbol
  {
    TEXT,        // Plain text
    VAR_START,   // {{
    VAR_END,     // }}
    BLOCK_START, // {%
    BLOCK_END,   // %}
    NAME,        // Identifier
    DOT,         // .
  };

  class token
  {
  public:
    token(symbol sym) noexcept : sym(sym) {}
    virtual ~token() = default;

    const symbol sym;
  };

  class text_token : public token
  {
  public:
    text_token(std::string &&text) noexcept : token(TEXT), text(std::move(text)) {}

    const std::string text;
  };

  class name_token : public token
  {
  public:
    name_token(std::string &&name) noexcept : token(NAME), name(std::move(name)) {}

    const std::string name;
  };

  class lexer final
  {
  public:
    [[nodiscard]] std::vector<std::unique_ptr<token>> parse(std::istream &is);

  private:
  };
} // namespace scripta
