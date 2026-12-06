 #include <iostream>
#include <sstream> 
#include <vector> 
#include <string>

class keyValue {
public:
    keyValue(); // Constructor
    void set(const std::string& key, const std::string& value);   // Function to store a key-value pair
    std::string get(const std::string& key);  // Function to retrieve the value associated with a key
    bool del(const std::string& key);    // Function to delete a key-value pair
    bool exists(const std::string& key); // Function to check if a key exists
    void expire(const std::string& key, int seconds); // Function to set an expiration time for a key
    void ttl(const std::string& key); // Function to retrieve the remaining time to live for a key
    void range(const std::string& start, const std::string& end); // Function to retrieve key-value pairs within a specified range

    void hset(const std::string& hash, const std::string& key, const std::string& value); // Function to set a field in a hash map
    void hget(const std::string& hash, const std::string& key); // Function to get a field from a hash map
    void hgetall(const std::string& hash); // Function to get all fields from a hash map
    bool incr(const std::string& key); // Function to increment the value associated with a key
    bool decr(const std::string& key); // Function to decrement the value associated with a key
    void flushdb(); // Function to clear all key-value pairs from the database
    void updatedb(std::vector<std::pair<std::string, std::string>>& data); // Function to update the database file with the current key-value pairs
    
private:
    std::vector<std::pair<std::string, std::string>> data;
};