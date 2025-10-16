/*******************************************************************************
 * Name        : stairclimber.cpp
 * Author      : Yahia Abdelsalam
 * Date        : 10/1/25
 * Description : Lists all the different ways to climb a staircase with n stairs,
 *               taking 1, 2, or 3 steps at a time.
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System
 ******************************************************************************/

#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

/*
Recursive function to compute all ways of climbing num_stairs
*/
vector<vector<int>> get_ways(int num_stairs)
{
    // Base case: if there are no stairs, there is one way, do nothing.
    if (num_stairs == 0)
    {
        return {{}};
    }

    // If the number of stairs is negative, there are no possible ways.
    if (num_stairs < 0)
    {
        return {};
    }

    vector<vector<int>> ways; // To store all possible combinations.

    // Try taking 1, 2, or 3 steps at a time.
    for (int step = 1; step <= 3; step++)
    {
        if (num_stairs >= step)
        {
            // Recursively get all ways for the remaining stairs.
            vector<vector<int>> result = get_ways(num_stairs - step);

            // Add the current step at the start of each smaller solution.
            for (auto &way : result)
            {
                way.insert(way.begin(), step);
                ways.push_back(way);
            }
        }
    }

    return ways;
}

/**
Displays the ways to climb the stairs.
 */
void display_ways(const vector<vector<int>> &ways)
{
    int num_ways = ways.size();

    // Figure out how wide the numbers should be for alignment.
    int width = to_string(num_ways).size();

    // Go through each way and print it.
    for (int i = 0; i < num_ways; i++)
    {
        cout << setw(width) << (i + 1) << ". [";
        for (size_t j = 0; j < ways[i].size(); j++)
        {
            cout << ways[i][j];
            if (j != ways[i].size() - 1)
            {
                cout << ", ";
            }
        }
        cout << "]" << endl;
    }
}

/**
Main function that handles input validation and output
 */
int main(int argc, char *const argv[])
{
    // If there isn’t exactly one argument, show usage message.
    if (argc != 2)
    {
        cout << "Usage: ./stairclimber <number of stairs>" << endl;
        return 1;
    }

    // Try to convert the input into an integer.
    istringstream iss(argv[1]);
    int num_stairs;
    if (!(iss >> num_stairs) || num_stairs <= 0)
    {
        cout << "Error: Number of stairs must be a positive integer." << endl;
        return 1;
    }

    // Get all possible ways to climb the stairs.
    vector<vector<int>> ways = get_ways(num_stairs);

    // Print the number of ways and handle plural/singular cases correctly.
    cout << ways.size() << (ways.size() == 1 ? " way " : " ways ")
         << "to climb " << num_stairs << (num_stairs == 1 ? " stair." : " stairs.") << endl;

    // Print each way on its own line.
    display_ways(ways);

    return 0;
}
