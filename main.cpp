#include <iostream>
#include <sstream> 
#include <vector> 
#include <string>
#include "keyValue.h" // Include the header file for the keyValue class
using namespace std;

int main() {
    
    keyValue kv; // Create an instance of the keyValue class
    string line; // Variable to hold each line of input

    std::cout << "Enter commands (SET, GET, EXIT, etc.):" << std::endl; // FOR ME TESTING ONLY, MUST REMOVE LATER FOR GRADEBOT TESTING

    // Read entered inputType from standard input 
    while (getline(cin, line)) { 
        stringstream ss(line);
        string kvCommand;
        ss >> kvCommand; // Take the first word from the line. This word will the command type (e.g., SET, GET, EXIT, etc.)

        if (kvCommand == "SET") {
            string key, value;  // Variables to hold the key and value
            ss >> key >> value; // Read the key and value from the input line
            kv.set(key, value); // Call the set function of the keyValue class

        } else if (kvCommand == "GET") {
            string key;
            string value;
            ss >> key;
            value = kv.get(key); // Call the get function of the keyValue class to retrieve the value associated with the given key
            if (!value.empty()) { // Check if the value is not empty (i.e., the key exists)
                cout << value << endl; // Print the retrieved value to standard output
            } else {
                cout << "nil" << endl; // Print a message indicating that the key was not found
            }

        } else if (kvCommand == "EXIT") {
            break; // Exit the loop and gracefully terminate the program

        } else if (kvCommand == "DEL") {
            string key;
            ss >> key;
            kv.del(key);
       
        } else if (kvCommand == "EXISTS") {
            string key; 
            ss >> key; 
            kv.exists(key); // Call the exists function of the keyValue class to check if the key exists
       
        } else if (kvCommand == "MSET") {
            string key, value;
            while (ss >> key >> value) { // Read multiple key-value pairs from the input line
                kv.set(key, value); // Call the set function of the keyValue class for each key-value pair
            }
    
        } else if (kvCommand == "MGET") {
            string key, value;
            while (ss >> key) { // Read multiple keys from the input line
                value = kv.get(key); // Call the get function of the keyValue class for each key
                cout << value << endl; // Print the retrieved value 
            }

        } else if (kvCommand == "EXPIRE") {
            string key;
            int seconds;
            ss >> key >> seconds; // Read the key and expiration time in seconds from the input
            kv.expire(key, seconds); // Call the expire function of the keyValue class to set the expiration time for the given key

        } else if (kvCommand == "TTL") {
            string key;
            ss >> key; // Read the key from the input line
            kv.ttl(key); // Call the ttl function of the keyValue class to retrieve the remaining time to live

        } else if (kvCommand == "RANGE") {

            string start, end;
            ss >> start >> end; // Read the start and end keys from the input line
            kv.range(start, end); // Call the range function of the keyValue class to retrieve key-value pairs within the specified range
        
        } else if (kvCommand == "BEGIN") {

        } else if (kvCommand == "COMMIT") {
        
        } else if (kvCommand == "ABORT") {

        } else if (kvCommand == "HSET") {
            //sets a field in a hash map
            string hash, key, value;
            ss >> hash >> key >> value; // Read the hash, key, and value from the input line
            kv.hset(hash, key, value); 
        } else if (kvCommand == "HGET") {

        } else if (kvCommand == "HGETALL") {
        
        } else if (kvCommand == "LPUSH") {
        
        } else if (kvCommand == "RPUSH") {  
        
        } else if (kvCommand == "LRANGE") {
        
        } else if (kvCommand == "INCR") {
        string key;
        ss >> key; 
        kv.incr(key); // Call the incr function of the keyValue class to increment the value associated with the given key

        } else if (kvCommand == "DECR") {
        string key;
        ss >> key; 
        kv.decr(key); // Call the decr function of the keyValue class to decrement the value associated with the given key

        } else if (kvCommand == "FLUSHDB") {
        kv.flushdb(); // Call the flushdb function of the keyValue class to clear all key-value pairs from the database

        } else { // No matching command found, prints an error message
            cout << "Invalid command: " << kvCommand << endl;
        }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    }
    return 0;
}