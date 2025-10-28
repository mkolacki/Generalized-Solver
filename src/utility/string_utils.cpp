#include <string>
#include <iostream>
#include <cctype>
#include <vector>
#include <sstream>
#include <algorithm>


/**
 * @brief Trim whitespace from both ends of a string.
 * 
 * @param s Input string to be trimmed.
 * 
 * @return std::string A new string with leading and trailing whitespace removed.
 */
std::string trim(const std::string &s) { 
	size_t a = 0;
	while (a < s.size() && std::isspace((unsigned char) s[a])) {
        ++a;
    }

	size_t b = s.size();
	while (b > a && std::isspace((unsigned char) s[b-1])) {
        --b;
    }

	return s.substr(a, b-a);
}


/**
 * @brief Replace all occurrences of a substring within a string with another substring.
 * 
 * This function modifies the input string `str` in place, replacing every
 * occurrence of the substring `from` with the substring `to`. If `from` is
 * an empty string, the function simply returns, avoiding infinite loops.
 * 
 * @param str The original string in which to perform replacements.
 * @param from The substring to be replaced.
 * @param to The substring to replace with.
 * 
 * @return void The function modifies the input string in place.
 */
void replaceAll(std::string& str, const std::string& from, const std::string& to) {
    // Avoid infinite loop
    if(from.empty()) {
        return;
    }

    size_t start_pos = 0;
    while((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.length(), to);
        // Advance past the replaced text
        start_pos += to.length();
    }
}


/**
 * @brief Converts the full string provided to lowercase.
 * 
 * @param s Input string to be converted to lowercase.
 * 
 * @return std::string A new string with all characters converted to lowercase.
 * 
 * @note Does not modify the original string.
 */
std::string lowercase(const std::string &s) {
	std::string result = s;
	std::transform(result.begin(), result.end(), result.begin(),
				   [](unsigned char c){ return std::tolower(c); });
	return result;
}


/**
 * @brief Converts the full string provided to uppercase.
 * 
 * @param s Input string to be converted to uppercase.
 * 
 * @return std::string A new string with all characters converted to uppercase.
 * 
 * @note Does not modify the original string.
 */
std::string uppercase(const std::string &s) {
	std::string result = s;
	std::transform(result.begin(), result.end(), result.begin(),
				   [](unsigned char c){ return std::toupper(c); });
	return result;
}


/**
 * @brief Extract numeric tokens (as doubles) from an arbitrary string by 
 * replacing non-number characters with spaces and streaming values.
 * 
 * @param line Input string from which to extract numbers.
 * 
 * @return std::vector<double> Vector of extracted numbers, in order of
 * occurrence in the input string. If no numbers are found, the function
 * returns an empty vector.
 */
std::vector<double> extractNumbers(const std::string &line) {
	std::string copy = line;
	for (char &c : copy) {
		// keep digits, sign, decimal point and scientific notation markers
		if (!(std::isdigit((unsigned char)c) || c=='-' || c=='+' || c=='.' || c=='e' || c=='E')) {
			c = ' ';
		}
	}

	std::istringstream ss(copy);
	std::vector<double> out;
	double v;
	while (ss >> v) out.push_back(v);
    
	return out;
}