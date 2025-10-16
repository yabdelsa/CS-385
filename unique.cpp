/*******************************************************************************
 * Name        : unique.cpp
 * Author      : Yahia Abdelsalam
 * Date        : 9/22/25
 * Description : Determining uniqueness of chars with int as bit vector.
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System
 ******************************************************************************/
#include <iostream>
#include <cctype>
#include <string>

using namespace std;

bool is_all_lowercase(const string &s)
{
    // Checks if all characters are lowercase english letters
    for (char c : s)
    {
        if (!islower(c))
        {
            return false;
        }
    }
    return true;
}

bool all_unique_letters(const string &s)
{
    // returns true if all letters in string are unique, false otherwise.
    unsigned int checker = 0; // bit vector
    for (char c : s)
    {
        int pos = c - 'a';             // position in alphabet (0-25)
        unsigned int mask = 1U << pos; // shift 1 by pos places

        if (checker & mask)
        {
            return false;
        }
        checker |= mask; // set bit
    }
    return true;
}

int main(int argc, char *const argv[])
{
    // Reads and parses command line arguments.
    // Calls other functions to produce correct output.
    if (argc != 2)
    {
        cout << "Usage: ./unique <string>" << endl;
        return 1;
    }
    string input = argv[1];

    // validate lowercase
    if (!is_all_lowercase(input))
    {
        cout << "Error: String must contain only lowercase letters." << endl;
        return 1;
    }
    // check uniqueness
    if (all_unique_letters(input))
    {
        cout << "All letters are unique." << endl;
    }
    else
    {
        cout << "Duplicate letters found." << endl;
    }
    return 0;
}
