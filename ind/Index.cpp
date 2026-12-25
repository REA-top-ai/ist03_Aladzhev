#include "Index.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <string>
#include <unordered_map>


static bool lessValue(List* a, List* b)
{
    return a->value < b->value;
}

// построение индекса из списка
// собираем узлы списка, сортируем по значению, убираем дубликаты
// и строим сбалансированное дерево
Index::Index(List* list) : Index()
{
    source = list;

    std::vector<List*> nodes;

    for (auto* p = list->head; p; p = p->next)
    {
        nodes.push_back(p);
    }

    std::stable_sort(nodes.begin(), nodes.end(), lessValue);

    nodes.erase(
        std::unique(nodes.begin(), nodes.end(),
                    [](List* a, List* b) { return a->value == b->value; }),
        nodes.end());

    build(nodes, 0, nodes.size());
}


void Index::build(const std::vector<List*>& nodes, int begin, int end)
{
    if (begin == end)
    {
        return;
    }

    int mid = begin + (end - begin) / 2;
    item = nodes[mid];

    if (begin < mid)
    {
        left = new Index();
        left->build(nodes, begin, mid);
    }

    if (mid + 1 < end)
    {
        right = new Index();
        right->build(nodes, mid + 1, end);
    }
}


Index::~Index()
{
    clear();
}


void Index::clear()
{
    delete left;
    delete right;

    left = right = nullptr;
    item = nullptr;
}

// добавление узла в дерево
void Index::add(List* node)
{
    if (!node)
    {
        throw std::invalid_argument("Нет элемента");
    }

    Index* current = this;

    while (current->item)
    {
        if (node->value == current->item->value)
        {
            return;
        }

        Index*& child =
            node->value < current->item->value ? current->left : current->right;

        if (!child)
        {
            child = new Index();
        }

        current = child;
    }

    current->item = node;
}

// Возвращает узлы в порядке возрастания значения
std::vector<List*> Index::ordered() const
{
    std::vector<List*> nodes;
    std::vector<const Index*> stack;

    const Index* p = this;

    while (p || !stack.empty())
    {
        while (p)
        {
            stack.push_back(p);
            p = p->left;
        }

        p = stack.back();
        stack.pop_back();

        if (p->item)
        {
            nodes.push_back(p->item);
        }

        p = p->right;
    }

    return nodes;
}


void Index::rebalance()
{
    auto nodes = ordered();
    clear();
    build(nodes, 0, nodes.size());
}


// Ищет number и находит два ближайших значения.
SearchResult* Index::search(int number)
{
    result = {};

    auto distance = [number](List* p) {
        return std::abs(static_cast<long long>(p->value) - number);
    };

    auto closer = [&](List* a, List* b) {
        if (!b)
        {
            return true;
        }

        if (distance(a) == distance(b))
        {
            return a->value < b->value;
        }

        return distance(a) < distance(b);
    };


    auto visit = [&](auto& self, Index* tree) -> void {
        if (!tree || !tree->item)
        {
            return;
        }

        auto* p = tree->item;

        if (p->value == number)
        {
            result = {p, nullptr, true};
            return;
        }

        if (closer(p, result.first))
        {
            result.second = result.first;
            result.first = p;
        }
        else if (closer(p, result.second))
        {
            result.second = p;
        }

        bool goLeft = number < p->value;

        self(self, goLeft ? tree->left : tree->right);

        if (!result.exact && (!result.second || distance(p) < distance(result.second)))
        {
            self(self, goLeft ? tree->right : tree->left);
        }
    };

    visit(visit, this);
    return &result;
}

// сохранение индекса в файл
void Index::serialize(const char* path) const
{
    std::unordered_map<List*, int> positions;

    int i = 0;
    for (auto* p = source->head; p; p = p->next)
    {
        positions[p] = i++;
    }

    auto nodes = ordered();

    std::ofstream out;
    out.exceptions(std::ios::failbit | std::ios::badbit);
    out.open(path, std::ios::binary);

    auto write = [&](int n) {
        out.write(reinterpret_cast<const char*>(&n), sizeof n);
    };

    out.write("IDX1", 4);
    write(source->size());
    write(nodes.size());

    for (auto* p : nodes)
    {
        write(positions.at(p));
        write(p->value);
    }

    out.close();
}


// Проверяет формат, соответствие списку, полноту и сортировку
Index::Index(const char* path, List* list) : Index()
{
    source = list;

    std::ifstream in(path, std::ios::binary);

    if (!in)
    {
        throw std::runtime_error("Не удалось открыть индекс");
    }

    std::runtime_error invalid("Индекс повреждён или не соответствует списку");

    auto read = [&]() {
        int n = 0;

        if (!in.read(reinterpret_cast<char*>(&n), sizeof n))
        {
            throw invalid;
        }

        return n;
    };

    char magic[4];

    if (!in.read(magic, 4) || std::string(magic, 4) != "IDX1" ||
        read() != list->size())
    {
        throw invalid;
    }

    int count = read();

    if (count < 0 || count > list->size())
    {
        throw invalid;
    }

    std::vector<List*> all;
    std::vector<List*> nodes;

    for (auto* p = list->head; p; p = p->next)
    {
        all.push_back(p);
    }

    for (int i = 0; i < count; ++i)
    {
        int pos = read();
        int value = read();

        if (pos < 0 || pos >= list->size() || all[pos]->value != value ||
            (i && nodes.back()->value >= value))
        {
            throw invalid;
        }

        nodes.push_back(all[pos]);
    }

    if (in.peek() != EOF)
    {
        throw invalid;
    }

    for (auto* p : all)
    {
        if (!std::binary_search(nodes.begin(), nodes.end(), p, lessValue))
        {
            throw invalid;
        }
    }

    build(nodes, 0, count);
}