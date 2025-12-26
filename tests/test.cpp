#include <gtest/gtest.h>
#include "../src/MemoryResource6.h"
#include "../src/stack.h"
#include <string>

// Тест для простых типов (int) с CustomMemoryResource6
TEST(StackCustomResourceTest, IntOperations) {
    CustomMemoryResource6 custom_resource;
    Stack<int> stack(&custom_resource);
    
    // Тест push и peek
    stack.push(1);
    EXPECT_EQ(stack.peek(), 1);
    EXPECT_EQ(stack.size(), 1);
    
    stack.push(2);
    EXPECT_EQ(stack.peek(), 2);
    EXPECT_EQ(stack.size(), 2);
    
    stack.push(3);
    EXPECT_EQ(stack.peek(), 3);
    EXPECT_EQ(stack.size(), 3);
    
    // Тест итераторов
    auto it = stack.begin();
    EXPECT_EQ(*it, 3);  // стек: 3(top), 2, 1
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(it, stack.end());
    
    // Тест pop
    stack.pop();
    EXPECT_EQ(stack.peek(), 2);
    EXPECT_EQ(stack.size(), 2);
    
    stack.pop();
    EXPECT_EQ(stack.peek(), 1);
    EXPECT_EQ(stack.size(), 1);
    
    stack.pop();
    EXPECT_TRUE(stack.empty());
}

// Тест для emplace с CustomMemoryResource6
TEST(StackCustomResourceTest, EmplaceOperations) {
    CustomMemoryResource6 custom_resource;
    Stack<int> stack(&custom_resource);
    
    stack.emplace(10);
    EXPECT_EQ(stack.peek(), 10);
    EXPECT_EQ(stack.size(), 1);
    
    stack.emplace(20);
    EXPECT_EQ(stack.peek(), 20);
    EXPECT_EQ(stack.size(), 2);
    
    stack.emplace(30);
    EXPECT_EQ(stack.peek(), 30);
    EXPECT_EQ(stack.size(), 3);
}

// Тест для сложных типов с CustomMemoryResource6
struct Person {
    std::string name;
    int age;
    
    Person(const std::string& n, int a) : name(n), age(a) {}
    bool operator==(const Person& other) const {
        return name == other.name && age == other.age;
    }
};

TEST(StackCustomResourceTest, ComplexTypeOperations) {
    CustomMemoryResource6 custom_resource;
    Stack<Person> stack(&custom_resource);
    
    // Push с копированием
    Person p1("Alice", 25);
    stack.push(p1);
    EXPECT_EQ(stack.peek().name, "Alice");
    EXPECT_EQ(stack.peek().age, 25);
    EXPECT_EQ(stack.size(), 1);
    
    // Push с перемещением
    Person p2("Bob", 30);
    stack.push(std::move(p2));
    EXPECT_EQ(stack.peek().name, "Bob");
    EXPECT_EQ(stack.peek().age, 30);
    EXPECT_EQ(stack.size(), 2);
    
    // Emplace
    stack.emplace("Charlie", 35);
    EXPECT_EQ(stack.peek().name, "Charlie");
    EXPECT_EQ(stack.peek().age, 35);
    EXPECT_EQ(stack.size(), 3);
    
    // Проверка итераторов
    int count = 0;
    for (const auto& person : stack) {
        ++count;
    }
    EXPECT_EQ(count, 3);
}

// Тест очистки и деструктора с CustomMemoryResource6
TEST(StackCustomResourceTest, ClearAndDestructor) {
    CustomMemoryResource6 custom_resource;
    
    {
        Stack<int> stack(&custom_resource);
        
        stack.push(1);
        stack.push(2);
        stack.push(3);
        
        EXPECT_FALSE(stack.empty());
        EXPECT_EQ(stack.size(), 3);
        
        stack.clear();
        EXPECT_TRUE(stack.empty());
        EXPECT_EQ(stack.size(), 0);
    }
    // При выходе из scope деструктор должен корректно очистить память
}

// Тест перемещения (rvalue) с CustomMemoryResource6
TEST(StackCustomResourceTest, MoveSemantics) {
    CustomMemoryResource6 custom_resource;
    Stack<std::string> stack(&custom_resource);
    
    std::string str = "Hello";
    stack.push(std::move(str));  // Перемещаем
    
    EXPECT_TRUE(str.empty());  // Исходная строка перемещена
    EXPECT_EQ(stack.peek(), "Hello");
    EXPECT_EQ(stack.size(), 1);
}

