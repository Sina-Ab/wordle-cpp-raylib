#include "database.hpp"

#include <array>
#include <cctype>
#include <fstream>
#include <optional>
#include <string>
#include <iostream>
#include <algorithm>

std::optional<std::array<char, 5>> WordDict::


bool WordDict::loadfile(const std::string& path){
    std::ifstream file{path};
    if(!file){
        std::cerr << "[Faild to load: could not open file] " << path << "\n";
        return 1;
    }
    std::string line{};
    while(std::getline(file, line)){
        if (line.size() != 5) return 1;  //checks word sizes
        Word5 word5{};
        for(int i{0}; i< 5;i++){
            unsigned char ch = static_cast<unsigned char>(line[i]);   //convert to unsigned to prevent undefined behavior
            if(!std::isalpha(ch)){                                    // Check if its alphabetic
                std::cerr << "[Faild to load: File contains non Alpha chars] "<< "\n";
                return 1;
            } else {
                word5[i] = static_cast<char>(std::toupper(ch));  // convert to uppercase
            }
        }
        m_validWords.push_back(word5);
    }
    if(m_validWords.empty()){
        std::cerr << "[Faild to load: database is empty] "<< "\n";
        return 1;
    }
    std::ranges::sort(m_validWords);  //sort the array if not sorted
    return 0;
}

bool WordDict::isvalid(std::string_view guess){

}
