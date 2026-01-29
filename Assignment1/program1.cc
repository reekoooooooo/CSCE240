// Copyright 2026 Tyrek Long
// program1.cc
// Checks whether a user's prime factorization input is correct.
// Only uses <iostream> and does not use the string class.

#include <iostream>
using std::cin;
using std::cout;
using std::endl;

// tiny helper functions

// helper 1: skip whitespace characters in input
void SkipSpaces() {
  while (cin.good() && (cin.peek() == ' ' || cin.peek() == '\n' ||
                        cin.peek() == '\t' || cin.peek() == '\r')) {
    cin.get();  // eat the whitespace character
  }
}

// helper 2: read an integer from cin (like -605 or 54)
// returns true if successful, false otherwise
bool ReadInt(long long &out) {
  SkipSpaces();                   // ignore spaces first
  if (!cin.good()) return false;  // if input ended / broken, fail

  bool neg = false;  // flag for negative number
  if (cin.peek() == '+' || cin.peek() == '-') {  // check for sign
    neg = (cin.peek() == '-');     // set neg flag if '-'
    cin.get();                     // consume the sign
  }

  // next must be a digit
  if (!(cin.peek() >= '0' && cin.peek() <= '9')) return false;

  // read digits and build number
  long long value = 0;
  while (cin.good() && (cin.peek() >= '0' && cin.peek() <= '9')) {
    int digit = cin.get() - '0';   // convert char digit to int digit
    value = value * 10 + digit;    // shift left and add digit
  }

  out = neg ? -value : value;      // apply sign
  return true;
}

// helper 3: read expected char from input
// returns true if successful, false otherwise
bool ReadChar(char expected) {
  SkipSpaces();                    // ignore spaces
  if (!cin.good()) return false;   // input broken/end
  if (cin.peek() != expected) return false;  // wrong symbol
  cin.get();                       // consume the expected symbol
  return true;
}

// helper 4: check if p is prime
// returns true if p is prime, false otherwise
bool IsPrime(long long p) {
  if (p < 2) return false;         // primes are >= 2
  if (p == 2) return true;         // 2 is prime
  if (p % 2 == 0) return false;    // even numbers > 2 are not prime

  // check odd divisors from 3
  for (long long d = 3; d * d <= p; d += 2) {
    if (p % d == 0) return false;  // found divisor, not prime
  }
  return true;
}

// helper 5: compute base^exp for long long integers
// assumes exp >= 0
long long PowerLL(long long base, long long exp) {
  long long result = 1;            // start result at 1
  for (long long i = 0; i < exp; ++i) {  // multiply base exp times
    result *= base;
  }
  return result;
}

// helper 6: print the correct prime factorization of n
// output format: n = sign * p1^e1 * p2^e2 * ...
// prime factors must be in ascending order
void PrintCorrectFactorization(long long n) {
  long long sign = (n < 0) ? -1 : 1;  // determine sign
  long long m = (n < 0) ? -n : n;     // absolute value

  cout << n << " = " << sign;         // print "n = sign"

  // special case for 1
  if (m == 1) return;

  // trial division for prime factors from 2 upwards
  for (long long p = 2; p * p <= m; ++p) {
    if (m % p == 0) {
      long long e = 0;               // exponent count
      while (m % p == 0) {
        m /= p;
        ++e;
      }
      cout << " * " << p << "^" << e;
    }
  }

  // leftover prime factor
  if (m > 1) {
    cout << " * " << m << "^1";
  }
}

// main program
int main() {
  // read integer on left side of '='
  long long givenInteger;
  if (!ReadInt(givenInteger) || givenInteger == 0) {
    cout << "Invalid input format." << endl;
    return 0;
  }

  // read '='
  if (!ReadChar('=')) {
    cout << "Invalid input format." << endl;
    return 0;
  }

  // read sign (1 or -1)
  long long posNeg;
  if (!ReadInt(posNeg) || (posNeg != 1 && posNeg != -1)) {
    cout << "Invalid input format." << endl;
    return 0;
  }

  // product of what user typed (start with sign)
  long long product = posNeg;

  SkipSpaces();
  if (!cin.good()) {
    cout << "Invalid input format." << endl;
    return 0;
  }

  // handle immediate '?'
  if (cin.peek() == '?') {
    cin.get();  // consume '?'

    long long absN = (givenInteger < 0) ? -givenInteger : givenInteger;
    if (absN != 1) {
      cout << "Invalid input format." << endl;
      return 0;
    }

    if (product == givenInteger) {
      cout << "Correct!" << endl;
    } else {
      cout << "Incorrect. ";
      PrintCorrectFactorization(givenInteger);
      cout << endl;
    }
    return 0;
  }

  // must read at least one "* p^e" chunk and end with '?'
  while (true) {
    if (!ReadChar('*')) {
      cout << "Invalid input format." << endl;
      return 0;
    }

    long long p;
    if (!ReadInt(p) || !IsPrime(p)) {
      cout << "Invalid input format." << endl;
      return 0;
    }

    if (!ReadChar('^')) {
      cout << "Invalid input format." << endl;
      return 0;
    }

    long long e;
    if (!ReadInt(e) || e <= 0) {
      cout << "Invalid input format." << endl;
      return 0;
    }

    product *= PowerLL(p, e);

    SkipSpaces();
    if (!cin.good()) {
      cout << "Invalid input format." << endl;
      return 0;
    }

    if (cin.peek() == '?') {
      cin.get();  // consume '?'
      break;
    }
  }

  SkipSpaces();

  if (product == givenInteger) {
    cout << "Correct!" << endl;
  } else {
    cout << "Incorrect. ";
    PrintCorrectFactorization(givenInteger);
    cout << endl;
  }

  return 0;
}
