/*
Anthony Leclaire
SNHU CS-210 Project Three
*/

#ifndef GROCERYTRACKER_H
#define GROCERYTRACKER_H

#include <map>
#include <string>

class GroceryTracker {
public:
   // Constructor initializes file paths and triggers initial file processing
   GroceryTracker(const std::string& inputFileName, const std::string& backupFileName);

   // Reads items from the input file and populates the frequency map
   bool LoadDataFromFile();

   // Added const qualifier to ensure backup generation does not modify map data
   bool SaveBackupFile() const;

   // Menu Option 1: Returns the frequency of a specific item
   int GetItemFrequency(const std::string& itemName) const;

   // Menu Option 2: Prints all items and their numeric frequencies
   void PrintAllFrequencies() const;

   // Menu Option 3: Prints a text-based histogram of all items
   void PrintHistogram() const;

private:
   std::string m_inputFileName;
   std::string m_backupFileName;
   std::map<std::string, int> m_itemFrequencies;

   // Added private helper method to standardize capitalization for accurate map lookups
   std::string FormatItemName(const std::string& rawName) const;
};

#endif
