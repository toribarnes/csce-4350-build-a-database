#include <iostream>
#include <sstream> 
#include <vector> 
#include <string>
#include <fstream>
#include "keyValue.h" // Include the header file for the keyValue class
using namespace std;


keyValue::keyValue() {
    // Constructor implementation. Replay the log to rebuild the in-memory index.  

    // Read the data.db file to rebuild the in-memory index on program startup.
    ifstream inputFile("data.db");     // Open the data.db file for reading
    string line;                       // Variable to hold each line of input
    while (getline(inputFile, line)) { // Read each line from the data.db file
        stringstream ss(line);         // Create a stringstream to parse the line
        string key, value;             
        ss >> key >> value;            
        data.push_back(make_pair(key, value)); // Store the key-value pair in the data vector
    }
}


void keyValue::set(const string& key, const string& value) {
    // Implementation of the set function. Store the key-value pair in the data vector.
    data.push_back(make_pair(key, value));

    //Updating data.db file
    ofstream outputFile("data.db", ios::app); // Open the data.db file in append mode
    outputFile << key << " " << value << endl; // Write the key-value pair to the data.db file
    outputFile.close(); // Close the data.db file
}

string keyValue::get(const string& key) {
    // Implementation of the get function. Retrieve the value associated with the given key.
    for (const auto& kv : data) {
        if (kv.first == key) {
            return kv.second;
        }
    }
    return ""; // Return an empty string if the key is not found.
}

void keyValue::del(const string& key) {
    // Implementation of the del function. Remove the key-value pair associated with the given key.
    for (auto it = data.begin(); it != data.end(); ++it) { // Iterate through the data vector to find the key-value pair to delete.
        if (it->first == key) { // If the key is found, erase
            data.erase(it);     // Delete the key-value pair from the data vector.
            updatedb(data); // Call the updatedb function to update the database file without the deleted key-value pair.
            return; // Exit after deleting the key-value pair.
        }
    }
}

bool keyValue::exists(const string& key) {
    // Implementation of the exists function. Check if the given key exists in the data vector.
    for (const auto& kv : data) { // Iterate through the data vector to check if the key exists.
        if (kv.first == key) {
            return true; // Return true if the key is found.
        }
    }
    return false; // Return false if the key is not found.
}

void keyValue::updatedb(vector<pair<string, string>>& data) {
    // Implementation of the updatedb function. Update the database file with the current key-value pairs.
    ofstream outputFile("data.db", ios::trunc); // Open the log file in truncate mode to overwrite existing content
    for (const auto& kv : data) {               // Iterate through the data vector to write each key-value pair to the data.db file.
        outputFile << kv.first << " " << kv.second << endl; // Write the key-value pair to the log file.
    }
    outputFile.close(); // Close the log file after writing all key-value pairs.
    cout << "Database updated successfully." << endl; // Print a message indicating that the database has been updated successfully.
}