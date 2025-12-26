#include "src/MemoryResource6.h"
#include "src/stack.h"
#include <iostream>

int main() {
    std::cout << "Тестирование стека с аллокатором\n";
    std::cout << "================================\n\n";
    
    // 1. Создаем аллокатор
    std::cout << "1. Создаем аллокатор...\n";
    CustomMemoryResource6 allocator;
    
    // 2. Создаем стек
    std::cout << "2. Создаем стек...\n";
    Stack<int> stack(&allocator);
    
    // 3. Добавляем элементы
    std::cout << "3. Добавляем элементы...\n";
    stack.push(1);
    stack.push(2);
    stack.push(3);
    
    // 4. Показываем содержимое
    std::cout << "4. Содержимое стека: ";
    for (int item : stack) {
        std::cout << item << " ";
    }
    std::cout << "\n";
    
    // 5. Основная информация
    std::cout << "5. Информация:\n";
    std::cout << "   Верхний элемент: " << stack.peek() << "\n";
    std::cout << "   Размер: " << stack.size() << "\n";
    
    // 6. Удаляем элемент
    std::cout << "6. Удаляем верхний элемент...\n";
    stack.pop();
    std::cout << "   Новый верхний: " << stack.peek() << "\n";
    
    // 7. Используем emplace
    std::cout << "7. Используем emplace...\n";
    stack.emplace(100);
    std::cout << "   Новый верхний: " << stack.peek() << "\n";
    
    // 8. Очищаем стек
    std::cout << "8. Очищаем стек...\n";
    stack.clear();
    std::cout << "   Стек пустой? " << (stack.empty() ? "Да" : "Нет") << "\n";
    
    std::cout << "\n================================\n";
    std::cout << "Тестирование завершено!\n";
    
    return 0;
}