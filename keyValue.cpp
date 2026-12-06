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
    
    for ( auto& kv : data) { // Iterate through the data vector to check if the key already exists.
        if (kv.first == key) {
            // If the key already exists, update its value and return.
            kv.second = value; // Update the value associated with the existing key.
            updatedb(data);    // Call the updatedb function to update the database file with the new value.
            return;            // Exit after updating the value.
        } 
    }
    
    data.push_back(make_pair(key, value)); // If the key does not already exist, append the new key-value pair to the data vector.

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
    return "There is no matching key."; // Return an empty string if the key is not found.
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

void keyValue::range(const string& start, const string& end) {
    // Implementation of the range function. Retrieve key-value pairs within the specified range.
    for (const auto& kv : data) { // Iterate through the data vector to find key-value pairs within the specified range.
        if (kv.first >= start && kv.first <= end) { // Check if the key is within the specified range.
            cout << kv.first << endl; // Print the key-value pair to standard output.
        }
    }
    cout << "END" << endl; // Print "END" to indicate the end of the range output. Gradebot requirement. 
}

void keyValue::expire(const string& key, int seconds) {
    // Implementation of the expire function. Set an expiration time for the given key.
    
    
    
}

void keyValue::hset(const string& hash, const string& key, const string& value) {
    // Implementation of the hset function. Set a field in a hash map.
    
}

void keyValue::hget(const string& hash, const string& key) {
    // Implementation of the hget function. Get a field from a hash map.
    
}

void keyValue::hgetall(const string& hash) {
    // Implementation of the hgetall function. Get all fields from a hash map.
    
}

void keyValue::ttl(const string& key) {
    // Implementation of the ttl function. Retrieve the remaining time to live for the given key.
    // This is a placeholder implementation. Actual TTL logic would require additional data structures and timing mechanisms.
    cout << "Remaining time to live for key: " << key << " is not implemented." << endl;
}

void keyValue::incr(const string& key) {
    // Implementation of the incr function. Increment the value associated with the given key.
    for (auto& kv : data) { // Iterate through the data vector to find the key-value pair to increment.
        if (kv.first == key) { // If the key is found, increment its value.
            int value = stoi(kv.second); // Convert the value from string to integer.
            value++;                      // Increment the integer value.
            kv.second = to_string(value); // Convert the incremented value back to string and update it in the data vector.
            updatedb(data);               // Call the updatedb function to update the database file with the new value.
            return;                       // Exit after incrementing the value.
        }
    }
}

void keyValue::decr(const string& key) {
    // Implementation of the decr function. Decrement the value associated with the given key.
    for (auto& kv : data) { // Iterate through the data vector to find the key-value pair to decrement.
        if (kv.first == key) { // If the key is found, decrement its value.
            int value = stoi(kv.second); // Convert the value from string to integer.
            value--;                      // Decrement the integer value.
            kv.second = to_string(value); // Convert the decremented value back to string and update it in the data vector.
            updatedb(data);               // Call the updatedb function to update the database file with the new value.
            return;                       // Exit after decrementing the value.
        }
    }
}

void keyValue::flushdb() {
    // Implementation of the flushdb function. Clear all key-value pairs from the database.
    data.clear(); // Clear the in-memory data vector to remove all key-value pairs.
    ofstream outputFile("data.db", ios::trunc); // Open the data.db file in truncate mode to clear its content.
    outputFile.close(); // Close the data.db file after clearing its content.
}