// Тест перемещения стека
TEST(StackCustomResourceTest, MoveStack) {
    CustomMemoryResource6 custom_resource;
    
    Stack<int> stack1(&custom_resource);
    stack1.push(1);
    stack1.push(2);
    stack1.push(3);
    
    // Перемещаем стек
    Stack<int> stack2(std::move(stack1));
    
    EXPECT_TRUE(stack1.empty());
    EXPECT_FALSE(stack2.empty());
    EXPECT_EQ(stack2.size(), 3);
    EXPECT_EQ(stack2.peek(), 3);
}

// Тест empty и size
TEST(StackCustomResourceTest, EmptyAndSize) {
    CustomMemoryResource6 custom_resource;
    Stack<int> stack(&custom_resource);
    
    EXPECT_TRUE(stack.empty());
    EXPECT_EQ(stack.size(), 0);
    
    stack.push(1);
    EXPECT_FALSE(stack.empty());
    EXPECT_EQ(stack.size(), 1);
    
    stack.push(2);
    EXPECT_FALSE(stack.empty());
    EXPECT_EQ(stack.size(), 2);
    
    stack.pop();
    EXPECT_FALSE(stack.empty());
    EXPECT_EQ(stack.size(), 1);
    
    stack.pop();
    EXPECT_TRUE(stack.empty());
    EXPECT_EQ(stack.size(), 0);
    
    // Попытка pop из пустого стека
    stack.pop();  // Не должен падать
    EXPECT_TRUE(stack.empty());
}

// Тест range-based for
TEST(StackCustomResourceTest, RangeBasedFor) {
    CustomMemoryResource6 custom_resource;
    Stack<int> stack(&custom_resource);
    
    stack.push(1);
    stack.push(2);
    stack.push(3);
    
    // Проверка через range-based for
    std::vector<int> result;
    for (const auto& item : stack) {
        result.push_back(item);
    }
    
    // Стек: 3(top), 2, 1
    std::vector<int> expected = {3, 2, 1};
    EXPECT_EQ(result, expected);
}

// Тест на утечки памяти (CustomMemoryResource6 должен очистить всё)
TEST(StackCustomResourceTest, MemoryLeakCheck) {
    CustomMemoryResource6 custom_resource;
    
    {
        Stack<int> stack(&custom_resource);
        
        // Добавляем много элементов
        for (int i = 0; i < 10; ++i) {
            stack.push(i);
        }
        
        // Очищаем
        stack.clear();
        
        // Добавляем снова
        for (int i = 0; i < 5; ++i) {
            stack.push(i * 10);
        }
        
        // Деструктор stack вызовет clear(), который использует CustomMemoryResource6
    }
    // CustomMemoryResource6 в деструкторе проверит утечки
}

// Тест константных итераторов
TEST(StackCustomResourceTest, ConstIterators) {
    CustomMemoryResource6 custom_resource;
    Stack<int> stack(&custom_resource);
    
    stack.push(1);
    stack.push(2);
    stack.push(3);
    
    // Тест cbegin/cend
    auto it = stack.cbegin();
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(it, stack.cend());
    
    // Проверка через const ссылку
    const Stack<int>& const_stack = stack;
    int sum = 0;
    for (auto it = const_stack.begin(); it != const_stack.end(); ++it) {
        sum += *it;
    }
    EXPECT_EQ(sum, 6);  // 3 + 2 + 1 = 6
}

// Тест исключений
TEST(StackCustomResourceTest, Exceptions) {
    CustomMemoryResource6 custom_resource;
    Stack<int> stack(&custom_resource);
    
    // Пустой стек - peek должен бросать исключение
    EXPECT_TRUE(stack.empty());
    EXPECT_THROW(stack.peek(), std::runtime_error);
    
    // После добавления элемента - не должно бросать
    stack.push(42);
    EXPECT_NO_THROW(stack.peek());
    
    // После очистки - снова должно бросать
    stack.clear();
    EXPECT_THROW(stack.peek(), std::runtime_error);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}