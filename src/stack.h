// stack.h
#pragma once
#include <iostream>
#include <utility>
#include <iterator>

template<class T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;

        // Конструкторы
        Node(const T& value) : data(value), next(nullptr) {}
        Node(T&& value) : data(std::move(value)), next(nullptr) {}
        
        template<typename... Args>
        Node(Args&&... args) : data(std::forward<Args>(args)...), next(nullptr) {}
    };

    Node* top = nullptr;
    std::pmr::polymorphic_allocator<Node> allocator;

public:
    using value_type = T;

    // Конструктор с memory_resource
    Stack(std::pmr::memory_resource* resource = nullptr) 
        : allocator(resource) {}

    // Деструктор
    ~Stack() {
        clear();
    }

    // Копирующий конструктор
    Stack(const Stack& other) = delete;
    Stack& operator=(const Stack& other) = delete;

    // Перемещающий конструктор
    Stack(Stack&& other) noexcept 
        : top(other.top), allocator(other.allocator) {
        other.top = nullptr;
    }

    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            clear();
            top = other.top;
            allocator = other.allocator;
            other.top = nullptr;
        }
        return *this;
    }

    // Основные операции стека
    void push(const T& value) {
        Node* newNode = allocator.allocate(1);
        try {
            allocator.construct(newNode, value);
        } catch (...) {
            allocator.deallocate(newNode, 1);
            throw;
        }
        newNode->next = top;
        top = newNode;
    }

    void push(T&& value) {
        Node* newNode = allocator.allocate(1);
        try {
            allocator.construct(newNode, std::move(value));
        } catch (...) {
            allocator.deallocate(newNode, 1);
            throw;
        }
        newNode->next = top;
        top = newNode;
    }

    template<typename... Args>
    void emplace(Args&&... args) {
        Node* newNode = allocator.allocate(1);
        try {
            allocator.construct(newNode, std::forward<Args>(args)...);
        } catch (...) {
            allocator.deallocate(newNode, 1);
            throw;
        }
        newNode->next = top;
        top = newNode;
    }

    void pop() {
        if (!top) return;
        
        Node* toDelete = top;
        top = top->next;
        allocator.destroy(toDelete);
        allocator.deallocate(toDelete, 1);
    }

    T& peek() const {
        if (!top) throw std::runtime_error("Stack is empty");
        return top->data;
    }

    void clear() {
        while (top) {
            pop();
        }
    }

    bool empty() const {
        return top == nullptr;
    }

    size_t size() const {
        size_t count = 0;
        Node* current = top;
        while (current) {
            ++count;
            current = current->next;
        }
        return count;
    }

    // Итератор
    class iterator {
    private:
        Node* current;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator(Node* node = nullptr) : current(node) {}

        iterator& operator++() {
            if (current) {
                current = current->next;
            }
            return *this;
        }

        iterator operator++(int) {
            iterator temp = *this;
            ++(*this);
            return temp;
        }

        T& operator*() const {
            return current->data;
        }

        T* operator->() const {
            return &current->data;
        }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }
    };

    iterator begin() {
        return iterator(top);
    }

    iterator end() {
        return iterator(nullptr);
    }
};