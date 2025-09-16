#pragma once

#include "lexer.hpp"
#include "json.hpp"

namespace scripta
{
  class scripta final
  {
  public:
    scripta(std::istream &is);

    [[nodiscard]] std::string render(const json::json &ctx);

  private:
    [[nodiscard]] std::string parse_expression(const json::json &ctx, json::json &vars);
    [[nodiscard]] std::string parse_for_loop(const json::json &ctx, json::json &vars);

    [[nodiscard]] bool match(const symbol &sym);

  private:
    lexer lex;                                        // The lexer
    std::vector<std::unique_ptr<const token>> tokens; // The tokens
    std::size_t pos = 0;                              // The current position in the tokens
  };
} // namespace scripta
