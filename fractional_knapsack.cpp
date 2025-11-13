// C++ Program: Fractional Knapsack using Greedy Method**
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

/*
----------------------------------------------------------
Program: Fractional Knapsack Problem (Greedy Method)
----------------------------------------------------------
Problem Statement:
Given:
- A set of items, each with a weight and a value.
- A knapsack with a maximum weight capacity W.

Goal:
Select items (whole or fractional) to maximize total profit
such that the total weight does not exceed W.

Approach (Greedy):
1. Compute value/weight ratio for each item.
2. Sort items in descending order of this ratio.
3. Pick items starting from the highest ratio:
   - If the entire item can be taken, add it fully.
   - Otherwise, take the fractional part that fits.

----------------------------------------------------------
Time Complexity: O(n log n)  [due to sorting]
Space Complexity: O(n)
----------------------------------------------------------
*/

// Structure to represent an item
struct Item {
    double value;   // profit or value of the item
    double weight;  // weight of the item
};

// Comparator to sort items by value/weight ratio (descending)
bool compare(Item a, Item b) {
    double r1 = a.value / a.weight;
    double r2 = b.value / b.weight;
    return r1 > r2; // higher ratio first
}

// Function to solve fractional knapsack problem
double fractionalKnapsack(int capacity, vector<Item> &items) {
    // Step 1: Sort items by value/weight ratio
    sort(items.begin(), items.end(), compare);

    double totalValue = 0.0; // Total profit accumulated
    int currentWeight = 0;   // Current weight of knapsack

    // Step 2: Iterate through all items
    for (auto &item : items) {
        if (currentWeight + item.weight <= capacity) {
            // Take the whole item
            currentWeight += item.weight;
            totalValue += item.value;
        } else {
            // Take the fractional part of the remaining capacity
            int remaining = capacity - currentWeight;
            totalValue += item.value * ((double)remaining / item.weight);
            break; // Knapsack is full
        }
    }

    return totalValue;
}

// Main function
int main() {
    int n, capacity;
    cout << "Enter number of items: ";
    cin >> n;

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    vector<Item> items(n);
    cout << "Enter value and weight of each item:\n";
    for (int i = 0; i < n; i++) {
        cout << "Item " << i + 1 << " (value weight): ";
        cin >> items[i].value >> items[i].weight;
    }

    double maxProfit = fractionalKnapsack(capacity, items);

    cout << fixed << setprecision(2);
    cout << "\nMaximum Profit (using Fractional Knapsack) = " << maxProfit << endl;

    return 0;
}


// Example Input & Output**

// **Input:**

// ```
// Enter number of items: 3
// Enter knapsack capacity: 50
// Enter value and weight of each item:
// Item 1 (value weight): 60 10
// Item 2 (value weight): 100 20
// Item 3 (value weight): 120 30
// ```

// **Output:**

// ```
// Maximum Profit (using Fractional Knapsack) = 240.00
// ```

// **Explanation:**

// * Value/Weight ratios:

//   * Item1 → 6.0
//   * Item2 → 5.0
//   * Item3 → 4.0
// * Take Item1 (10), Item2 (20), and 2/3 of Item3 (20 out of 30 weight).
//   → Total value = 60 + 100 + 80 = **240**.

// ---

// ## ⚙️ **Algorithm Steps (Greedy Method)**

// 1. **Compute ratio = value / weight** for each item.
// 2. **Sort** all items in **descending order** of ratio.
// 3. **Iterate through items**:

//    * If item fits → add full weight and value.
//    * Else → take the fraction that fits.
// 4. **Stop** when knapsack capacity is full.

// ---

// ## 📊 **Time and Space Complexity**

// | Step                      | Description      | Complexity     |
// | ------------------------- | ---------------- | -------------- |
// | Sort items                | Sorting by ratio | O(n log n)     |
// | Traverse items            | Loop through all | O(n)           |
// | **Total Time Complexity** |                  | **O(n log n)** |
// | **Space Complexity**      |                  | **O(n)**       |

// ---

// ## 📘 **Theory (for Viva)**

// ### 🧮 **Definition**

// The **Fractional Knapsack Problem** is a variation of the **0/1 Knapsack Problem** where items can be **broken into smaller parts**.
// You can take fractions of items instead of taking them entirely.

// ---

// ### ⚡ **Key Difference**

// | Feature          | 0/1 Knapsack                          | Fractional Knapsack      |
// | ---------------- | ------------------------------------- | ------------------------ |
// | Selection        | Item must be taken completely or left | Can take fractional part |
// | Approach         | Dynamic Programming                   | Greedy                   |
// | Time Complexity  | O(n × W)                              | O(n log n)               |
// | Optimal Solution | Greedy may fail                       | Greedy always works      |

// ---

