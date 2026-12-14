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
    int digits = isFloat ? std::numeric_limits<float>::digits : std::numeric_limits<double>::digits;
    int radix = isFloat ? std::numeric_limits<float>::radix : std::numeric_limits<double>::radix;
    int maxPrecision = static_cast<int>(std::ceil(1.0 + digits * std::log10(static_cast<double>(radix))));
    const int defaultPrecision = static_cast<int>(stream.precision());
    for (int precision = defaultPrecision; precision <= maxPrecision; ++precision) {
        stream.str("");
        stream.clear();
        stream << std::setprecision(precision) << value;
        if (value != value || value == std::numeric_limits<double>::infinity() ||
            value == -std::numeric_limits<double>::infinity())
            break;
        if ((isFloat && std::strtof(stream.str().c_str(), NULL) == static_cast<float>(value)) ||
            (!isFloat && std::strtod(stream.str().c_str(), NULL) == value))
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

bool hasNonZeroDigit(const std::string& literal) {
    for (std::string::size_type i = 0; i < literal.size() && literal[i] != 'e' && literal[i] != 'E'; ++i) {
        if (literal[i] >= '1' && literal[i] <= '9')
            return true;
    }
    return false;
}

template <typename T>
void printValue(T value) {
    double numericValue = static_cast<double>(value);
    std::cout << "char: ";
    if (numericValue != numericValue || numericValue <= static_cast<double>(CHAR_MIN) - 1.0 ||
        numericValue >= static_cast<double>(CHAR_MAX) + 1.0)
        std::cout << "impossible";
    else {
        char c = static_cast<char>(value);
        if (!std::isprint(static_cast<unsigned char>(c)))
            std::cout << "Non displayable";
        else
            std::cout << "'" << c << "'";
    }
    std::cout << "\nint: ";
    if (numericValue != numericValue || numericValue <= static_cast<double>(INT_MIN) - 1.0 ||
        numericValue >= static_cast<double>(INT_MAX) + 1.0)
        std::cout << "impossible";
    else
        std::cout << static_cast<int>(value);
    std::cout << "\nfloat: ";
    if (numericValue == numericValue && numericValue != std::numeric_limits<double>::infinity() &&
        numericValue != -std::numeric_limits<double>::infinity() &&
        (numericValue > std::numeric_limits<float>::max() || numericValue < -std::numeric_limits<float>::max()))
        std::cout << "impossible";
    else
        std::cout << formatNumber(static_cast<float>(value), true) << 'f';
    std::cout << "\ndouble: " << formatNumber(static_cast<double>(value), false) << '\n';
}
}

void ScalarConverter::convert(const std::string& literal) {
    LiteralType type = detect(literal);
    if (type == INVALID) {
        impossible();
        return;
    }
    if (type == CHAR) {
        printValue(literal[literal.size() == 3 ? 1 : 0]);
    } else if (type == SPECIAL) {
        double value;
        if (literal[0] == 'n')
            value = std::numeric_limits<double>::quiet_NaN();
        else
            value = literal[0] == '-' ? -std::numeric_limits<double>::infinity() : std::numeric_limits<double>::infinity();
        if (literal[literal.size() - 1] == 'f')
            printValue(static_cast<float>(value));
        else
            printValue(value);
    } else if (type == INT) {
        errno = 0;
        long value = std::strtol(literal.c_str(), NULL, 10);
        if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
            impossible();
            return;
        }
        printValue(static_cast<int>(value));
    } else {
        errno = 0;
        if (type == FLOAT) {
            float value = std::strtof(literal.c_str(), NULL);
            if (errno == ERANGE && (value == std::numeric_limits<float>::infinity() ||
                                    value == -std::numeric_limits<float>::infinity() ||
                                    (value == 0.0f && hasNonZeroDigit(literal))))
                impossible();
            else
                printValue(value);
        } else {
            double value = std::strtod(literal.c_str(), NULL);
            if (errno == ERANGE && (value == std::numeric_limits<double>::infinity() ||
                                    value == -std::numeric_limits<double>::infinity() ||
                                    (value == 0.0 && hasNonZeroDigit(literal))))
                impossible();
            else
                printValue(value);
        }
    }
}
