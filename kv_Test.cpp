#include <iostream>
#include <sstream> 
#include <vector> 
#include <cassert>
#include <string>
#include "keyValue.h" 

int main() {

keyValue kv; // Create an instance of the keyValue class

// Test SET

kv.set("key1", "value1");

// Test GET
std::string value;
assert(kv.get("key1") == "value1"); // Check if the value associated with "key1" is "value1"

// Test EXISTS
assert(kv.exists("key1") == true); // Check if "key1" exists in the key-value store

// Test DEL
assert(kv.del("key1") == true); // Delete "key1" and check if it was successful


std::cout << "All tests passed" << std::endl; // Print a message indicating that all tests passed

    return 0; // Exit the program gracefully
}