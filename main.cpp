/*
Anthony Leclaire
SNHU CS-210 Project Three
*/

#include <iostream>
#include <string>
#include <limits>
#include "GroceryTracker.h"

using namespace std;

// Displays the primary user menu options
void DisplayMenu() {
   cout << "\nCorner Grocer Item Tracking Menu" << endl;
   cout << "1. Search for an item's purchase frequency" << endl;
   cout << "2. Display all items and purchase frequencies" << endl;
   cout << "3. Display histogram of all item frequencies" << endl;
   cout << "4. Exit program" << endl;
   cout << "Enter your choice (1 to 4): ";
}

// Refactored menu input into a dedicated validation loop to prevent infinite loops on non-numeric entries
int GetValidatedMenuChoice() {
   int choice;
   while (true) {
      if (cin >> choice && choice >= 1 && choice <= 4) {
         // Added buffer flush to remove trailing newline so subsequent getline() calls read properly
         cin.ignore(numeric_limits<streamsize>::max(), '\n');
         return choice;
      }
      else {
         cout << "Invalid input. Please enter a number from 1 to 4: ";
         cin.clear();
         cin.ignore(numeric_limits<streamsize>::max(), '\n');
      }
   }
}

int main() {
   const string INPUT_FILE = "CS210_Project_Three_Input_File.txt";
   const string BACKUP_FILE = "frequency.dat";

   // Instantiate tracker: loads input file and generates frequency.dat on startup
   GroceryTracker tracker(INPUT_FILE, BACKUP_FILE);

   int menuChoice = 0;

   while (menuChoice != 4) {
      DisplayMenu();
      menuChoice = GetValidatedMenuChoice();

      switch (menuChoice) {
         case 1: {
            string searchItem;
            cout << "Enter the item name to search for: ";
            // Updated from cin extraction to getline() to safely capture full input strings
            getline(cin, searchItem);

            int count = tracker.GetItemFrequency(searchItem);
            cout << "Frequency of '" << searchItem << "': " << count << endl;
            break;
         }
         case 2:
            tracker.PrintAllFrequencies();
            break;

         case 3:
            tracker.PrintHistogram();
            break;

         case 4:
            cout << "Exiting Corner Grocer Item Tracking Program. Goodbye!" << endl;
            break;
      }
   }

   return 0;
}
