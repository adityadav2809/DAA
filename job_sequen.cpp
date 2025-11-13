#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <chrono>
using namespace std;

/*
Job Sequencing with Deadlines (Greedy)

Problem:
 Given N jobs where each job i has:
   id (string or int), deadline (positive int), profit (int)
 Each job takes 1 unit of time. A job must be finished before or on its deadline.
 You can schedule at most one job at a time.
 Goal: Maximize total profit and return the list of scheduled jobs.

Greedy idea:
 1. Sort jobs in descending order of profit.
 2. For each job in that order, try to schedule it in the latest available slot
    at or before its deadline. If a slot is available, place the job there.
 3. Continue until all jobs are considered.

This implementation uses a simple array of slots and scans backwards to find an
available slot (O(n^2) worst-case). This is simple and commonly used in teaching.
For large inputs, a Disjoint Set (Union-Find) optimization can reduce slot-finding cost.

Time complexity: O(n^2) in worst case with the simple slots-scan approach.
Space complexity: O(maxDeadline) additional space for slot array.
*/

struct Job {
    string id;    // job identifier (string to keep flexible)
    int deadline; // deadline (1..)
    int profit;   // profit gained if job is done
};

// Utility: sort comparator - higher profit first
bool cmpProfit(const Job &a, const Job &b) {
    return a.profit > b.profit;
}

/*
Greedy job sequencing:
 Input: vector<Job> jobs
 Output: pair<vector<string>, int> -> scheduled job ids in chronological slot order and total profit
*/
pair<vector<string>, int> jobSequencing(vector<Job> &jobs) {
    // 1. Sort jobs by profit descending
    sort(jobs.begin(), jobs.end(), cmpProfit);

    // 2. Find maximum deadline to size the slot array
    int maxDeadline = 0;
    for (const auto &j : jobs) maxDeadline = max(maxDeadline, j.deadline);

    // slots[i] = index of job scheduled at time i (1-indexed). -1 means free
    vector<int> slots(maxDeadline + 1, -1);

    int totalProfit = 0;

    // 3. For each job in descending profit order, try to place it
    for (size_t i = 0; i < jobs.size(); ++i) {
        // try to place job i at the latest possible slot <= deadline
        for (int d = min(maxDeadline, jobs[i].deadline); d >= 1; --d) {
            if (slots[d] == -1) {      // slot free
                slots[d] = (int)i;     // store index of job
                totalProfit += jobs[i].profit;
                break;                 // scheduled this job, go to next job
            }
        }
    }

    // 4. Prepare output list in chronological order (slot 1..maxDeadline)
    vector<string> schedule;
    for (int t = 1; t <= maxDeadline; ++t) {
        if (slots[t] != -1) schedule.push_back(jobs[slots[t]].id);
    }

    return {schedule, totalProfit};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter number of jobs: ";
    int n;
    if (!(cin >> n) || n <= 0) {
        cerr << "Invalid number of jobs.\n";
        return 1;
    }

    vector<Job> jobs;
    jobs.reserve(n);

    cout << "Enter each job as: id deadline profit\n";
    cout << "Example: J1 2 100\n";
    for (int i = 0; i < n; ++i) {
        Job j;
        cin >> j.id >> j.deadline >> j.profit;
        if (j.deadline < 1) j.deadline = 1; // normalize invalid deadlines to 1
        jobs.push_back(j);
    }

    auto result = jobSequencing(jobs);
    vector<string> scheduled = result.first;
    int totalProfit = result.second;

    cout << "\nScheduled jobs (in chronological order of slots):\n";
    if (scheduled.empty()) {
        cout << "None (no job could be scheduled)\n";
    } else {
        for (size_t i = 0; i < scheduled.size(); ++i) {
            cout << scheduled[i];
            if (i + 1 < scheduled.size()) cout << " -> ";
        }
        cout << "\n";
    }

    cout << "Total Profit = " << totalProfit << "\n";

    return 0;
}

// ## Example

// Input:

// ```
// Enter number of jobs: 4
// Enter each job as: id deadline profit
// J1 4 20
// J2 1 10
// J3 1 40
// J4 1 30
// ```

// Output:

// ```
// Scheduled jobs (in chronological order of slots):
// J3 -> J1
// Total Profit = 60
// ```

// (Explanation: J3 (profit 40) scheduled at slot 1, J1 (profit 20) scheduled at slot 4; others couldn't fit.)

// ---

// ## Notes, Alternatives & Complexity

// * Simple slot-scan approach: easy to implement and understand; worst-case O(n * maxDeadline) ≈ O(n^2).
// * Optimized approach: use Disjoint Set (Union-Find) to find latest free slot in almost O(1) amortized time, yielding O(n log n) dominated by sorting (or O(n α(n)) with union-find).
// * If deadlines are huge but number of jobs small, compress deadlines or use DSU to avoid large arrays.

