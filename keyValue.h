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

    void updatedb(vector<pair<string, string>>& data); // Function to update the database file with the current key-value pairs
    
private:
    vector<pair<string, string>> data;
};