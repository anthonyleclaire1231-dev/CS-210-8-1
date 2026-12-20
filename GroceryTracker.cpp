/*
Anthony Leclaire
SNHU CS-210 Project Three
*/

#include "GroceryTracker.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>

using namespace std;

// Constructor stores file names, loads input data, and immediately generates frequency.dat
GroceryTracker::GroceryTracker(const string& inputFileName, const string& backupFileName)
   : m_inputFileName(inputFileName), m_backupFileName(backupFileName) {
   if (LoadDataFromFile()) {
      SaveBackupFile();
   }
}

// Added normalization logic to resolve case-sensitivity mismatches during user searches
string GroceryTracker::FormatItemName(const string& rawName) const {
   if (rawName.empty()) {
      return rawName;
   }

   string formatted = rawName;
   formatted[0] = static_cast<char>(toupper(static_cast<unsigned char>(formatted[0])));
   for (size_t i = 1; i < formatted.length(); ++i) {
      formatted[i] = static_cast<char>(tolower(static_cast<unsigned char>(formatted[i])));
   }
   return formatted;
}

// Reads each word from the input file into the map
bool GroceryTracker::LoadDataFromFile() {
   ifstream inFile(m_inputFileName);
   
   // Added file stream verification to catch missing file errors before reading
   if (!inFile.is_open()) {
      cerr << "Error: Could not open input file '" << m_inputFileName << "'." << endl;
      return false;
   }

   string item;
   while (inFile >> item) {
      string formattedItem = FormatItemName(item);
      m_itemFrequencies[formattedItem]++;
   }

   inFile.close();
   return true;
}

// Creates frequency.dat automatically on startup without user intervention
bool GroceryTracker::SaveBackupFile() const {
   ofstream outFile(m_backupFileName);
   if (!outFile.is_open()) {
      cerr << "Error: Could not create backup file '" << m_backupFileName << "'." << endl;
      return false;
   }

   for (const auto& pair : m_itemFrequencies) {
      outFile << pair.first << " " << pair.second << endl;
   }

   outFile.close();
   return true;
}

// Updated lookup to use map::find() instead of bracket indexing so missing items do not insert zero-count entries
int GroceryTracker::GetItemFrequency(const string& itemName) const {
   string formattedItem = FormatItemName(itemName);
   auto it = m_itemFrequencies.find(formattedItem);

   if (it != m_itemFrequencies.end()) {
      return it->second;
   }
   return 0;
}

// Prints every item paired with its numeric purchase count
void GroceryTracker::PrintAllFrequencies() const {
   cout << "\nItem Purchase Frequencies:" << endl;
   for (const auto& pair : m_itemFrequencies) {
      cout << pair.first << " " << pair.second << endl;
   }
}

// Updated output with setw() column alignment so histogram asterisks align evenly across varying word lengths
void GroceryTracker::PrintHistogram() const {
   cout << "\nItem Purchase Histogram:" << endl;
   for (const auto& pair : m_itemFrequencies) {
      cout << setw(14) << left << pair.first << " ";
      for (int i = 0; i < pair.second; ++i) {
         cout << "*";
      }
      cout << endl;
   }
}
