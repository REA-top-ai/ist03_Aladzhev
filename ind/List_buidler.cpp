#include "List.h"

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
    if (argc < 2)
    {
        std::cerr << "list_builder FILE [NUMBER ...]\n";
        return 1;
    }

    try
    {
        List list;

        for (int i = 2; i < argc; i++)
        {
            list.add(parse_int(argv[i]));
        }

        list.serialize(argv[1]);
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << "\n";
        return 1;
    }

    return 0;
}