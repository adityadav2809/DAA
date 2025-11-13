#include <iostream>
#include <vector>
using namespace std;

#define N 8  // Chessboard size

// Function to print the board
void printBoard(vector<vector<int>> &board) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << (board[i][j] ? "Q " : ". ");
        cout << endl;
    }
    cout << endl;
}

// Function to check if it's safe to place a queen at (row, col)
bool isSafe(vector<vector<int>> &board, int row, int col) {
    // Check this row on the left side
    for (int i = 0; i < col; i++)
        if (board[row][i])
            return false;

    // Check upper diagonal on left side
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return false;

    // Check lower diagonal on left side
    for (int i = row, j = col; i < N && j >= 0; i++, j--)
        if (board[i][j])
            return false;

    return true;
}

// Backtracking function to solve 8-Queens
bool solveNQueen(vector<vector<int>> &board, int col, int fixedRow, int fixedCol) {
    // Base case: all queens placed
    if (col >= N)
        return true;

    // If this column already contains the manually placed queen, skip it
    if (col == fixedCol)
        return solveNQueen(board, col + 1, fixedRow, fixedCol);

    // Try placing a queen in all rows for this column
    for (int i = 0; i < N; i++) {
        if (isSafe(board, i, col)) {
            board[i][col] = 1;

            // Recursive call for next column
            if (solveNQueen(board, col + 1, fixedRow, fixedCol))
                return true;

            // Backtrack
            board[i][col] = 0;
        }
    }
    return false;
}

int main() {
    vector<vector<int>> board(N, vector<int>(N, 0));

    int row, col;
    cout << "Enter initial Queen position (row and column, 0-indexed): ";
    cin >> row >> col;

    // Validate input
    if (row < 0 || row >= N || col < 0 || col >= N) {
        cout << "Invalid position! Must be between 0 and 7.\n";
        return 0;
    }

    // Place the first queen
    board[row][col] = 1;

    cout << "\nInitial Board with First Queen Placed:\n";
    printBoard(board);

    // Ask user if they want to place all 8 queens
    char choice;
    cout << "Do you want to display all 8 Queens placed? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        // Try to solve from column 0 (entire board)
        if (solveNQueen(board, 0, row, col)) {
            cout << "\nFinal 8-Queens Matrix:\n";
            printBoard(board);
        } else {
            cout << "\nNo solution exists for this initial position.\n";
        }
    } else {
        cout << "\nProgram exited without placing all queens.\n";
    }

    return 0;
}

/*
======================================================================
                        📘 THEORY AND EXPLANATION
======================================================================

🔹 AIM:
Design an 8×8 matrix having the first Queen placed. 
Use backtracking to place remaining Queens to generate 
the final 8-Queen’s matrix.

----------------------------------------------------------------------
🔹 LOGIC OVERVIEW:
-----------------
1️⃣ Create an 8×8 chessboard initialized with 0.
2️⃣ Take user input (row, col) and place the first queen → board[row][col] = 1.
3️⃣ Display this initial board.
4️⃣ Ask the user if they want to continue to full 8-Queen solution.
5️⃣ Use backtracking:
     - Skip the column where the first queen was placed.
     - Place queens safely in remaining columns.
6️⃣ When all 8 queens are placed safely, print final matrix.

----------------------------------------------------------------------
🔹 SAFETY CONDITIONS:
---------------------
A queen at (row, col) is safe if:
   - No other queen in same row on left.
   - No other queen in upper-left diagonal.
   - No other queen in lower-left diagonal.

----------------------------------------------------------------------
🔹 BASE CASE:
-------------
If all 8 columns are successfully filled, return true.

----------------------------------------------------------------------
🔹 TIME COMPLEXITY:
-------------------
O(N!)  → Each column tries up to N positions.

🔹 SPACE COMPLEXITY:
--------------------
O(N²) → For 8×8 board + recursion stack.

----------------------------------------------------------------------
🔹 EXAMPLE INPUT/OUTPUT:
------------------------
Input:
Enter initial Queen position (row and column, 0-indexed): 0 0

Initial Board with First Queen Placed:
Q . . . . . . .
. . . . . . . .
. . . . . . . .
. . . . . . . .
. . . . . . . .
. . . . . . . .
. . . . . . . .
. . . . . . . .

Do you want to display all 8 Queens placed? (y/n): y

Final 8-Queens Matrix:
Q . . . . . . .
. . . . Q . . .
. . . . . . . Q
. . . . . Q . .
. . Q . . . . .
. . . . . . Q .
. Q . . . . . .
. . . Q . . . .

----------------------------------------------------------------------
🔹 COMMON VIVA QUESTIONS:
-------------------------
Q1. What is the 8-Queens problem?
→ Place 8 queens on a chessboard so that no two queens attack each other.

Q2. Which technique is used?
→ Backtracking.

Q3. What is the base condition?
→ When all 8 queens are successfully placed (col >= 8).

Q4. Why do we skip one column?
→ Because it already contains the manually placed queen.

Q5. What is the time complexity?
→ O(N!), where N = 8.

Q6. How many valid solutions exist for 8-Queens?
→ 92.

Q7. What is the space complexity?
→ O(N²) due to the board and recursion stack.

----------------------------------------------------------------------
🔹 FINAL SUMMARY:
-----------------
- Problem Type: Constraint Satisfaction
- Algorithm: Backtracking
- Input: User-defined queen position
- Output: Display initial board → Ask → Show final full board
- Time Complexity: O(N!)
- Space Complexity: O(N²)
======================================================================
*/
