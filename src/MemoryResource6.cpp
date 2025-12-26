// MemoryResource6.cpp
#include "MemoryResource6.h"

CustomMemoryResource6::CustomMemoryResource6() {
    std::cout << "Создан CustomMemoryResource6 (стратегия 6)\n";
}

CustomMemoryResource6::~CustomMemoryResource6() {
    std::cout << "~CustomMemoryResource6() - очистка...\n";
    
    for (auto& [address, size] : allocated_blocks) {
        std::cout << "Утечка! Освобождаем " << size 
                  << " байт по адресу " << address << std::endl;
        ::operator delete(address);
    }
    allocated_blocks.clear();

    for (auto& [size, address] : free_blocks) {
        ::operator delete(address);
    }
    free_blocks.clear();
    
    std::cout << "CustomMemoryResource6 уничтожен\n";
}

void* CustomMemoryResource6::do_allocate(size_t bytes, size_t alignment) {
    std::cout << "Запрос на выделение " << bytes << " байт\n";
    
    auto it = free_blocks.lower_bound(bytes);
    if (it != free_blocks.end()) {
        void* address = it->second;
        size_t block_size = it->first;
        free_blocks.erase(it);
        allocated_blocks[address] = block_size;
        
        std::cout << "Переиспользован блок " << block_size 
                  << " байт по адресу " << address << std::endl;
        return address;
    }
    
    void* address = ::operator new(bytes);
    allocated_blocks[address] = bytes;
    
    std::cout << "Выделен новый блок " << bytes 
              << " байт по адресу " << address << std::endl;
    return address;
}

void CustomMemoryResource6::do_deallocate(void* address, size_t bytes, size_t alignment) {
    std::cout << "Освобождение " << bytes << " байт по адресу " 
              << address << std::endl;
    
    auto it = allocated_blocks.find(address);
    if (it != allocated_blocks.end()) {
        size_t actual_size = it->second;
        
        free_blocks.insert({actual_size, address});
        allocated_blocks.erase(it);
        
        std::cout << "Блок " << actual_size 
                  << " байт перемещен в пул для повторного использования\n";
    } else {
        std::cout << "Ошибка: попытка освободить невыделенный блок!\n";
    }
}

bool CustomMemoryResource6::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}