// 🧮 **Program 1: Fibonacci (Recursive Approach)**
#include <iostream>
#include <chrono>
using namespace std;

/*
----------------------------------------------
Program: Fibonacci Series using Recursion
Purpose: To calculate the nth Fibonacci number
         and count the number of recursive calls
         (step count) made during computation.
----------------------------------------------
Time Complexity: O(2^n)
Space Complexity: O(n) (due to recursive call stack)
----------------------------------------------
*/

// Global variable to count steps (number of function calls)
long long stepCount = 0;

/*
 * Function: fibonacciRecursive
 * ----------------------------
 * Recursively computes the nth Fibonacci number.
 * Each function call increments the global step counter.
 *
 * Parameters:
 *     n - The term number to calculate.
 *
 * Returns:
 *     The nth Fibonacci number.
 */
long long fibonacciRecursive(int n) {
    stepCount++;  // Count each call as a computational step

    // Base cases: Fib(0) = 0, Fib(1) = 1
    if (n <= 1)
        return n;

    // Recursive formula: F(n) = F(n-1) + F(n-2)
    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
}

/*
 * Function: main
 * --------------
 * The main driver function that:
 *  1. Takes input for 'n'.
 *  2. Calls the recursive Fibonacci function.
 *  3. Measures execution time.
 *  4. Prints the Fibonacci value, step count, and time.
 */
int main() {
    int n;
    cout << "Enter the term number (n): ";
    cin >> n;

    stepCount = 0; // Reset step counter before computation

    // Start measuring execution time
    auto start = chrono::high_resolution_clock::now();

    // Compute Fibonacci recursively
    long long result = fibonacciRecursive(n);

    // End time measurement
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;

    // Display results
    cout << "\n----- Recursive Approach -----\n";
    cout << "Fibonacci(" << n << ") = " << result << endl;
    cout << "Step Count (Number of recursive calls): " << stepCount << endl;
    cout << "Execution Time: " << duration.count() << " ms" << endl;

    return 0;
}

//Program 2: Fibonacci (Iterative Approach)**
#include <iostream>
#include <chrono
using namespace std;

/*
----------------------------------------------
Program: Fibonacci Series using Iteration
Purpose: To calculate the nth Fibonacci number
         and count the number of loop iterations
         (step count) during computation.
----------------------------------------------
Time Complexity: O(n)
Space Complexity: O(1)
----------------------------------------------
*/

/*
 * Function: fibonacciIterative
 * ----------------------------
 * Calculates the nth Fibonacci number using iteration.
 * Each loop iteration is counted as one computational step.
 *
 * Parameters:
 *     n          - The term number to calculate.
 *     stepCount  - Reference variable used to store
 *                  the number of loop iterations (steps).
 *
 * Returns:
 *     The nth Fibonacci number.
 */
long long fibonacciIterative(int n, long long &stepCount) {
    // Base cases: Fib(0) = 0, Fib(1) = 1
    if (n <= 1) return n;

    // Initialize the first two Fibonacci numbers
    long long a = 0, b = 1, c;

    // Iteratively calculate Fibonacci numbers up to 'n'
    for (int i = 2; i <= n; i++) {
        stepCount++;  // Count each iteration as a step
        c = a + b;    // Calculate next Fibonacci term
        a = b;        // Update previous terms
        b = c;
    }

    return b; // Final value is Fibonacci(n)
}

/*
 * Function: main
 * --------------
 * The main driver function that:
 *  1. Takes input for 'n'.
 *  2. Calls the iterative Fibonacci function.
 *  3. Measures execution time.
 *  4. Prints the Fibonacci value, step count, and time.
 */
int main() {
    int n;
    cout << "Enter the term number (n): ";
    cin >> n;

    long long stepCount = 0; // Step counter variable

    // Start measuring execution time
    auto start = chrono::high_resolution_clock::now();

    // Compute Fibonacci iteratively
    long long result = fibonacciIterative(n, stepCount);

    // End time measurement
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;

    // Display results
    cout << "\n----- Iterative Approach -----\n";
    cout << "Fibonacci(" << n << ") = " << result << endl;
    cout << "Step Count (Number of iterations): " << stepCount << endl;
    cout << "Execution Time: " << duration.count() << " ms" << endl;

    return 0;
}
// THEORY (for Viva Preparation)**

