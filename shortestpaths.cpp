/*******************************************************************************
 * Name : shortestpaths.cpp
 * Author : Yahia Abdelsalam
 * Date : 12/1/2025
 * Pledge : I pledge my honor that I have abided by the Stevens Honor System
 ******************************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <cctype>

using namespace std;

int vertexCount = 0;                          // Total number of vertices in the graph
const long INF = numeric_limits<long>::max(); // Infinity value for no path

// Free all 3 matrices safely
void freeAllMatrices(long **dist, long **shortest, long **mid)
{
  if (vertexCount <= 0)
    return;

  if (dist != nullptr)
  {
    for (int i = 0; i < vertexCount; i++)
    {
      delete[] dist[i];
    }
    delete[] dist;
  }
  if (shortest != nullptr)
  {
    for (int i = 0; i < vertexCount; i++)
    {
      delete[] shortest[i];
    }
    delete[] shortest;
  }
  if (mid != nullptr)
  {
    for (int i = 0; i < vertexCount; i++)
    {
      delete[] mid[i];
    }
    delete[] mid;
  }
}

// Count digits in a number (used for formatting the table)
int countDigits(long x)
{
  if (x == 0)
    return 1;
  if (x < 0)
    x = -x;
  int c = 0;
  while (x > 0)
  {
    x /= 10;
    c++;
  }
  return c;
}

// Print any matrix in table form
void printMatrix(long **const matrix, const string &title, const bool showLetters = false)
{
  cout << title << endl;

  long biggest = 0;
  for (int i = 0; i < vertexCount; i++)
  {
    for (int j = 0; j < vertexCount; j++)
    {
      if (matrix[i][j] < INF && matrix[i][j] > biggest)
      {
        biggest = matrix[i][j];
      }
    }
  }

  long compareVal = showLetters ? biggest : max(static_cast<long>(vertexCount), biggest);
  int width = countDigits(compareVal);

  // Print column headers (A, B, C, ...)
  cout << " ";
  for (int j = 0; j < vertexCount; j++)
  {
    cout << setw(width + 1) << char('A' + j);
  }
  cout << endl;

  // Print each row
  for (int i = 0; i < vertexCount; i++)
  {
    cout << char('A' + i);
    for (int j = 0; j < vertexCount; j++)
    {
      cout << " " << setw(width);
      if (matrix[i][j] == INF)
      {
        cout << "-"; // dash for infinity
      }
      else if (showLetters)
      {
        cout << char(matrix[i][j] + 'A'); // letter for intermediate vertex
      }
      else
      {
        cout << matrix[i][j]; // normal number
      }
    }
    cout << endl;
  }
  cout << endl;
}

// Check if a vertex string is valid: one capital letter in range A..(A+vertexCount-1)
bool checkVertex(const string &text, char &letter, int &index)
{
  if (text.size() != 1)
    return false;
  letter = text[0];
  if (letter < 'A' || letter >= 'A' + vertexCount)
    return false;
  index = letter - 'A';
  return true;
}

// Check if weight is a valid positive integer
bool checkWeight(const string &text, long &value)
{
  if (text.empty())
    return false;
  for (char c : text)
  {
    if (!isdigit(static_cast<unsigned char>(c)))
      return false;
  }
  try
  {
    value = stol(text);
    if (value <= 0)
      return false;
    return true;
  }
  catch (...)
  {
    return false;
  }
}

// Build the shortest path using recursion and the intermediate matrix
void buildPath(int start, int end, long **midMatrix, vector<int> &path)
{
  if (start == end)
  {
    path.push_back(start);
    return;
  }
  if (midMatrix[start][end] == INF)
  {
    // No intermediate vertex, direct step
    path.push_back(start);
    if (start != end)
    {
      path.push_back(end);
    }
    return;
  }
  int middle = static_cast<int>(midMatrix[start][end]);
  buildPath(start, middle, midMatrix, path);
  path.pop_back(); // avoid repeating the middle vertex
  buildPath(middle, end, midMatrix, path);
}

int main(int argc, const char *argv[])
{
  // Pointers to matrices (set to nullptr first)
  long **dist = nullptr;
  long **shortest = nullptr;
  long **mid = nullptr;

  // Check command line arguments
  if (argc != 2)
  {
    cout << "Usage: " << argv[0] << " <filename>" << endl;
    return 1;
  }

  // Try to open the file
  ifstream file(argv[1]);
  if (!file)
  {
    cout << "Error: Cannot open file '" << argv[1] << "'." << endl;
    return 1;
  }

  string line;
  unsigned int lineNum = 1;

  // Read first line: number of vertices
  if (!getline(file, line))
  {
    cout << "Error: Invalid number of vertices '' on line 1." << endl;
    return 1;
  }

  string textVertices;
  {
    istringstream iss(line);
    iss >> textVertices;
  }

  try
  {
    long number = stol(textVertices);
    if (number < 1 || number > 26)
      throw 0;
    vertexCount = static_cast<int>(number);
  }
  catch (...)
  {
    cout << "Error: Invalid number of vertices '" << textVertices
         << "' on line 1." << endl;
    return 1;
  }

  // Allocate matrices now that we know vertexCount
  dist = new long *[vertexCount];
  shortest = new long *[vertexCount];
  mid = new long *[vertexCount];

  for (int i = 0; i < vertexCount; i++)
  {
    dist[i] = new long[vertexCount];
    shortest[i] = new long[vertexCount];
    mid[i] = new long[vertexCount];
  }

  // Initialize matrices
  for (int i = 0; i < vertexCount; i++)
  {
    for (int j = 0; j < vertexCount; j++)
    {
      if (i == j)
      {
        dist[i][j] = 0;
      }
      else
      {
        dist[i][j] = INF;
      }
      shortest[i][j] = dist[i][j];
      mid[i][j] = INF; // no intermediate vertex yet
    }
  }

  // Read each edge line
  lineNum = 2;
  while (getline(file, line))
  {
    istringstream iss(line);
    vector<string> parts;
    string tmp;
    while (iss >> tmp)
    {
      parts.push_back(tmp);
    }

    // Each edge line must have exactly 3 items
    if (parts.size() != 3)
    {
      cout << "Error: Invalid edge data '" << line
           << "' on line " << lineNum << "." << endl;
      freeAllMatrices(dist, shortest, mid);
      return 1;
    }

    string startStr = parts[0];
    string endStr = parts[1];
    string weightStr = parts[2];

    char startLetter, endLetter;
    int startIdx, endIdx;

    // Check starting vertex
    if (!checkVertex(startStr, startLetter, startIdx))
    {
      char last = 'A' + vertexCount - 1;
      cout << "Error: Starting vertex '" << startStr
           << "' on line " << lineNum
           << " is not among valid values A-" << last << "." << endl;
      freeAllMatrices(dist, shortest, mid);
      return 1;
    }

    // Check ending vertex
    if (!checkVertex(endStr, endLetter, endIdx))
    {
      char last = 'A' + vertexCount - 1;
      cout << "Error: Ending vertex '" << endStr
           << "' on line " << lineNum
           << " is not among valid values A-" << last << "." << endl;
      freeAllMatrices(dist, shortest, mid);
      return 1;
    }

    // Check weight
    long weightVal;
    if (!checkWeight(weightStr, weightVal))
    {
      cout << "Error: Invalid edge weight '" << weightStr
           << "' on line " << lineNum << "." << endl;
      freeAllMatrices(dist, shortest, mid);
      return 1;
    }

    // Store or overwrite the edge
    dist[startIdx][endIdx] = weightVal;
    shortest[startIdx][endIdx] = weightVal;
    mid[startIdx][endIdx] = INF; // direct edge, no middle vertex

    lineNum++;
  }
  file.close();

  // Print original distance matrix
  printMatrix(dist, "Distance matrix:");

  // Floyd–Warshall algorithm to find shortest paths
  for (int k = 0; k < vertexCount; k++)
  {
    for (int i = 0; i < vertexCount; i++)
    {
      if (shortest[i][k] == INF)
        continue;
      for (int j = 0; j < vertexCount; j++)
      {
        if (shortest[k][j] == INF)
          continue;
        long newDist = shortest[i][k] + shortest[k][j];
        if (newDist < shortest[i][j])
        {
          shortest[i][j] = newDist;
          mid[i][j] = k;
        }
      }
    }
  }

  // Print matrices after running Floyd–Warshall
  printMatrix(shortest, "Path lengths:");
  printMatrix(mid, "Intermediate vertices:", true);

  // Print shortest paths for every pair of vertices
  for (int i = 0; i < vertexCount; i++)
  {
    for (int j = 0; j < vertexCount; j++)
    {
      char from = 'A' + i;
      char to = 'A' + j;
      long distVal = shortest[i][j];

      cout << from << " -> " << to << ", distance: ";
      if (distVal == INF)
      {
        cout << "infinity, path: none" << endl;
      }
      else
      {
        cout << distVal << ", path: ";
        vector<int> path;
        buildPath(i, j, mid, path);
        for (size_t idx = 0; idx < path.size(); idx++)
        {
          if (idx > 0)
            cout << " -> ";
          cout << char('A' + path[idx]);
        }
        cout << endl;
      }
    }
  }

  // Free memory at normal end
  freeAllMatrices(dist, shortest, mid);

  return 0;
}
