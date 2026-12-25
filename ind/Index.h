#pragma once

#include "List.h"

#include <vector>

// Результат поиска: first ближайший
// second второй ближайший exact было ли точное совпадение
struct SearchResult
{
    List* first = nullptr;
    List* second = nullptr;
    bool exact = false;
};

// Индекс это бинарное дерево поиска хранит указатели на узлы списка

class Index
{
public:
    explicit Index(List* list);
    Index(const char* path, List* list);
    ~Index();

    Index(const Index&) = delete;
    Index& operator=(const Index&) = delete;

    Index* left = nullptr;
    Index* right = nullptr;
    List* item = nullptr;

    void add(List* node);
    SearchResult* search(int number);
    void rebalance();
    void serialize(const char* path) const;

private:
    Index() = default;

    List* source = nullptr;
    SearchResult result;

    void build(const std::vector<List*>& nodes, int begin, int end);
    std::vector<List*> ordered() const;
    void clear();
};