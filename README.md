# CS 300 Portfolio

This repository contains work from CS 300: Data Structures and Algorithms. The artifacts included are my Project One runtime and memory analysis and my Project Two course planner program.

## Runtime Analysis

[View the Runtime Analysis (PDF)](CS-300%20Runtime%20Analysis.pdf)

## What was the problem you were solving in the projects for this course?

The main problem was determining how to organize and manage course information for an academic advising program. The program needed to load course data, display a complete list of courses in alphanumeric order, and allow a user to search for a specific course and view its prerequisites. In Project One, I compared vectors, hash tables, and binary search trees to determine which data structure would work best. In Project Two, I implemented the program using a binary search tree.

## How did you approach the problem? Consider why data structures are important to understand.

I approached the problem by first comparing the runtime and memory requirements of the different data structures. I considered how each structure would perform when loading courses, searching for an individual course, and printing the entire course list in order. This helped me understand that choosing a data structure depends on what operations the program needs to perform most often. I chose a binary search tree because it provided a good balance between searching for courses and printing the course list in alphanumeric order.

## How did you overcome any roadblocks you encountered while going through the activities or project?

One challenge was deciding which data structure was the best fit because each option had different advantages and disadvantages. Breaking the problem into individual operations such as loading, searching, and printing helped make the differences easier to understand. While developing the program, I also separated tasks into functions for loading the file, inserting courses, searching the tree, and displaying course information. This made it easier to work through problems one section at a time.

## How has your work on this project expanded your approach to designing software and developing programs?

This project taught me to think more about efficiency before choosing how data should be stored. Instead of only focusing on making a program work, I now consider how the choice of data structure affects searching, sorting, memory usage, and overall runtime. It also showed me the importance of planning the structure of a program before beginning the final implementation.

## How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

My work in this course has encouraged me to divide programs into smaller functions that each have a specific responsibility. In Project Two, separate functions handle tasks such as loading data, inserting courses, searching for courses, and printing information. I also used descriptive names and comments to make the code easier to follow. Organizing the program this way makes it easier to read, troubleshoot, and modify if additional features are needed later.
