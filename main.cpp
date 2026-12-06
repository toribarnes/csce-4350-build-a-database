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
            ss >> key;
            cout << kv.get(key) << endl;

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
    
        } else if (kvCommand == "MGET") {
       
        } else if (kvCommand == "EXPIRE") {
        
        } else if (kvCommand == "TTL") {
        
        } else if (kvCommand == "RANGE") {
        
        } else if (kvCommand == "BEGIN") {

        } else if (kvCommand == "COMMIT") {
        
        } else if (kvCommand == "ABORT") {

        } else if (kvCommand == "HSET") {

        } else if (kvCommand == "HGET") {

        } else if (kvCommand == "HGETALL") {
        
        } else if (kvCommand == "LPUSH") {
        
        } else if (kvCommand == "RPUSH") {  
        
        } else if (kvCommand == "LRANGE") {
        
        } else if (kvCommand == "INCR") {
        
        } else if (kvCommand == "DECR") {

        } else if (kvCommand == "FLUSHDB") {
        
        } else { // No matching command found, prints an error message
            cout << "Invalid command: " << kvCommand << endl;
        }

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    }
    return 0;
}