// ### 💡 **Why Greedy Works Here**

// * Value-to-weight ratio provides a *global criterion* for making locally optimal choices that lead to a globally optimal solution.
// * Once items are sorted by ratio, taking as much as possible from highest ratio first guarantees the best total value.

// ---

// ### 🧠 **Viva Questions & Answers**

// | Question                                                                    | Answer                                                                                                       |
// | --------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------ |
// | **Q1. What is the greedy choice property?**                                 | It means making the best local choice at each step leads to the global optimum.                              |
// | **Q2. Why is greedy optimal for fractional knapsack but not 0/1 knapsack?** | Because in fractional knapsack, taking partial items ensures no local decision prevents global optimization. |
// | **Q3. What is the time complexity of fractional knapsack?**                 | O(n log n) due to sorting.                                                                                   |
// | **Q4. What data structure is used?**                                        | Typically a vector or array to store items and sort them.                                                    |
// | **Q5. What is the formula for partial value?**                              | `fraction_value = (remaining_capacity / item_weight) × item_value`                                           |
// | **Q6. Can value/weight ratio be negative?**                                 | No, it’s always positive since both weight and value are positive in valid cases.                            |
// | **Q7. What happens if total weight ≤ capacity?**                            | All items are taken completely, no fractional part needed.                                                   |
// | **Q8. Which sorting algorithm is used here?**                               | C++ STL `sort()` — usually uses an introsort (a hybrid of quicksort, heapsort, and insertion sort).          |


// ## 🧮 **Given:**

// * `n` = number of items
// * `W` = knapsack capacity

// Each item has:

// * `value[i]`
// * `weight[i]`

// We use the **value-to-weight ratio** to make greedy choices.

// ---

// ## ⚙️ **Algorithm Steps Recap**

// 1. **Compute ratio = value / weight** for each item. → O(n)
// 2. **Sort items** in **descending order** of ratio. → O(n log n)
// 3. **Iterate** through sorted items:

//    * Take item fully if it fits.
//    * Otherwise, take fractional part. → O(n)

// ---

// ## ⏱️ **Time Complexity Analysis**

// | Step   | Operation                                | Time       |
// | ------ | ---------------------------------------- | ---------- |
// | Step 1 | Compute value/weight ratio for each item | O(n)       |
// | Step 2 | Sort items by ratio (using STL sort)     | O(n log n) |
// | Step 3 | Traverse items and fill knapsack         | O(n)       |

// [
// \boxed{\text{Total Time Complexity: } O(n \log n)}
// ]

// ---

// ### 🧠 **Explanation**

// * Sorting dominates the overall complexity since O(n log n) > O(n).
// * The traversal to fill the knapsack is linear, hence negligible compared to sorting.

// ---

// ## 💾 **Space Complexity Analysis**

// | Component           | Description                                   | Space |
// | ------------------- | --------------------------------------------- | ----- |
// | `items` vector      | Stores all items (value, weight)              | O(n)  |
// | Temporary variables | `totalValue`, `currentWeight`, loop variables | O(1)  |

// [
// \boxed{\text{Total Space Complexity: } O(n)}
// ]

// ---

// ## ✅ **Final Summary**

// | Metric                                | Description         | Complexity     |
// | ------------------------------------- | ------------------- | -------------- |
// | **Time Complexity**                   | Sorting + Selection | **O(n log n)** |
// | **Space Complexity**                  | Input storage       | **O(n)**       |
// | **Auxiliary Space (excluding input)** | Only variables      | **O(1)**       |
// | **Approach Type**                     | Greedy              | -              |

// ---

// ### 🧩 **Example**

// For input:

// ```
// n = 3, W = 50
// Items = {(60,10), (100,20), (120,30)}
// ```

// * Ratios = {6, 5, 4}
// * Sorted order = same
// * Takes item 1, item 2, and 2/3 of item 3
//   → Total profit = **240**

// ---

// ## 🧠 **Viva Tip Sheet**

// | Question                                         | Answer                                                                       |
// | ------------------------------------------------ | ---------------------------------------------------------------------------- |
// | **Q1. Why O(n log n)?**                          | Because we sort the items by ratio once.                                     |
// | **Q2. Why O(n) space?**                          | Because we store all items in a vector/array.                                |
// | **Q3. Can space be reduced?**                    | No, because we must store all item info (value, weight).                     |
// | **Q4. Is this better than dynamic programming?** | Yes, for fractional knapsack, it’s optimal and faster (O(n log n) vs O(nW)). |
// | **Q5. When is O(n²)?**                           | Only if you use a slower manual sorting method instead of STL sort.          |

// ---

// ✅ **Final Answer:**

// \text{Time Complexity: } O(n \log n) \
// \text{Space Complexity: } O(n)

