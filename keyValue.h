 #include <iostream>
#include <sstream> 
#include <vector> 
#include <string>
#include <chrono>
#include <optional>
#pragma once
#include <deque>
#include <map>

// Aliases for simplicity
using KVPairs = std::vector<std::pair<std::string, std::string>>; // vector for storing key value pairs
using HashMap = std::map<std::string, std::map<std::string, std::string>>;  // map for storing hashes
using ListMap = std::map<std::string, std::deque<std::string>>; // map for storing lists

class keyValue {
public:
    keyValue(); // Constructor
    void set(const std::string& key, const std::string& value);   // Function to store a key-value pair
    std::string get(const std::string& key);  // Function to retrieve the value associated with a key
    bool del(const std::string& key);    // Function to delete a key-value pair
    bool exists(const std::string& key); // Function to check if a key exists
    bool expire(const std::string& key, int seconds); // Function to set an expiration time for a key
    void ttl(const std::string& key); // Function to retrieve the remaining time to live for a key
    void range(const std::string& start, const std::string& end); // Function to retrieve key-value pairs within a specified range
    void lpop(const std::string& key);
    bool begin();
    bool commit();
    bool abort();
    void lpush(const std::string& key, const std::string& value);
    void rpush(const std::string& key, const std::string& value);
    void lrange(const std::string& key, int start, int stop);


    void hset(const std::string& hash, const std::string& key, const std::string& value); // Function to set a field in a hash map
    void hget(const std::string& hash, const std::string& key); // Function to get a field from a hash map
    void hgetall(const std::string& hash); // Function to get all fields from a hash map
    std::optional<int> incr(const std::string& key); // Function to increment the value associated with a key
    std::optional<int> decr(const std::string& key); // Function to decrement the value associated with a key
    void flushdb(); // Function to clear all key-value pairs from the database
    // REMOVING updatedb: void updatedb(std::vector<std::pair<std::string, std::string>>& data); 
    
private:
    KVPairs data; // declared vector using alias
    HashMap hashes; 
    ListMap lists;

    void apply(const std::string& line); // Updating memory only
    void append(const std::string& line); // for logging or holding in a transaction block
    void writeToDisk(const std:: string& text); // Writing memory to disk

    bool inTransaction = false; // Status for transactions
    std::vector<std::string> pendingLog; // log lines held until a commit occurs
    KVPairs dataBackup;   // Stored at begin function as a copy of the KVPairs container
    HashMap hashesBackup; // Stored at begin function as a copy of the HashMap container
    ListMap listsBackup;  // Stored at begin function as a copy of the listsBackup container

    std::optional<int64_t> expiresAt; // Optional indicates value can be empty or store a 64 bit integer timestamp
    std::vector<std::pair<std::string, int>> expiration; // key-value pair for holding key and it's expiration time
};