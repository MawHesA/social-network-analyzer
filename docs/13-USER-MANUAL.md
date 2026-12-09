# User Manual

Start both servers following [How to Run](03-HOW-TO-RUN.md), then open `http://localhost:5173`.

## 1. Check the header

The top-right badges should show **Backend connected** and **Dataset loaded**. If either does not, read the on-page error message and see [Troubleshooting](12-TROUBLESHOOTING.md). Dataset pages need the dataset badge to be loaded.

## 2. Use the sidebar

Choose **Dashboard**, **User Explorer**, **Algorithm Comparison**, **Performance Analysis**, or **About Project**. On a narrow screen, select the menu button in the header first.

## 3. Read the Dashboard

The dashboard shows live total users and friendship edges from the backend. It also explains that a node is a user and an edge is one friendship connection. These figures update from `/stats`; they are not frontend constants.

## 4. Explore users

Open **User Explorer**. The table lists ten actual records at a time, sorted by numeric User ID. Select **Next** or **Previous** to change pages, or **Refresh** to request the current page again.

To search:

1. Enter a numeric value in **User ID**.
2. Press **Enter** or select **Search**.
3. Read the status: **Found** or **Not found**.
4. If found, read its **Friendship degree**. This is the number of recorded friendship edges incident to that ID, not followers.
5. Compare the displayed iterative and recursive times, labelled in `ns` (nanoseconds).

Use **Clear** to reset the search form.

## 5. Understand Algorithm Comparison

Open **Algorithm Comparison** to view loop and recursion pseudocode. The complexity table shows that both have O(log n) average and worst-case search time, while their extra memory use differs. The bottom search form performs the same live API search as User Explorer.

## 6. Read Performance Analysis

Open **Performance Analysis**. It requests current backend benchmark values automatically. The chart has input size on the horizontal axis and average nanoseconds per search on the vertical axis. Red is iterative; gray is recursive. The table below gives exact values. Select **Refresh measurements** to run the backend benchmark again.

Small differences do not prove that one algorithm has a different Big-O class; timings can vary with the computer and measurement noise. See [Benchmark Explanation](08-BENCHMARK-EXPLANATION.md).

## 7. Read About Project

Open **About Project** for the academic scope, technologies, algorithms, and a link to the official Stanford SNAP source.
