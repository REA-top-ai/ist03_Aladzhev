#include "List.h"

#include <iostream>
#include <stdexcept>
#include <unordered_set>

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        std::cerr << "deduplicate_list LIST\n";
        return 1;
    }

    try
    {
        List list(argv[1]);

        std::unordered_set<int> seen;

        for (auto* p = list.head; p; )
        {
            auto* next = p->next;

            if (!seen.insert(p->value).second)
            {
                list.remove(p);
            }

            p = next;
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