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

void test_lexer1()
{
    scripta::lexer lx;
    std::istringstream iss("Hello, {% for item in items %}{{ item }}, {% endfor %}!");
    auto tokens = lx.parse(iss);
}

void test_scripta0()
{
    scripta::lexer lx;
    std::istringstream iss("Hello, {{ user.name }}!");
    scripta::scripta s(iss);
    json::json ctx = {{"user", {{"name", "Alice"}}}};
    auto output = s.render(ctx);
    assert(output == "Hello, Alice!");
}

void test_scripta1()
{
    scripta::lexer lx;
    std::istringstream iss("Items: {% for item in items %}{{ item }}, {% endfor %}!");
    scripta::scripta s(iss);
    json::json ctx = {{"items", json::json(json::json_type::array)}};
    ctx["items"].push_back("apple");
    ctx["items"].push_back("banana");
    ctx["items"].push_back("cherry");
    auto output = s.render(ctx);
    assert(output == "Items: apple, banana, cherry, !");
}

int main()
{
    test_lexer0();
    test_lexer1();

    test_scripta0();
    test_scripta1();

    return 0;
}