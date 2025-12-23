/*******************************************************************************
 * Name        : inversioncounter.cpp
 * Author      : Yahia Abdelsalam
 * Version     : 1.0
 * Date        : 10/27/25
 * Description : Counts the number of inversions in an array.
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System
 ******************************************************************************/

#include <iostream>
#include <algorithm>
#include <sstream>
#include <vector>
#include <cstdio>
#include <cctype>
#include <cstring>

using namespace std;

// Function prototype.
static long mergesort(int array[], int scratch[], int low, int high);

/**
 * Counts the number of inversions in an array in Theta(n^2) time using two nested loops.
 */
long count_inversions_slow(int array[], int length)
{
    long inversions = 0;
    // Loop through all pairs of elements
    for (int i = 0; i < length - 1; i++)
    {
        for (int j = i + 1; j < length; j++)
        {
            // If earlier element is bigger then that’s an inversion
            if (array[i] > array[j])
            {
                inversions++;
            }
        }
    }
    return inversions;
}

/**
 * Counts the number of inversions in an array in Theta(n lg n) time.
 */
long count_inversions_fast(int array[], int length)
{
    // Create a temporary array (scratch) used during merges
    int *scratch = new int[length];
    long inversions = mergesort(array, scratch, 0, length - 1);
    delete[] scratch;
    return inversions;
}

/**
 * Modified MergeSort that counts inversions.
 */
static long mergesort(int array[], int scratch[], int low, int high)
{
    if (low >= high)
    {
        return 0; // Base case: 1 element then no inversions
    }

    int mid = low + (high - low) / 2;
    long inversions = 0;

    // Count inversions in left half
    inversions += mergesort(array, scratch, low, mid);
    // Count inversions in right half
    inversions += mergesort(array, scratch, mid + 1, high);

    int left = low;
    int right = mid + 1;
    int index = low;

    // Merge the two halves and count split inversions
    while (left <= mid && right <= high)
    {
        if (array[left] <= array[right])
        {
            scratch[index++] = array[left++];
        }
        else
        {
            // Every time this happens, there are (mid - left + 1) inversions
            scratch[index++] = array[right++];
            inversions += (mid - left + 1);
        }
    }

    // Copies any leftover elements
    while (left <= mid)
    {
        scratch[index++] = array[left++];
    }
    while (right <= high)
    {
        scratch[index++] = array[right++];
    }

    // Copies back into the main array
    for (int i = low; i <= high; i++)
    {
        array[i] = scratch[i];
    }

    return inversions;
}

int main(int argc, char *argv[])
{
    bool slow = false;

    // Checks if user specified "slow" as command line argument
    if (argc == 2)
    {
        if (strcmp(argv[1], "slow") == 0)
        {
            slow = true;
        }
        else
        {
            cerr << "Error: Unrecognized option '" << argv[1] << "'." << endl;
            return 1;
        }
    }
    else if (argc > 2)
    {
        cerr << "Usage: ./inversioncounter [slow]" << endl;
        return 1;
    }

    cout << "Enter sequence of integers, each followed by a space: " << flush;

    istringstream iss;
    int value, index = 0;
    vector<int> values;
    string str;
    str.reserve(11);
    char c;
    while (true)
    {
        c = getchar();
        const bool eoln = c == '\r' || c == '\n';
        if (isspace(c) || eoln)
        {
            if (str.length() > 0)
            {
                iss.str(str);
                if (iss >> value)
                {
                    values.push_back(value);
                }
                else
                {
                    cerr << "Error: Non-integer value '" << str
                         << "' received at index " << index << "." << endl;
                    return 1;
                }
                iss.clear();
                ++index;
            }
            if (eoln)
            {
                break;
            }
            str.clear();
        }
        else
        {
            str += c;
        }
    }

    // Checks if no integers were entered
    if (values.empty())
    {
        cerr << "Error: Sequence of integers not received." << endl;
        return 1;
    }

    // Converts vector to an array
    int *array = &values[0];
    long inversions = 0;

    if (slow)
    {
        inversions = count_inversions_slow(array, values.size());
        cout << "Number of inversions (slow): " << inversions << endl;
    }
    else
    {
        inversions = count_inversions_fast(array, values.size());
        cout << "Number of inversions (fast): " << inversions << endl;
    }

    return 0;
}
