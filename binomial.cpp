#include <iostream>
#include <vector>
using namespace std;

/*
=====================================================================
Program: Generate Binomial Coefficients using Dynamic Programming
=====================================================================

Problem Statement:
------------------
Write a program to generate all binomial coefficients C(n, r)
for 0 ≤ r ≤ n using the Dynamic Programming approach.

Mathematical Formula:
    C(n, r) = n! / (r! * (n - r)!)

Recursive Relation:
    C(n, r) = C(n-1, r-1) + C(n-1, r)
Base Conditions:
    C(n, 0) = C(n, n) = 1

Approach:
---------
Instead of computing factorials (which is costly), we use 
Dynamic Programming (Pascal’s Triangle method) to compute 
C(n, r) efficiently.

We store results in a 2D DP table:
    dp[i][j] = C(i, j)

---------------------------------------------------------------------
Time Complexity:  O(n²)
Space Complexity: O(n²)
---------------------------------------------------------------------
*/

int binomialCoeff(int n, int r) {
    // Create a 2D DP table to store values of C(i, j)
    vector<vector<int>> dp(n + 1, vector<int>(r + 1, 0));

    // Calculate C(n, r) using bottom-up DP
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= min(i, r); j++) {
            if (j == 0 || j == i)
                dp[i][j] = 1; // Base case
            else
                dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j];
        }
    }

    return dp[n][r];
}

int main() {
    int n, r;
    cout << "Enter n (row number): ";
    cin >> n;
    cout << "Enter r (column number): ";
    cin >> r;

    cout << "\nC(" << n << ", " << r << ") = " << binomialCoeff(n, r) << endl;

    // Generate Pascal’s Triangle for all values up to n
    cout << "\nPascal’s Triangle up to row " << n << ":\n";
    vector<vector<int>> C(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i)
                C[i][j] = 1;
            else
                C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
            cout << C[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}

/*
=====================================================================
                        📘 THEORY AND EXPLANATION
=====================================================================

🔹 BINOMIAL COEFFICIENT:
-------------------------
The Binomial Coefficient C(n, r) (also written as “n choose r”)
represents the number of ways to choose r elements out of n.

Mathematically:
    C(n, r) = n! / (r! * (n - r)!)

Example:
    C(5, 2) = 10
    (Possible pairs choosing 2 elements from 5)

---------------------------------------------------------------------
🔹 RECURSIVE RELATION:
----------------------
The binomial coefficients follow this recurrence relation:
    C(n, r) = C(n-1, r-1) + C(n-1, r)

Explanation:
- To form a group of r items from n items:
  → Either include the nth item → C(n-1, r-1)
  → Or exclude the nth item → C(n-1, r)
- Hence, total = sum of both.

Base Conditions:
    C(n, 0) = 1
    C(n, n) = 1

---------------------------------------------------------------------
🔹 PASCAL’S TRIANGLE (Dynamic Programming Representation):
----------------------------------------------------------
C(n, r) values can be arranged in Pascal’s Triangle as follows:

Row 0:               1  
Row 1:              1 1  
Row 2:             1 2 1  
Row 3:            1 3 3 1  
Row 4:           1 4 6 4 1  
Row 5:          1 5 10 10 5 1  

Each number is sum of the two numbers directly above it:
   C(n, r) = C(n-1, r-1) + C(n-1, r)

---------------------------------------------------------------------
🔹 ALGORITHM (Dynamic Programming)
----------------------------------
1️⃣ Create a 2D table C[n+1][r+1]
2️⃣ Initialize base cases:
      C[i][0] = 1  and  C[i][i] = 1
3️⃣ Fill rest of the entries using the recursive formula:
      C[i][j] = C[i-1][j-1] + C[i-1][j]
4️⃣ Return C[n][r] as the result.

---------------------------------------------------------------------
🔹 TIME AND SPACE COMPLEXITY:
------------------------------
Time Complexity:
   - We compute all entries of the DP table up to (n × r)
   ⇒ O(n × r)
   - For full Pascal triangle: O(n²)

Space Complexity:
   - 2D array of size (n+1) × (r+1)
   ⇒ O(n × r)
   - Can be optimized to O(r) using a 1D array since each row
     depends only on the previous one.

---------------------------------------------------------------------
🔹 SPACE OPTIMIZATION (Optional)
--------------------------------
We can reduce space from O(n×r) to O(r) using a 1D array:

For each row i:
    for j = min(i, r) down to 1:
        C[j] = C[j] + C[j-1]

---------------------------------------------------------------------
🔹 EXAMPLE:
------------
Input:
   n = 5, r = 2

Computation:
   C(5, 2) = C(4, 1) + C(4, 2)
            = 4 + 6 = 10

Output:
   C(5, 2) = 10

Pascal’s Triangle up to row 5:
   1
   1 1
   1 2 1
   1 3 3 1
   1 4 6 4 1
   1 5 10 10 5 1

---------------------------------------------------------------------
🔹 USES OF BINOMIAL COEFFICIENT:
--------------------------------
✅ In combinatorics (nCr = number of combinations)
✅ In binomial expansion: (a + b)^n = Σ C(n, r) * a^(n-r) * b^r
✅ In probability and statistics
✅ In Pascal’s Triangle generation

---------------------------------------------------------------------
🔹 COMMON VIVA QUESTIONS:
-------------------------
Q1. What is a binomial coefficient?
    → Number of ways to choose r elements out of n distinct items.

Q2. State the recursive relation for C(n, r).
    → C(n, r) = C(n-1, r-1) + C(n-1, r)

Q3. What are the base conditions?
    → C(n, 0) = 1 and C(n, n) = 1

Q4. Why do we use dynamic programming?
    → To avoid recomputation of overlapping subproblems in recursion.

Q5. What is the time complexity of this algorithm?
    → O(n²)

Q6. Can we optimize space usage?
    → Yes, using a 1D array, space can be reduced to O(r).

Q7. What is Pascal’s Triangle?
    → A triangular arrangement of binomial coefficients.

---------------------------------------------------------------------
🔹 FINAL SUMMARY:
-----------------
- Method: Dynamic Programming (Bottom-Up)
- Formula: C(n, r) = C(n-1, r-1) + C(n-1, r)
- Time Complexity: O(n²)
- Space Complexity: O(n²)
- Optimized Space: O(r)
- Output: Binomial Coefficients up to row n
=====================================================================
*/
