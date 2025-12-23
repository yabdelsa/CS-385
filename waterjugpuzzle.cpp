/*******************************************************************************
 * Name : waterjugpuzzle.cpp
 * Author : Yahia Abdelsalam
 * Pledge : I pledge my honor that I have abided by the Stevens Honor System
 ******************************************************************************/

#include <iostream>
#include <sstream>
#include <queue>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// Struct that represents one state of the jugs
struct State
{
    int a, b, c;
    string directions;
    State *parent;

    State(int _a, int _b, int _c, string _directions)
        : a(_a), b(_b), c(_c), directions(_directions), parent(nullptr) {}

    // Convert state to string format like (a, b, c)
    string to_string() const
    {
        ostringstream oss;
        oss << "(" << a << ", " << b << ", " << c << ")";
        return oss.str();
    }
};

// Creates a new state when pouring from one jug to another
State *pour(State *cur, int fromCap, int toCap,
            int from, int to, char fromName, char toName)
{
    int amount = min(from, toCap - to);
    int newFrom = from - amount;
    int newTo = to + amount;

    // Copy current state values
    int newA = cur->a;
    int newB = cur->b;
    int newC = cur->c;

    // Update source and destination jug values
    if (fromName == 'A')
        newA = newFrom;
    if (fromName == 'B')
        newB = newFrom;
    if (fromName == 'C')
        newC = newFrom;
    if (toName == 'A')
        newA = newTo;
    if (toName == 'B')
        newB = newTo;
    if (toName == 'C')
        newC = newTo;

    // Describe this move
    ostringstream move;
    move << "Pour " << amount << " gallon" << (amount == 1 ? "" : "s")
         << " from " << fromName << " to " << toName
         << ". " << "(" << newA << ", " << newB << ", " << newC << ")";

    // Create and link the new state
    State *newState = new State(newA, newB, newC, move.str());
    newState->parent = cur;
    return newState;
}

// Converts string to integer safely
bool parseInt(const string &s, int &val)
{
    istringstream iss(s);
    iss >> val;
    return !(iss.fail() || !iss.eof());
}

