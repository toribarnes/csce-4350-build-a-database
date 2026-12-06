#include <iostream>
#include <algorithm>
#include <sstream> 
#include <vector> 
#include <string>
#include <fstream>
#include <filesystem>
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
            for (const auto& l : txBlock) {
                apply(l); txBlock.clear(); }
        } else if (inBlock) {
            txBlock.push_back(line);
        } else {
            apply(line); } // Reads and repopulates memory using data.db
        }
        in.close(); // Close file 

        if(inBlock) std::filesystem::resize_file("data.db", blockStart); 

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
    } else if (command == "LPOP") {
        auto it = lists.find(key);
        if (it != lists.end() && !it->second.empty()) {
            it->second.pop_front();                 // remove the first element
                if (it->second.empty()) lists.erase(it); // don't leave an empty list behind
        }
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
        for (const auto& line : pendingLog) txBlock += line + "\n"; // Adds every log within pendingLog to the transaction block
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
    
    std::vector<std::string> keys;

    for (const auto& kv : data) {
        if (kv.first >= start && (end.empty() || kv.first <= end)) {
            keys.push_back(kv.first);
        }
    }

    std::sort(keys.begin(), keys.end());      // put keys in alphabetical order
    for (const auto& k : keys) std::cout << k << std::endl;
    std::cout << "END" << std::endl;    
}


bool keyValue::expire(const std::string& key, int seconds) {
    // Implementation of the expire function. Set an expiration time for the given key.
    
    return true; // Placeholder
    
}

void keyValue::hset(const std::string& hash, const std::string& key, const std::string& value) {
    // Implementation of the hset function. Set a field in a hash map.
    std::string line = "HSET " + hash + " " + key + " " + value;
    apply(line);
    append(line); 
}

void keyValue::hget(const std::string& hash, const std::string& key) {
    auto h = hashes.find(hash); // returns iterator
    if (h != hashes.end()) {    // Looks for hash
        auto f = h->second.find(key);   // h->second inner map 
        if (f != h->second.end()) {
            std::cout << f->second << std::endl;
            return;
        }
    }
    std::cout << "nil" << std::endl; // Could not find hash
}

// Gets all fields in a hash
void keyValue::hgetall(const std::string& hash) {
    auto h = hashes.find(hash);
    if (h == hashes.end()) return;
    for (const auto& [field, value] : h->second) // Iterates through and outputs all fields associated with the hash
        std::cout << field << " " << value << std::endl; 
}

void keyValue::ttl(const std::string& key) {
    // Implementation of the ttl function. Retrieve the remaining time to live for the given key.
    // This is a placeholder implementation. Actual TTL logic would require additional data structures and timing mechanisms.
    std::cout << "Remaining time to live for key: " << key << " is not implemented." << std::endl;
}

std::optional<int> keyValue::incr(const std::string& key) {
    // Implementation of the incr function. Increment the value associated with the given key.
    int number = 0;
    if (exists(key)) {
        try { number = std::stoi(get(key)); }
        catch (...) { return false; }       // catch if value isn't a number
    }
    number++;
    set(key, std::to_string(number));   // convert number to string, decrement, and set
    return number;
}

std::optional<int> keyValue::decr(const std::string& key) {
    // Implementation of the decr function. Decrement the value associated with the given key.
    int number = 0;

    if (exists(key)) {  // Check if exists
        try { number = std::stoi(get(key)); }   // Convert string to number
        catch (...) { return false; }       // catch if value isn't a number
    }
    number--;
    set(key, std::to_string(number));   // convert number to string, decrement, and set
    return number;
}


void keyValue::flushdb() {
    // Implementation of the flushdb function. Clear all key-value pairs from the database.
    data.clear(); // Clear the in-memory data vector to remove all key-value pairs.
    std::ofstream outputFile("data.db", std::ios::trunc); // Open the data.db file in truncate mode to clear its content.
    outputFile.close(); // Close the data.db file after clearing its content.
}

// Left Push
void keyValue::lpush(const std::string& key, const std::string& value) {
    std::string line = "LPUSH " + key + " " + value;
    apply(line);
    append(line);
}

// Right Push
void keyValue::rpush(const std::string& key, const std::string& value) {
    std::string line = "RPUSH " + key + " " + value;
    apply(line);
    append(line);
}

// Find and output values in range
void keyValue::lrange(const std::string& key, int start, int stop) {
    auto it = lists.find(key); // Assign iterator
    if (it == lists.end()) return; 
    const std::deque<std::string>& l = it->second;

    int len = static_cast<int>(l.size());
    if (start < 0) start += len;            // -1 the last element
    if (stop  < 0) stop  += len;
    if (start < 0) start = 0;
    if (stop >= len) stop = len - 1;

    for (int i = start; i <= stop; ++i)     // if start > stop the loop doesn't run
        std::cout << l[i] << std::endl;
}

void keyValue::lpop(const std::string& key) {
    auto it = lists.find(key);
    if (it == lists.end() || it->second.empty()) {
        std::cout << "nil" << std::endl;
        return;
    }
    std::cout << it->second.front() << std::endl;   // print BEFORE apply removes it
    std::string line = "LPOP " + key;
    apply(line);
    append(line);
}