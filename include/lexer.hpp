#pragma once
#include <string>
#include <vector>
#include <memory>
#include <istream>

namespace scripta
{
  enum symbol
  {
    TEXT,   // Plain text
    ID,     // Identifier
    DOT,    // .
    FOR,    // for
    IN,     // in
    ENDFOR, // endfor
    COMMA,  // ,
    EoF     // End of file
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

  class id_token : public token
  {
  public:
    id_token(std::string &&name) noexcept : token(ID), name(std::move(name)) {}

    const std::string name;
  };

  class lexer final
  {
  public:
    [[nodiscard]] std::vector<std::unique_ptr<const token>> parse(std::istream &is);

  private:
    [[nodiscard]] bool match(std::istream &is, char expected) noexcept;

  private:
    symbol current_state = TEXT;
    std::string text;
  };
} // namespace scripta
