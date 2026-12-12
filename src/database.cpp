#include "database.hpp"

#include <array>
#include <cctype>
#include <fstream>
#include <optional>
#include <string>
#include <iostream>
#include <algorithm>

std::optional<std::array<char, 5>> WordDict::toWord5(std::string_view str){ //converts string to Word5(std::array<char, 5>)
    Word5 word5{};
    if(str.size() != 5) return std::nullopt;                                //conversion fails
    for(int i{0}; i< 5;i++){
        unsigned char ch = static_cast<unsigned char>(str[i]);              //convert to unsigned to prevent undefined behavior
        if(!std::isalpha(ch)){                                              //Check if its alphabetic
            return std::nullopt;                                            //conversion fails
        } else {
            word5[i] = static_cast<char>(std::toupper(ch));                 //convert to uppercase
        }
    }
    return word5;
}

bool WordDict::loadfile(const std::string& path){                                //loads data and put them inside a Vector
    std::ifstream file{path};
    if(!file){
        std::cerr << "[Faild to load]: could not open file" << path << "\n";
        return false;
    }
    std::string line{};
    while(std::getline(file, line)){
        if(auto word5=toWord5(line)){
            m_validWords.push_back(*word5);
        }
        else {return false;}
    }
    if(m_validWords.empty()){
        std::cerr << "[Faild to load]: database is empty" << "\n";
        return false;
    }
    std::ranges::sort(m_validWords);                                             //sort the array if not sorted
    return 0;
}

bool WordDict::isvalid(std::string_view guess){

    if (auto w=toWord5(guess)){
        return std::ranges::binary_search(m_validWords, *w);
    } else {
        std::cerr << "[Faild to convert]" << "\n";
        return false;
    }
}
