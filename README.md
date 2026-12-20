# CS-210-8-1
Repository for CS-210 Assignment


Corner Grocer Item Tracking Program


Project Summary and Problem Statement

The Corner Grocer Item Tracking Program is a C++ console application built to analyze daily grocery purchase records and help the store optimize its produce section layout. At startup, the program reads transaction records from CS210_Project_Three_Input_File.txt, tallies the purchase frequency of every item, and writes a backup summary to frequency.dat. Through a four-option interactive menu, users can search for a specific item's purchase count, display all items with their numeric frequencies, view an aligned asterisk histogram of item demand, or exit the program.

What I Did Particularly Well

• Encapsulation and Data Structure Choice: I organized the application into GroceryTracker.h, GroceryTracker.cpp, and main.cpp, keeping the file names and std::map private inside the GroceryTracker class so external code cannot modify inventory data directly. Using a std::map automatically kept every item sorted alphabetically while providing fast key-based lookups.
• Defensive Input and Lookup Handling: In main.cpp, I implemented a validation loop that only accepts menu choices 1 through 4 and clears invalid stream states. For Option 1, FormatItemName() normalizes capitalization so lowercase queries still match, while GetItemFrequency() uses map::find() so searching for missing items returns 0 without accidentally inserting blank entries into the map.
• Clean Output Formatting: In Option 3, I used setw(14) to align item names evenly beside their corresponding rows of asterisks, producing a readable console histogram.

Areas for Enhancement

• Multi-Word Item Support: Switching item search input from standard extraction (>>) to std::getline() would allow the program to handle multi-word produce names (such as "Green Apples" or "Red Onions") without splitting on whitespace.
• Dynamic Histogram Column Width: Instead of a fixed setw(14) alignment, calculating the longest item name in the std::map at runtime would keep the histogram aligned even if longer product names are added to the input file later.
• Configurable File Paths: Passing input and output file names as constructor parameters rather than hardcoding them inside the class would make the program easier to reuse across different datasets and environments.

Challenges and Support Network

One of the biggest challenges in this project was safely managing file streams (ifstream and ofstream) during startup while ensuring clear error reporting if either CS210_Project_Three_Input_File.txt or frequency.dat failed to open. Another key hurdle was preventing std::map lookups from inserting zero-count keys when a user searched for an item not in the dataset, as well as clearing the input buffer cleanly after invalid menu entries. I worked through these issues by referencing zyBooks chapters on associative containers and stream states, checking C++ documentation for map::find() and iomanip, and testing edge cases in my IDE. My support network for C++ development now includes zyBooks course resources, official C++ reference guides, and GitHub version control.

Transferable Skills

• Object-Oriented Design: Separating class declarations (GroceryTracker.h) from implementation (GroceryTracker.cpp) and driver logic (main.cpp) transfers directly to larger, multi-file software projects.
• STL Associative Containers: Knowing when to use std::map and safe lookup methods like map::find() builds strong foundational habits for future data structures and algorithms coursework.
• Defensive Programming: Validating user input streams and checking file open states before reading or writing data are essential practices for building reliable applications.

Maintainability, Readability, and Adaptability

To keep the codebase clean and easy to maintain, I followed consistent naming conventions throughout—using m_ prefixes for private member variables and PascalCase for methods—alongside const-correct member functions and inline comments explaining each function's purpose. Isolating each menu action into dedicated methods ensures new reporting features can be added without modifying the main menu loop.
