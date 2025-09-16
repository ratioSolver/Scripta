#include "scripta.hpp"
#include "logging.hpp"
#include <sstream>
#include <cassert>

void test_lexer()
{
    scripta::lexer lx;
    std::istringstream iss("Hello, {{ user.name }}!");
    auto tokens = lx.parse(iss);
}

int main()
{
    test_lexer();

    return 0;
}