#ifndef STRING_UTILS_HPP
#define STRING_UTILS_HPP

#include <string>
#include <vector>


std::string trim(const std::string &s);

void replaceAll(std::string& str, const std::string& from, const std::string& to);

std::string lowercase(const std::string &s);

std::string uppercase(const std::string &s);

std::vector<double> extractNumbers(const std::string &line);


#endif // STRING_UTILS_HPP