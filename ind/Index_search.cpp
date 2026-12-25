#include "Index.h"

#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string_view>

static int parse_int(std::string_view text)
{
    int value = 0;
    auto end = text.data() + text.size();
    auto parsed = std::from_chars(text.data(), end, value);

    if (parsed.ec != std::errc{} || parsed.ptr != end)
    {
        throw std::invalid_argument("Ожидалось целое число в диапазоне int");
    }

    return value;
}

int main(int argc, char** argv)
{
    if (argc != 4)
    {
        std::cerr << "index_search LIST INDEX NUMBER\n";
        return 1;
    }

    try
    {
        int number = parse_int(argv[3]);

        List list(argv[1]);
        Index index(argv[2], &list);

        auto* result = index.search(number);

        if (!result->first)
        {
            throw std::runtime_error("Список пуст");
        }

        std::cout << result->first->value;

        if (result->second)
        {
            std::cout << ' ' << result->second->value;
        }

        std::cout << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << "\n";
        return 1;
    }

    return 0;
}