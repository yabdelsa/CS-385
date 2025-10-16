/*******************************************************************************
 * Name        : sieve.cpp
 * Author      : Yahia Abdelsalam
 * Date        : Septmeber 17, 2025
 * Description : Sieve of Eratosthenes
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System
 ******************************************************************************/
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

class PrimesSieve
{
public:
    PrimesSieve(int limit);

    ~PrimesSieve()
    {
        delete[] is_prime_;
    }

    void display_primes() const;

private:
    // Instance variables
    bool *const is_prime_;
    const int limit_;
    int num_primes_, max_prime_;

    // Method declarations
    void sieve();
    static int num_digits(int num);
};

PrimesSieve::PrimesSieve(int limit) : is_prime_{new bool[limit + 1]}, limit_{limit}
{
    sieve();
}

void PrimesSieve::display_primes() const
{
    // TODO: write code to display the primes in the format specified in the
    // requirements document.
    cout << "Number of primes found: " << num_primes_ << endl;
    cout << "Primes up to " << limit_ << ":" << endl;

    const int max_prime_width = num_digits(max_prime_);
    const int primes_per_row = 80 / (max_prime_width + 1);

    if (num_primes_ <= primes_per_row)
    {
        // One line: just print normally with spaces
        for (int i = 2; i <= limit_; i++)
        {
            if (is_prime_[i])
            {
                cout << i;
                if (i != max_prime_)
                {
                    cout << " ";
                }
            }
        }
        cout << endl;
    }
    else
    {
        // Multiple lines: right aligned with setw
        int primes_printed = 0;
        for (int i = 2; i <= limit_; i++)
        {
            if (is_prime_[i])
            {
                cout << setw(max_prime_width) << i;
                primes_printed++;

                if (primes_printed % primes_per_row == 0 || i == max_prime_)
                {
                    cout << endl;
                }
                else
                {
                    cout << " ";
                }
            }
        }
    }
}
void PrimesSieve::sieve()
{
    // TODO: write sieve algorithm
    // All instance variables must be initialized by the end of this method.
    // Mark all numbers as prime initially
    for (int i = 2; i <= limit_; i++)
    {
        is_prime_[i] = true;
    }

    // Cross out multiples (Sieve of Eratosthenes)
    for (int i = 2; i <= sqrt(limit_); i++)
    {
        if (is_prime_[i])
        {
            for (int j = i * i; j <= limit_; j += i)
            {
                is_prime_[j] = false;
            }
        }
    }

    // Count primes and track max_prime_
    num_primes_ = 0;
    max_prime_ = 2;
    for (int i = 2; i <= limit_; i++)
    {
        if (is_prime_[i])
        {
            num_primes_++;
            max_prime_ = i;
        }
    }
}

int PrimesSieve::num_digits(int num)
{
    // TODO: write code to determine how many digits are in an integer
    // Hint: No strings are needed. Keep dividing by 10.
    int digits = 0;
    while (num > 0)
    {
        digits++;
        num /= 10;
    }
    return digits;
}

int main()
{
    cout << "**************************** " << "Sieve of Eratosthenes" << " ****************************" << endl;
    cout << "Search for primes up to: ";
    string limit_str;
    cin >> limit_str;
    int limit;

    // Use stringstream for conversion. Don't forget to #include <sstream>
    istringstream iss(limit_str);

    // Check for error.
    if (!(iss >> limit))
    {
        cerr << "Error: Input is not an integer." << endl;
        return 1;
    }
    if (limit < 2)
    {
        cerr << "Error: Input must be an integer >= 2." << endl;
        return 1;
    }

    // TODO: write code that uses your class to produce the desired output.
    PrimesSieve sieve(limit);
    cout << endl;
    sieve.display_primes();

    return 0;
}
