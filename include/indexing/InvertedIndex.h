
#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <cstdint>

class InvertedIndex
{
private:
    std::unordered_map<std::string, std::vector<uint32_t>> index;

public:
    void addDocument(uint32_t documentId, const std::string& content);

    const std::vector<uint32_t>& search(const std::string& word) const;
};
