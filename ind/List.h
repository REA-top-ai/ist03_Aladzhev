#pragma once

// Контейнер списка
// Его head указывает на первый узел данных а tail на последний
class List {
public:
    List() = default;
    explicit List(const char* path);
    ~List();

    List(const List&) = delete;
    List& operator=(const List&) = delete;

    List* next = nullptr;
    List* previous = nullptr;
    int value = 0;

    // Все узлы видят одни и те же концы списка
    List*& head = first;
    List*& tail = last;

    void add(int number);
    void remove(List* node);
    int size() const { return owner->count; }
    void serialize(const char* path) const;

private:
    List* owner = this;
    int count = 0;
    List* first = nullptr;
    List* last = nullptr;

    List(List* list, int number);
};
