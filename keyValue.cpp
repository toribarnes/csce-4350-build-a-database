#include <iostream>
#include <sstream> 
#include <vector> 
#include <string>
#include <fstream>
#include "keyValue.h" // Include the header file for the keyValue class

keyValue::keyValue() {
    // Constructor implementation. Replay the log to rebuild the in-memory index.  

    std::ifstream in("data.db"); // Open data.db
    std::string line;
    std::vector<std::string> txBlock; // Transaction block
    bool inBlock = false;
    std::streamoff blockStart = 0; // Where the open block began

    while (true) {

        std::streamoff lineStart = in.tellg();
        if (!std::getline(in,line)) break; 

        if (line == "BEGIN") {
            inBlock = true; blockStart = lineStart; txBlock.clear();  
        } else if (line == "COMMIT") { 
            for (const auto& l : txBlock) apply(l); txBlock.clear(); 
        } else if (inBlock) {
            txBlock.push_back(line);
        } else {
            apply(line); } // Reads and repopulates memory using data.db
        }
        in.close(); // Close file 

        // if(inBlock) std::filesystem::resize_file("data.db", blockStart); 

    }


void keyValue::set(const std::string& key, const std::string& value) {
    // Implementation of the set function. Store the key-value pair in the data vector.
    
    std::string line = "SET " + key + " " + value;
    apply(line);  // Add new entry to memory
    append(line); // Add new entry to data.db file
}

std::string keyValue::get(const std::string& key) {
    // Implementation of the get function. Retrieve the value associated with the given key.
    for (const auto& kv : data) {
        if (kv.first == key) {
            return kv.second;
        }
    }
    return ""; // Return empty if the key is not found.
}

bool keyValue::del(const std::string& key) {
    if (!exists(key)) return false; // If the key is not found, return false
    std::string line = "DEL " + key; 
    apply(line); // Delete existing entry from memory
    append(line); // Delete existing entry from data.db file
    return true;
}

bool keyValue::exists(const std::string& key) {
    // Implementation of the exists function. Check if the given key exists in the data vector.
    for (const auto& kv : data) { // Iterate through the data vector to check if the key exists.
        if (kv.first == key) {
            return 1; // Return true if the key is found.
        }
    }
    return 0; // Return false if the key is not found.
}

// Helper function "apply" used in public functions to update memory (not files)
void keyValue::apply(const std::string& line) {
    std::stringstream ss(line);
    std::string command, key, value;
    ss >> command >> key; // Reads command and key to determine next actions

    if (command == "SET") {

        ss >> value;

        for (auto& kv : data) {
            if (kv.first == key) { kv.second = value; return; }
        }
        data.push_back({key, value});
    } else if (command == "DEL") {
        for (auto it = data.begin(); it != data.end(); ++it) {
            if (it->first == key) { data.erase(it); return; }
        }
    } else if (command =="HSET") {
        std:: string field, value;
        ss >> field >> value;
        hashes[key][field] = value;
    } else if (command == "LPUSH") {
        std::string value;
        ss >> value;
        lists[key].push_front(value);
    } else if (command == "RPUSH") {
        std::string value;
        ss >> value;
        lists[key].push_back(value);
    } else if (command == "FLUSHDB") {
        // Wipe vectors and maps
        data.clear(); 
        hashes.clear(); 
        lists.clear();
    }
}

// Helper function "append" used for checking if a transaction in progress. This determines whether the new entry will be written to the file now or put in a pending log
void keyValue::append(const std::string& line) {
    if (inTransaction) { pendingLog.push_back(line); return; } // If transaction is in progress, instead add the line to the pending log
    writeToDisk(line + "\n"); // If transaction not in progress, write to file as usual
}

// Helper function "writeToDisk" appends new entry to data.db file
void keyValue::writeToDisk(const std::string& line) {
    std::ofstream out("data.db", std::ios::app); // Open data.db file in append only mode
    out << line;
    out.flush(); // Forces immediate write to disk
}

// Begin transaction if one is not already in progress
bool keyValue::begin() {
    if (inTransaction) return false; // Exit if a transaction is already in progress.
    
    // Create full copies of the following containers
    dataBackup = data;
    hashesBackup = hashes;
    listsBackup = lists;
    
    pendingLog.clear();
    inTransaction = true;
    return true; 
}

