# Data Structures in C++

A collection of five C++ projects developed as part of my university **Data Structures** course.

These projects provided hands-on experience with fundamental data structures and algorithms, including linked lists, stacks, queues, binary search trees, heaps, recursion, backtracking, and sorting algorithms.

**Completed:** January 2024  
**Academic Year:** Sophomore Year, Fall Semester  
**Project Type:** Projects 1–2 were completed individually; Projects 3–5 were completed in a two-person team.

## 1. Maze Path Finding

The program reads a command and a maze file, then searches for a path from the starting point.

From each position `(x, y)`, it searches in the order of right, down, left, and up. Before moving to the next position, it checks whether the position is outside the map, blocked, or already visited. If the position is valid, the program continues the search recursively.

If a goal `G` is found, the function returns true and prints the final path.

**Demo Video:** [YouTube](https://youtu.be/WzpEE7HOtVE)

## 2. Expression Processing

The program reads an arithmetic expression and first checks whether it is a valid infix expression.

It checks whether the expression contains only numbers, parentheses, and arithmetic operators (`+`, `-`, `*`, `/`), whether the parentheses are balanced, and whether the expression is logically valid.

After validation, the expression is stored in a list and converted from infix to postfix notation using a stack. Operators are handled according to their precedence, while numbers are directly added to the output.

**Demo Video:** [YouTube](https://youtu.be/g2J2dMywyaI)

## 3. Job Queue Simulation

A job-processing simulation that manages jobs based on their arrival time, duration, and timeout constraints.

The project includes a custom queue implementation and sorting operations for organizing incoming jobs.

## 4. Binary Search Trees

A data-processing program that organizes university-related records using binary search trees and supports searching and deletion operations.

## 5. Heap and Tree Structures

A data-processing program that applies heap and tree structures to structured records, including max-heap construction and tree-based data organization.
