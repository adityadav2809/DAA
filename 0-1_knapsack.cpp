#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
---------------------------------------------------------------
Program: 0/1 Knapsack Problem (Dynamic Programming Approach)
---------------------------------------------------------------
Problem Statement:
Given 'n' items, each with a weight and a profit (value), and a knapsack
with maximum capacity 'W', determine the maximum profit that can be 
obtained by selecting items such that:
    - Each item can be chosen at most once (0/1 choice)
    - Total weight does not exceed W

Approach:
Use Dynamic Programming (Bottom-Up Tabulation)

DP Relation:
    dp[i][w] = maximum profit using first 'i' items and capacity 'w'

Recurrence:
    dp[i][w] = dp[i-1][w]                      // exclude item i
    dp[i][w] = max(dp[i][w], profit[i-1] + dp[i-1][w - weight[i-1]])  // include item i
---------------------------------------------------------------
Time Complexity:  O(n * W)
Space Complexity: O(n * W)
---------------------------------------------------------------
*/

// Function to solve 0/1 Knapsack problem using DP
int knapsackDP(int W, vector<int> &weight, vector<int> &value, int n) {
    // Create DP table: (n+1) x (W+1)
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Fill the table in bottom-up manner
    for (int i = 1; i <= n; i++) {         // loop for items
        for (int w = 1; w <= W; w++) {     // loop for capacity
            if (weight[i - 1] <= w) {
                // Include or Exclude item i-1
                dp[i][w] = max(
                    value[i - 1] + dp[i - 1][w - weight[i - 1]],
                    dp[i - 1][w]
                );
            } else {
                // Cannot include item i-1
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // dp[n][W] stores the maximum profit
    return dp[n][W];
}

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;

    cout << "Enter capacity of knapsack: ";
    cin >> W;

    vector<int> weight(n), value(n);
    cout << "Enter weight and profit for each item:\n";
    for (int i = 0; i < n; i++) {
        cout << "Item " << i + 1 << " (weight profit): ";
        cin >> weight[i] >> value[i];
    }

    int maxProfit = knapsackDP(W, weight, value, n);

    cout << "\nMaximum Profit (using Dynamic Programming) = " << maxProfit << endl;

    return 0;
}

/*
=====================================================================
                     📘 THEORY AND EXPLANATION
=====================================================================

🔹 PROBLEM DESCRIPTION:
-----------------------
We have 'n' items, each with:
   - weight[i]: the weight of item i
   - value[i]:  the profit or value of item i
And we have a knapsack of capacity 'W'.

We must select items such that:
   - The total weight ≤ W
   - The total profit is maximized
   - Each item can be taken either 0 or 1 time (no fractions)

This is the famous **0/1 Knapsack Problem**.

---------------------------------------------------------------------
🔹 APPROACH: DYNAMIC PROGRAMMING (BOTTOM-UP)
---------------------------------------------------------------------
We use a 2D DP table `dp[i][w]` where:
   - i = number of items considered (1 to n)
   - w = capacity (1 to W)

Meaning of dp[i][w]:
   "The maximum profit obtainable using the first i items 
    with knapsack capacity w."

---------------------------------------------------------------------
🔹 RECURSIVE RELATION:
---------------------------------------------------------------------
If the weight of the current item ≤ current capacity (w):
   We can either include or exclude the item:
      dp[i][w] = max(
         value[i-1] + dp[i-1][w - weight[i-1]],   // include item
         dp[i-1][w]                               // exclude item
      )

Else, if weight[i-1] > w:
   We cannot include the item:
      dp[i][w] = dp[i-1][w]

The base case:
   dp[0][w] = 0  (no items → no profit)
   dp[i][0] = 0  (zero capacity → no profit)

---------------------------------------------------------------------
🔹 EXAMPLE:
---------------------------------------------------------------------
Input:
   n = 4, W = 8
   weights = {1, 3, 4, 5}
   values  = {20, 30, 40, 50}

DP Table Formation (conceptually):
   Each cell dp[i][w] stores the best profit for i items and capacity w.

Result:
   dp[4][8] = 90  (maximum profit)

---------------------------------------------------------------------
🔹 OUTPUT EXPLANATION:
---------------------------------------------------------------------
For above example:
   Items chosen = 2 (w=3, v=30) and 4 (w=5, v=50)
   Total weight = 3 + 5 = 8
   Total profit = 30 + 50 = 90

---------------------------------------------------------------------
🔹 TIME AND SPACE COMPLEXITY:
---------------------------------------------------------------------
Time Complexity:
   - Two nested loops: O(n × W)

Space Complexity:
   - DP table of size (n+1) × (W+1): O(n × W)

Optimization (optional):
   - Use 1D DP array to reduce space to O(W)

---------------------------------------------------------------------
🔹 DIFFERENCE: 0/1 KNAPSACK vs FRACTIONAL KNAPSACK
---------------------------------------------------------------------
| Feature               | 0/1 Knapsack (DP)  | Fractional Knapsack (Greedy) |
|------------------------|--------------------|-------------------------------|
| Item selection         | Whole only (0 or 1)| Fractional allowed            |
| Approach               | Dynamic Programming| Greedy Method                 |
| Time Complexity        | O(n × W)           | O(n log n)                    |
| Space Complexity       | O(n × W)           | O(n)                          |
| Optimal Strategy       | DP only            | Greedy works perfectly        |

---------------------------------------------------------------------
🔹 WHY GREEDY FAILS HERE:
---------------------------------------------------------------------
The greedy choice (taking item with best value/weight ratio) 
doesn't always produce the global optimum, because you cannot 
take fractional parts of items.

Example:
   Items = [(value=60, weight=10), (value=100, weight=20), (value=120, weight=30)]
   Capacity = 50
   Greedy chooses by ratio and gets total = 240
   But if 0/1 constraint → optimal total = 220.

---------------------------------------------------------------------
🔹 DYNAMIC PROGRAMMING CHARACTERISTICS:
---------------------------------------------------------------------
1. **Optimal Substructure:**
   Optimal solution of the problem can be constructed from 
   optimal solutions of its subproblems.

2. **Overlapping Subproblems:**
   Same subproblems are solved multiple times.

3. **Bottom-Up Solution:**
   We build the table iteratively to avoid recomputation.

---------------------------------------------------------------------
🔹 COMMON VIVA QUESTIONS:
---------------------------------------------------------------------
Q1. What is the objective of 0/1 Knapsack?
    → To maximize profit under a weight constraint.

Q2. What is the meaning of dp[i][w]?
    → Maximum profit using first i items and capacity w.

Q3. Why is this problem called "0/1"?
    → Because each item can only be taken or left (no fractions).

Q4. What is the time complexity?
    → O(n × W)

Q5. Can we use recursion for knapsack?
    → Yes, but recursion without DP causes exponential time (O(2ⁿ)).

Q6. Why do we prefer DP over recursion?
    → DP stores previous results and avoids recomputation.

Q7. What is space optimization?
    → Using a 1D array of size W+1 instead of 2D, reducing space to O(W).

---------------------------------------------------------------------
🔹 FINAL SUMMARY:
---------------------------------------------------------------------
- Method: Dynamic Programming
- Type: Optimization Problem
- Time Complexity: O(n × W)
- Space Complexity: O(n × W)
- Key Concept: Build solution bottom-up from smaller subproblems
- Output: Maximum achievable profit under weight constraint
=====================================================================
*/


#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

/*
======================================================================
Program: 0/1 Knapsack Problem using Branch and Bound Strategy
======================================================================

Problem Statement:
------------------
Given 'n' items, each with a weight and profit (value), and a knapsack
with capacity 'W'. We must find the maximum profit achievable by selecting
a subset of these items such that:
   - Each item can either be included or excluded (0 or 1 choice)
   - Total weight ≤ W

----------------------------------------------------------------------
Concept:
--------
Unlike Dynamic Programming, which builds all subproblems,
Branch and Bound explores the solution space using a decision tree,
and "bounds" (cuts off) branches that cannot yield a better solution.

This is much faster than brute force for many cases, because we avoid
exploring non-promising paths.

----------------------------------------------------------------------
Steps:
------
1. Sort items by decreasing value/weight ratio.
2. Use a priority queue (max-heap) to explore nodes with highest bound first.
3. Each node represents a decision level (item index), total profit, and weight.
4. The bound (upper limit) of a node estimates the best possible profit from
   that node onward. If the bound ≤ current max profit, we can prune that node.

----------------------------------------------------------------------
Key Idea:
---------
Bound = current profit + (remaining capacity × next item’s value/weight ratio)
This assumes we can take fractional part of next item for estimation.

----------------------------------------------------------------------
Time Complexity:  O(n log n) average (depends on pruning efficiency)
Space Complexity: O(n)
----------------------------------------------------------------------
*/

// Structure to store item details
struct Item {
    int weight;
    int value;
    double ratio; // value-to-weight ratio
};

// Node structure for Branch and Bound tree
struct Node {
    int level;       // current item index
    int profit;      // total profit so far
    int weight;      // total weight so far
    double bound;    // upper bound of max profit achievable
};

// Comparator for sorting items (by descending value/weight ratio)
bool cmp(Item a, Item b) {
    return a.ratio > b.ratio;
}

// Function to calculate upper bound of a node
double bound(Node u, int n, int W, vector<Item> &arr) {
    if (u.weight >= W)
        return 0; // cannot add more items

    double profit_bound = u.profit;
    int j = u.level + 1;
    int totweight = u.weight;

    // Add items until capacity allows
    while (j < n && totweight + arr[j].weight <= W) {
        totweight += arr[j].weight;
        profit_bound += arr[j].value;
        j++;
    }

    // Take fractional part of the next item (for estimation)
    if (j < n)
        profit_bound += (W - totweight) * arr[j].ratio;

    return profit_bound;
}

// Branch and Bound algorithm for 0/1 Knapsack
int knapsackBranchBound(int W, vector<Item> &arr, int n) {
    // Sort items by value/weight ratio
    sort(arr.begin(), arr.end(), cmp);

    queue<Node> Q;
    Node u, v;

    v.level = -1;  // start before first item
    v.profit = 0;
    v.weight = 0;

    int maxProfit = 0;
    v.bound = bound(v, n, W, arr);
    Q.push(v);

    while (!Q.empty()) {
        v = Q.front();
        Q.pop();

        // if this node is not the last and its bound is promising
        if (v.level == n - 1)
            continue;

        // Consider next level (include the next item)
        u.level = v.level + 1;
        u.weight = v.weight + arr[u.level].weight;
        u.profit = v.profit + arr[u.level].value;

        // If within capacity and better profit, update maxProfit
        if (u.weight <= W && u.profit > maxProfit)
            maxProfit = u.profit;

        // Compute bound for node including item
        u.bound = bound(u, n, W, arr);
        if (u.bound > maxProfit)
            Q.push(u);

        // Create next node (exclude next item)
        u.weight = v.weight;
        u.profit = v.profit;
        u.bound = bound(u, n, W, arr);
        if (u.bound > maxProfit)
            Q.push(u);
    }

    return maxProfit;
}

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;
    cout << "Enter knapsack capacity: ";
    cin >> W;

    vector<Item> arr(n);
    cout << "Enter weight and profit of each item:\n";
    for (int i = 0; i < n; i++) {
        cout << "Item " << i + 1 << " (weight profit): ";
        cin >> arr[i].weight >> arr[i].value;
        arr[i].ratio = (double)arr[i].value / arr[i].weight;
    }

    int result = knapsackBranchBound(W, arr, n);
    cout << "\nMaximum Profit (using Branch and Bound) = " << result << endl;

    return 0;
}

/*
======================================================================
                           📘 THEORY SECTION
======================================================================

🔹 PROBLEM OVERVIEW:
--------------------
The 0/1 Knapsack Problem is a combinatorial optimization problem.
Given:
   - n items, each with weight and profit.
   - Maximum capacity W.
Goal:
   - Select items to maximize profit without exceeding W.
Constraint:
   - Each item can be taken (1) or not taken (0) — no fractions allowed.

----------------------------------------------------------------------
🔹 BRANCH AND BOUND STRATEGY:
----------------------------------------------------------------------
Branch and Bound is used when brute-force enumeration (2^n possibilities)
is too expensive.

It divides the problem into smaller subproblems (branches) and uses bounds
to prune (cut) parts of the search space that cannot yield a better solution.

Each node in the decision tree represents a state (subset of items taken).
The algorithm explores the tree, but "bounds" prune non-promising branches.

----------------------------------------------------------------------
🔹 NODE STRUCTURE DETAILS:
----------------------------------------------------------------------
Each node stores:
   - level: index of the last item considered
   - profit: total profit so far
   - weight: total weight so far
   - bound: upper bound of profit achievable from this node

----------------------------------------------------------------------
🔹 BOUND CALCULATION:
----------------------------------------------------------------------
The bound function estimates the *maximum possible profit* from this node
by assuming we can take fractional parts of remaining items (like in fractional knapsack).

Formula:
   bound = current_profit + (remaining_capacity × next_item_ratio)

This upper bound ensures we do not explore nodes that cannot beat the
current best solution.

----------------------------------------------------------------------
🔹 ALGORITHM STEPS:
----------------------------------------------------------------------
1️⃣ Sort items by decreasing value/weight ratio.
2️⃣ Start with an empty node (no items taken yet).
3️⃣ Use a queue (BFS) or priority queue (best-first) to explore nodes.
4️⃣ For each node:
     - Generate two children:
         a) Include next item
         b) Exclude next item
     - Compute bound for each.
     - Push children into queue if their bound > current max profit.
5️⃣ Repeat until all nodes are explored or pruned.

----------------------------------------------------------------------
🔹 EXAMPLE:
----------------------------------------------------------------------
Items:
   (profit, weight)
   (40, 2), (30, 5), (50, 10), (10, 5)
Capacity = 16

Optimal solution:
   Select items (40,2) + (50,10) + (10,5 partial not allowed)
   → max profit = 90

----------------------------------------------------------------------
🔹 TIME AND SPACE COMPLEXITY:
----------------------------------------------------------------------
Time Complexity:
   - Average: O(n log n) or better due to pruning.
   - Worst-case: O(2^n) (if no pruning occurs).

Space Complexity:
   - O(n) for storing items + O(number of nodes) in queue.
   - Overall: O(n).

----------------------------------------------------------------------
🔹 ADVANTAGES OF BRANCH AND BOUND:
----------------------------------------------------------------------
✅ Faster than brute force for large inputs.
✅ Does not require discretizing capacity like DP.
✅ Can be stopped early if an upper bound < best known solution.

----------------------------------------------------------------------
🔹 LIMITATIONS:
----------------------------------------------------------------------
❌ Worst-case exponential time.
❌ More complex implementation than DP.
❌ Bound function accuracy affects performance.

----------------------------------------------------------------------
🔹 DIFFERENCE BETWEEN DP AND BRANCH & BOUND:
----------------------------------------------------------------------
| Feature               | Dynamic Programming     | Branch and Bound            |
|------------------------|------------------------|-----------------------------|
| Type of approach       | Bottom-up (tabulation) | Top-down (search tree)      |
| Time complexity        | O(n × W)               | O(n log n) avg, O(2^n) worst|
| Memory usage           | High (2D array)        | Moderate (queue)            |
| Optimality             | Always optimal         | Always optimal (if full)    |
| Works well for         | Small/medium W         | Large W                     |

----------------------------------------------------------------------
🔹 COMMON VIVA QUESTIONS:
----------------------------------------------------------------------
Q1. What is the main idea behind Branch and Bound?
    → To explore only promising parts of the search space using bounds.

Q2. What is a bound function?
    → It gives an upper estimate of the maximum possible profit from a node.

Q3. How does pruning occur?
    → If the bound of a node ≤ current best profit, we skip that node.

Q4. Why sort by profit/weight ratio first?
    → To ensure high-profit items are considered early, improving bounds.

Q5. What is the difference between include/exclude nodes?
    → Include: adds current item to knapsack.
      Exclude: skips current item.

Q6. Does this method guarantee the optimal result?
    → Yes, if the search explores all possible nodes (unpruned).

Q7. Compare Branch & Bound with Fractional Knapsack.
    → Fractional Knapsack uses Greedy; Branch & Bound is for 0/1 only.

----------------------------------------------------------------------
🔹 FINAL SUMMARY:
----------------------------------------------------------------------
- Problem Type: Combinatorial Optimization
- Method Used: Branch and Bound (Best-first Search)
- Time Complexity: O(n log n) average, O(2^n) worst
- Space Complexity: O(n)
- Result: Maximum achievable profit under weight constraint
======================================================================
*/
