#include "scripta.hpp"
#include "logging.hpp"
#include <sstream>
#include <cassert>

void test_lexer0()
{
    scripta::lexer lx;
    std::istringstream iss("Hello, {{ user.name }}!");
    auto tokens = lx.parse(iss);
}

void test_parser0()
{
    scripta::lexer lx;
    std::istringstream iss("Hello, {{ user.name }}!");
    scripta::parser p(iss);
    json::json ctx = {{"user", {{"name", "Alice"}}}};
    auto output = p.render(ctx);
    assert(output == "Hello, Alice!");
}

int main()
{
    test_lexer0();
    test_parser0();

    return 0;
}