// Commit transaction block to written memory in data.db file
bool keyValue::commit() { 
    if (!inTransaction) return false; // Can only execute function if a transaction is in progress
    if (!pendingLog.empty()) {        // If pending log is not empty 
        std::string txBlock = "BEGIN\n"; // Transaction block
        for (const auto& l : pendingLog) txBlock += 1 + "\n"; // Adds every log within pendingLog to the transaction block
        txBlock += "COMMIT\n";
        writeToDisk(txBlock); // Write entire block to data.db file
    }
    pendingLog.clear();    // Clear pendingLog now that it has been used to complete a transaction
    inTransaction = false; // Change status back to false to indicate transaction is complete
    return true;
}

// Abort transaction and revert to most recent backup
bool keyValue::abort() {
    if (!inTransaction) return false; // If no transaction in progress, exit
    data = std::move(dataBackup); 
    hashes = std::move (hashesBackup);
    lists = std::move (listsBackup);
    pendingLog.clear();    // Wipe pendingLog
    inTransaction = false; // Change status back to false to indicate transaction is complete 
    return true;
}















void keyValue::range(const std::string& start, const std::string& end) {
    // Implementation of the range function. Retrieve key-value pairs within the specified range.
    for (const auto& kv : data) { // Iterate through the data vector to find key-value pairs within the specified range.
        if (kv.first >= start && kv.first <= end) { // Check if the key is within the specified range.
            std::cout << kv.first << std::endl; // Print the key-value pair to standard output.
        }
    }
    std::cout << "END" << std::endl; // Print "END" to indicate the end of the range output. Gradebot requirement. 
}

bool keyValue::expire(const std::string& key, int seconds) {
    // Implementation of the expire function. Set an expiration time for the given key.
    
    return true; // Placeholder
    
}

void keyValue::hset(const std::string& hash, const std::string& key, const std::string& value) {
    // Implementation of the hset function. Set a field in a hash map.
    
}

void keyValue::hget(const std::string& hash, const std::string& key) {
    // Implementation of the hget function. Get a field from a hash map.
    
}

void keyValue::hgetall(const std::string& hash) {
    // Implementation of the hgetall function. Get all fields from a hash map.
    
}

void keyValue::ttl(const std::string& key) {
    // Implementation of the ttl function. Retrieve the remaining time to live for the given key.
    // This is a placeholder implementation. Actual TTL logic would require additional data structures and timing mechanisms.
    std::cout << "Remaining time to live for key: " << key << " is not implemented." << std::endl;
}

bool keyValue::incr(const std::string& key) {
    // Implementation of the incr function. Increment the value associated with the given key.
    
    int number = 0; 
    std::string newKey = "";

    if (exists(key)) { // Check if the key exists in the key-value store.
        std::string value = get(key); 
        number = std::stoi(key);    // Convert from string to integer
        number++;                   // Increment by 1
        newKey = std::to_string(number);  // Convert from integer to string
        del(key);           // Delete the old key-value pair before updating with the incremented key.
        set(newKey, value); // Convert the incremented value back to string and update it in the key-value store.
        return true;        // Return true after incrementing the value.
    }

    return false; // Return false if the key is not found.
}

bool keyValue::decr(const std::string& key) {
    // Implementation of the decr function. Decrement the value associated with the given key.
        int number = 0; 
    std::string newKey = "";

    if (exists(key)) { // Check if the key exists in the key-value store.
        std::string value = get(key); 
        number = std::stoi(key);    // Convert from string to integer
        number--;                   // Increment by 1
        newKey = std::to_string(number);  // Convert from integer to string
        del(key);           // Delete the old key-value pair before updating with the incremented key.
        set(newKey, value); // Convert the incremented value back to string and update it in the key-value store.
        return true;        // Return true after incrementing the value.
    }

    return false;
}


void keyValue::flushdb() {
    // Implementation of the flushdb function. Clear all key-value pairs from the database.
    data.clear(); // Clear the in-memory data vector to remove all key-value pairs.
    std::ofstream outputFile("data.db", std::ios::trunc); // Open the data.db file in truncate mode to clear its content.
    outputFile.close(); // Close the data.db file after clearing its content.
}