// **1. What is the Fibonacci Series?**

// * The Fibonacci series is a sequence of numbers where:

//   ```
//   F(0) = 0, F(1) = 1
//   F(n) = F(n-1) + F(n-2) for n ≥ 2
//   ```
// * Example: `0, 1, 1, 2, 3, 5, 8, 13, 21, 34, …`

// ---

// ### ⚙️ **2. Recursive Approach Explanation**

// * The recursive method directly applies the mathematical definition.
// * Each term calls two smaller Fibonacci computations.
// * The process continues until it reaches base cases (0 and 1).

// **Formula used:**

// ```
// F(n) = F(n-1) + F(n-2)
// ```

// **Disadvantages:**

// * It performs many redundant calculations.
// * Has exponential time complexity: **O(2ⁿ)**.
// * Uses **extra memory** for function calls (recursion stack).

// ---

// ### 🔁 **3. Iterative Approach Explanation**

// * Uses a loop to calculate Fibonacci numbers.
// * Starts from the base cases and builds up.
// * No redundant calculations.
// * Very efficient compared to recursion.

// **Algorithm:**

// 1. Initialize `a = 0`, `b = 1`.
// 2. Loop from `2` to `n`.
// 3. Compute `c = a + b`.
// 4. Update `a = b`, `b = c`.

// **Time Complexity:** O(n)
// **Space Complexity:** O(1)

// ---

// ### 🧮 **4. Step Count Concept**

// * **Step count** means the number of operations (or calls/iterations) required to compute the nth Fibonacci number.
// * Recursive approach → Step count = number of function calls.
// * Iterative approach → Step count = number of loop iterations.

// ---

// ### ⚡ **5. Comparison Table**

// | Feature                | Recursive              | Iterative            |
// | ---------------------- | ---------------------- | -------------------- |
// | Implementation         | Simple but inefficient | Efficient and faster |
// | Time Complexity        | O(2ⁿ)                  | O(n)                 |
// | Space Complexity       | O(n)                   | O(1)                 |
// | Redundant Calculations | Yes                    | No                   |
// | Step Count             | Very large             | Small                |
// | Suitable for           | Small n                | Large n              |

// ---

// ### 💡 **6. Output Example**

// For input `n = 10`:

// **Recursive Output:**

// ```
// Fibonacci(10) = 55
// Step Count (Recursive Calls): 177
// Execution Time: 0.0412 ms
// ```

// **Iterative Output:**

// ```
// Fibonacci(10) = 55
// Step Count (Iterations): 9
// Execution Time: 0.0021 ms
// ```

// ---

// ## 🎯 **VIVA QUESTIONS & ANSWERS**

// | Question                                                                 | Answer                                                                                                                                        |
// | ------------------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------- |
// | **Q1. What is recursion?**                                               | Recursion is a process where a function calls itself to solve smaller subproblems of a larger problem.                                        |
// | **Q2. Why is recursion slower than iteration?**                          | Because recursion involves multiple function calls and stack memory usage, while iteration uses simple loops.                                 |
// | **Q3. What is the base condition in recursion?**                         | The base condition stops the recursion, preventing infinite calls (e.g., `if (n <= 1) return n;`).                                            |
// | **Q4. What are the time and space complexities of recursive Fibonacci?** | Time Complexity = O(2ⁿ), Space Complexity = O(n).                                                                                             |
// | **Q5. What are the time and space complexities of iterative Fibonacci?** | Time Complexity = O(n), Space Complexity = O(1).                                                                                              |
// | **Q6. What is the purpose of the step counter?**                         | It helps analyze how many computational steps or function calls are made to compute the result.                                               |
// | **Q7. Which approach is more efficient? Why?**                           | The iterative approach is more efficient because it eliminates redundant calculations and uses less memory.                                   |
// | **Q8. Can recursion be optimized?**                                      | Yes, by using **Memoization** or **Dynamic Programming**, we can store previous results and avoid recomputation.                              |
// | **Q9. What is a recursive tree?**                                        | It’s a diagram representing the recursive calls made by a function — helps visualize overlapping subproblems.                                 |
// | **Q10. Where is recursion mainly used?**                                 | Recursion is used in problems like factorial, Fibonacci, tree traversals, graph algorithms, and divide-and-conquer methods (like Merge Sort). |