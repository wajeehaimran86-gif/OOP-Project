// Module 1: Setup 3-file Structure, Struct & Enum
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

#include "heist.h"

// ---- heist.cpp lines 1-123: Includes + shared helper functions (trim, split, parseInt, date, box drawing) ----
#define _CRT_SECURE_NO_WARNINGS
#include "heist.h"
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>
string toUpperCase(const string& text)
{
    string result = text;
    for (size_t i = 0; i < result.size(); i++)
        result[i] = (char)toupper((unsigned char)result[i]);
    return result;
}
string trimText(const string& text)
{
    size_t start = 0;
    size_t end = text.size();
    while (start < end && isspace((unsigned char)text[start]))
        start++;
    while (end > start && isspace((unsigned char)text[end - 1]))
        end--;
    return text.substr(start, end - start);
}
int splitLine(const string& line, char separator, string parts[], int maxParts)
{
    int count = 0;
    string current = "";
    for (size_t i = 0; i <= line.size(); i++)
    {
        if (i == line.size() || line[i] == separator)
        {
            if (count < maxParts)
                parts[count] = trimText(current);
            count++;
            current = "";
        }
        else
            current += line[i];
    }
    return (count < maxParts) ? count : maxParts;
}
bool parseInt(const string& text, int& value)
{
    if (text.empty())
        return false;
    size_t i = 0;
    bool negative = false;
    if (text[0] == '-' || text[0] == '+')
    {
        negative = (text[0] == '-');
        i = 1;
    }
    if (i >= text.size() || text.size() - i > 6)
        return false;
    int result = 0;
    for (; i < text.size(); i++)
    {
        if (!isdigit((unsigned char)text[i]))
            return false;
        result = result * 10 + (text[i] - '0');
    }
    value = negative ? -result : result;
    return true;
}
string prettyName(const string& text)
{
    string result = text;
    for (size_t i = 0; i < result.size(); i++)
        if (result[i] == '_')
            result[i] = ' ';
    return result;
}
string toText(int number)
{
    if (number == 0)
        return "0";
    bool negative = (number < 0);
    if (negative)
        number = -number;
    string digits = "";
    while (number > 0)
    {
        digits = char('0' + number % 10) + digits;
        number = number / 10;
    }
    return negative ? "-" + digits : digits;
}
static string twoDigits(int number)
{
    string text = toText(number);
    if (text.size() < 2)
        text = "0" + text;
    return text;
}
string todayDate()
{
    time_t now = time(0);
    tm* local = localtime(&now);
    return twoDigits(local->tm_mday) + "-" + twoDigits(local->tm_mon + 1) + "-" +
        twoDigits(local->tm_year % 100);
}
static string padRight(const string& text, size_t width)
{
    string result = text;
    while (result.size() < width)
        result += ' ';
    return result;
}
static void boxBorder()
{
    cout << "+" << string(52, '=') << "+\n";
}
static void boxLine(const string& text)
{
    cout << "| " << padRight(text, 50) << " |\n";
}
static string centerText(const string& text, size_t width)
{
    if (text.size() >= width)
        return text;
    size_t left = (width - text.size()) / 2;
    return string(left, ' ') + text;
}

