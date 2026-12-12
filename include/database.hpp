#pragma once

#include <optional>
#include <string>
#include <array>
#include <string_view>
#include <vector>

class WordDict{
    public:
        using Word5 = std::array<char, 5>;

    private:
        std::vector<Word5> m_validWords{};



    public:
        std::optional<Word5> toWord5(std::string_view str);
        bool loadfile(const std::string& path);
        bool isvalid(std::string_view guess);

};
