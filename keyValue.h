 #include <iostream>
#include <sstream> 
#include <vector> 
#include <string>
using namespace std;

class keyValue {
public:
    keyValue(); // Constructor
    void set(const string& key, const string& value);   // Function to store a key-value pair
    string get(const string& key);  // Function to retrieve the value associated with a key
    void del(const string& key);    // Function to delete a key-value pair
    bool exists(const string& key); // Function to check if a key exists

    void expire(const string& key, int seconds); // Function to set an expiration time for a key
    void ttl(const string& key); // Function to retrieve the remaining time to live for a key
    void range(const string& start, const string& end); // Function to retrieve key-value pairs within a specified range

    void hset(const string& hash, const string& key, const string& value); // Function to set a field in a hash map
    void hget(const string& hash, const string& key); // Function to get a field from a hash map
    void hgetall(const string& hash); // Function to get all fields from a hash map
    void incr(const string& key); // Function to increment the value associated with a key
    void decr(const string& key); // Function to decrement the value associated with a key
    void flushdb(); // Function to clear all key-value pairs from the database
    void updatedb(vector<pair<string, string>>& data); // Function to update the database file with the current key-value pairs
    
private:
    vector<pair<string, string>> data;
};