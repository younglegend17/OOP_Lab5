// MemoryResource6.h
#pragma once
#include <memory_resource>
#include <map>
#include <iostream>

class CustomMemoryResource6 : public std::pmr::memory_resource {
private:
    std::map<void*, size_t> allocated_blocks;
    std::multimap<size_t, void*> free_blocks;

public:
    CustomMemoryResource6();
    ~CustomMemoryResource6() override;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* address, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
};