// ---

// ## Viva Questions & Short Answers (useful for exam/interview)

// Q1: What is the greedy choice in job sequencing?
// A1: Always pick the job with the largest profit that can be scheduled — place it in the latest available slot ≤ its deadline.

// Q2: Why place a job in the latest possible slot (and not the earliest)?
// A2: Placing it late leaves earlier slots free for jobs with tighter deadlines, increasing chance to schedule more jobs.

// Q3: Time complexity of the presented implementation?
// A3: Sorting O(n log n) + scheduling O(n * maxDeadline) (worst-case O(n^2)). With DSU optimization: O(n log n) or O(n α(n)).

// Q4: Can this handle jobs of varying durations?
// A4: Not directly — this standard problem assumes each job takes 1 unit time. For varying durations you'd need a different model (e.g., scheduling with intervals, knapsack-like approaches).

// Q5: How to improve if deadlines are large (e.g., up to 1e9)?
// A5: Compress deadlines to relevant values (min(deadline, n)) or use DSU/priority structures; you never need more slots than number of jobs.

// Q6: Is the greedy algorithm always optimal?
// A6: For the specific problem (unit-time jobs with deadlines and profit), yes — the greedy approach (sort by profit, schedule latest possible) yields an optimal solution.


// ## 🧩 **Algorithm Recap**

// Steps performed by the algorithm:

// 1. Sort all jobs in **descending order of profit**.
// 2. For each job (in sorted order), try to schedule it in the **latest free slot ≤ its deadline**.
// 3. Keep track of total profit and scheduled jobs.

// ---

// ## ⚙️ **Time Complexity (TC) Analysis**

// Let **n = number of jobs**, and **dₘₐₓ = maximum deadline** among all jobs.

// | Step | Operation                                                                         | Time Complexity |
// | ---- | --------------------------------------------------------------------------------- | --------------- |
// | 1    | Sorting jobs by profit                                                            | O(n log n)      |
// | 2    | Finding maximum deadline                                                          | O(n)            |
// | 3    | Scheduling each job: for each job, we check up to its deadline slots (worst case) | O(n × dₘₐₓ)     |
// | 4    | Preparing the final output                                                        | O(dₘₐₓ)         |

// So, the **total time complexity** is:
// [
// T(n) = O(n \log n + n \times d_{max})
// ]

// ---

// ### ✅ **Simplified Cases:**

// * If deadlines are **small** (e.g., `dₘₐₓ ≤ n`):
//   [
//   T(n) = O(n^2)
//   ]

// * With **DSU (Disjoint Set Union) optimization**, slot-finding reduces to nearly **O(1)** per job, making:
//   [
//   T(n) = O(n \log n)
//   ]

// ---

// ## 💾 **Space Complexity (SC) Analysis**

// | Component           | Description                                                    | Space Used |
// | ------------------- | -------------------------------------------------------------- | ---------- |
// | `jobs` vector       | Stores all job data                                            | O(n)       |
// | `slots` array       | Stores assigned job index for each time slot (size = dₘₐₓ + 1) | O(dₘₐₓ)    |
// | Temporary variables | For loop variables, result list, etc.                          | O(n)       |

// So,
// [
// S(n) = O(n + d_{max})
// ]

// ---

// ### ✅ **Typical Case Simplified:**

// * If `dₘₐₓ ≤ n`:
//   [
//   S(n) = O(n)
//   ]

// ---

// ## 📊 **Final Summary Table**

// | Aspect               | Basic Greedy Implementation                 | Optimized (using DSU)                        |
// | -------------------- | ------------------------------------------- | -------------------------------------------- |
// | **Time Complexity**  | O(n log n + n × dₘₐₓ) ≈ O(n²)               | O(n log n)                                   |
// | **Space Complexity** | O(n + dₘₐₓ)                                 | O(n)                                         |
// | **Approach Used**    | Sort by profit, scan backward for free slot | Sort by profit, use union-find to find slots |
// | **Optimality**       | Yes (greedy is optimal for this problem)    | Yes                                          |

// ---

// ### 🧮 **Example Recap**

// For jobs:

// ```
// J1 4 20  
// J2 1 10  
// J3 1 40  
// J4 1 30
// ```

// Output:

// ```
// Scheduled jobs: J3 -> J1
// Total Profit: 60
// ```

// Here `n = 4`, `dₘₐₓ = 4`
// ⟹ **TC = O(4²) = O(16)** (negligible in small input)
// ⟹ **SC = O(4)**
