#include "ScalarConverter.hpp"
#include <cctype>
#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

namespace {
enum LiteralType { INVALID, CHAR, INT, FLOAT, DOUBLE, SPECIAL };

LiteralType detect(const std::string& s) {
    if (s == "nan" || s == "+inf" || s == "-inf" ||
        s == "nanf" || s == "+inff" || s == "-inff")
        return SPECIAL;
    if (s.size() == 3 && s[0] == '\'' && s[2] == '\'' &&
        std::isprint(static_cast<unsigned char>(s[1])))
        return CHAR;
    if (s.size() == 1 && !std::isdigit(static_cast<unsigned char>(s[0])) &&
        std::isprint(static_cast<unsigned char>(s[0])))
        return CHAR;
    std::string::size_type i = 0;
    if (i < s.size() && (s[i] == '+' || s[i] == '-'))
        ++i;
    bool digits = false;
    while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) {
        digits = true;
        ++i;
    }
    bool dot = false;
    if (i < s.size() && s[i] == '.') {
        dot = true;
        ++i;
        while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) {
            digits = true;
            ++i;
        }
    }
    if (!digits)
        return INVALID;
    bool exponent = false;
    if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
        exponent = true;
        ++i;
        if (i < s.size() && (s[i] == '+' || s[i] == '-'))
            ++i;
        std::string::size_type start = i;
        while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i])))
            ++i;
        if (i == start)
            return INVALID;
    }
    if (i == s.size())
        return dot || exponent ? DOUBLE : INT;
    if ((dot || exponent) && i + 1 == s.size() && s[i] == 'f')
        return FLOAT;
    return INVALID;
}

void impossible() {
    std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible\n";
}

std::string formatNumber(double value, bool isFloat) {
    std::ostringstream stream;
    int maxPrecision = isFloat ? std::numeric_limits<float>::digits10 + 3
                               : std::numeric_limits<double>::digits10 + 2;
    for (int precision = 6; precision <= maxPrecision; ++precision) {
        stream.str("");
        stream.clear();
        stream << std::setprecision(precision) << value;
        if (value != value || value == std::numeric_limits<double>::infinity() ||
            value == -std::numeric_limits<double>::infinity())
            break;
        double parsed = std::strtod(stream.str().c_str(), NULL);
        if ((isFloat && static_cast<float>(parsed) == static_cast<float>(value)) ||
            (!isFloat && parsed == value))
            break;
    }
    std::string result = stream.str();
    if (value == value && value != std::numeric_limits<double>::infinity() &&
        value != -std::numeric_limits<double>::infinity() &&
        result.find('.') == std::string::npos && result.find('e') == std::string::npos &&
        result.find('E') == std::string::npos)
        result += ".0";
    return result;
}

void printValue(double value) {
    std::cout << "char: ";
    if (value != value || value <= static_cast<double>(CHAR_MIN) - 1.0 ||
        value >= static_cast<double>(CHAR_MAX) + 1.0)
        std::cout << "impossible";
    else {
        char c = static_cast<char>(value);
        if (!std::isprint(static_cast<unsigned char>(c)))
            std::cout << "Non displayable";
        else
            std::cout << "'" << c << "'";
    }
    std::cout << "\nint: ";
    if (value != value || value <= static_cast<double>(INT_MIN) - 1.0 ||
        value >= static_cast<double>(INT_MAX) + 1.0)
        std::cout << "impossible";
    else
        std::cout << static_cast<int>(value);
    std::cout << "\nfloat: ";
    if (value == value && value != std::numeric_limits<double>::infinity() &&
        value != -std::numeric_limits<double>::infinity() &&
        (value > std::numeric_limits<float>::max() || value < -std::numeric_limits<float>::max()))
        std::cout << "impossible";
    else
        std::cout << formatNumber(static_cast<float>(value), true) << 'f';
    std::cout << "\ndouble: " << formatNumber(value, false) << '\n';
}
}

void ScalarConverter::convert(const std::string& literal) {
    LiteralType type = detect(literal);
    if (type == INVALID) {
        impossible();
        return;
    }
    double value;
    if (type == CHAR)
        value = static_cast<double>(literal[literal.size() == 3 ? 1 : 0]);
    else {
        errno = 0;
        char* end = NULL;
        if (type == FLOAT)
            value = static_cast<double>(std::strtof(literal.c_str(), &end));
        else
            value = std::strtod(literal.c_str(), &end);
        if (type == SPECIAL) {
            if (literal[0] == 'n')
                value = std::numeric_limits<double>::quiet_NaN();
            else
                value = literal[0] == '-' ? -std::numeric_limits<double>::infinity() : std::numeric_limits<double>::infinity();
        } else if ((errno == ERANGE && (value == std::numeric_limits<double>::infinity() ||
                                       value == -std::numeric_limits<double>::infinity())) ||
                   (type == INT && (value < INT_MIN || value > INT_MAX))) {
            impossible();
            return;
        } else if (type == INT)
            value = static_cast<double>(static_cast<int>(value));
        else if (type == FLOAT)
            value = static_cast<double>(static_cast<float>(value));
    }
    printValue(value);
}
