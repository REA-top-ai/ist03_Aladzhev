#include "Index.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>


int main(int argc, char** argv)
{
    if (argc != 3)
    {
        std::cerr << "index_builder LIST INDEX\n";
        return 1;
    }

    try
    {
        List list(argv[1]);

        if (std::filesystem::exists(argv[2]) &&
            std::filesystem::equivalent(argv[1], argv[2]))
        {
            throw std::invalid_argument("Для индекса нужен отдельный файл");
        }

        Index index(&list);
        index.serialize(argv[2]);
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << "\n";
        return 1;
    }

    return 0;
}