int main(int argc, char *argv[])
{
    // Check if the correct number of arguments is given
    if (argc != 7)
    {
        cout << "Usage: ./waterjugpuzzle <cap A> <cap B> <cap C> <goal A> <goal B> <goal C>" << endl;
        return 0;
    }

    int capA, capB, capC, goalA, goalB, goalC;
    string args[6];
    for (int i = 0; i < 6; i++)
        args[i] = argv[i + 1];

    // Parse and validate jug capacities
    if (!parseInt(args[0], capA))
    {
        cout << "Error: Invalid capacity '" << args[0] << "' for jug A." << endl;
        return 0;
    }
    if (!parseInt(args[1], capB))
    {
        cout << "Error: Invalid capacity '" << args[1] << "' for jug B." << endl;
        return 0;
    }
    if (!parseInt(args[2], capC))
    {
        cout << "Error: Invalid capacity '" << args[2] << "' for jug C." << endl;
        return 0;
    }

    // Check for non-positive jug capacities
    if (capA <= 0)
    {
        cout << "Error: Invalid capacity '" << capA << "' for jug A." << endl;
        return 0;
    }
    if (capB <= 0)
    {
        cout << "Error: Invalid capacity '" << capB << "' for jug B." << endl;
        return 0;
    }
    if (capC <= 0)
    {
        cout << "Error: Invalid capacity '" << capC << "' for jug C." << endl;
        return 0;
    }

    // validate goal values
    if (!parseInt(args[3], goalA))
    {
        cout << "Error: Invalid goal '" << args[3] << "' for jug A." << endl;
        return 0;
    }
    if (!parseInt(args[4], goalB))
    {
        cout << "Error: Invalid goal '" << args[4] << "' for jug B." << endl;
        return 0;
    }
    if (!parseInt(args[5], goalC))
    {
        cout << "Error: Invalid goal '" << args[5] << "' for jug C." << endl;
        return 0;
    }

    // Check for negative goal values
    if (goalA < 0)
    {
        cout << "Error: Invalid goal '" << goalA << "' for jug A." << endl;
        return 0;
    }
    if (goalB < 0)
    {
        cout << "Error: Invalid goal '" << goalB << "' for jug B." << endl;
        return 0;
    }
    if (goalC < 0)
    {
        cout << "Error: Invalid goal '" << goalC << "' for jug C." << endl;
        return 0;
    }

    // Check that goals do not exceed jug capacities
    if (goalA > capA)
    {
        cout << "Error: Goal cannot exceed capacity of jug A." << endl;
        return 0;
    }
    if (goalB > capB)
    {
        cout << "Error: Goal cannot exceed capacity of jug B." << endl;
        return 0;
    }
    if (goalC > capC)
    {
        cout << "Error: Goal cannot exceed capacity of jug C." << endl;
        return 0;
    }

    // Total water in all jugs must equal jug C’s capacity
    if (goalA + goalB + goalC != capC)
    {
        cout << "Error: Total gallons in goal state must be equal to the capacity of jug C." << endl;
        return 0;
    }

    bool **visited = new bool *[capA + 1];
    for (int i = 0; i <= capA; i++)
    {
        visited[i] = new bool[capB + 1];
        fill(visited[i], visited[i] + capB + 1, false);
    }

    queue<State *> q;           // Queue for BFS
    vector<State *> all_states; // Track all created states for cleanup

    // Starting state: jugs A and B are empty, jug C is full
    State *start = new State(0, 0, capC, "Initial state. (" + to_string(0) + ", " + to_string(0) + ", " + to_string(capC) + ")");
    all_states.push_back(start);
    q.push(start);

    State *goal = nullptr; // stores the goal state once found

    // Begin BFS to explore all possible states
    while (!q.empty())
    {
        State *cur = q.front();
        q.pop();

        // Skip already visited states
        if (visited[cur->a][cur->b])
            continue;
        visited[cur->a][cur->b] = true;

        // Stop when goal is reached
        if (cur->a == goalA && cur->b == goalB && cur->c == goalC)
        {
            goal = cur;
            break;
        }

        // Try all 6 possible pouring moves in the required order
        if (cur->c > 0 && cur->a < capA)
        {
            State *s = pour(cur, capC, capA, cur->c, cur->a, 'C', 'A');
            q.push(s);
            all_states.push_back(s);
        }
        if (cur->b > 0 && cur->a < capA)
        {
            State *s = pour(cur, capB, capA, cur->b, cur->a, 'B', 'A');
            q.push(s);
            all_states.push_back(s);
        }
        if (cur->c > 0 && cur->b < capB)
        {
            State *s = pour(cur, capC, capB, cur->c, cur->b, 'C', 'B');
            q.push(s);
            all_states.push_back(s);
        }
        if (cur->a > 0 && cur->b < capB)
        {
            State *s = pour(cur, capA, capB, cur->a, cur->b, 'A', 'B');
            q.push(s);
            all_states.push_back(s);
        }
        if (cur->b > 0 && cur->c < capC)
        {
            State *s = pour(cur, capB, capC, cur->b, cur->c, 'B', 'C');
            q.push(s);
            all_states.push_back(s);
        }
        if (cur->a > 0 && cur->c < capC)
        {
            State *s = pour(cur, capA, capC, cur->a, cur->c, 'A', 'C');
            q.push(s);
            all_states.push_back(s);
        }
    }

    if (!goal)
    {
        cout << "No solution." << endl;
    }
    else
    {
        vector<State *> path;
        // Follow parent pointers back to the start
        for (State *p = goal; p != nullptr; p = p->parent)
            path.push_back(p);
        // Print the path from start to goal
        for (int i = path.size() - 1; i >= 0; i--)
        {
            cout << path[i]->directions << endl;
        }
    }

    // Free memory used by visited array and all states
    for (int i = 0; i <= capA; i++)
        delete[] visited[i];
    delete[] visited;
    for (auto s : all_states)
        delete s;

    return 0;
}
