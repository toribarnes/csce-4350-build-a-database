# Build a Database: The Simple Key-Value Store
This project implements a basic persistent key-value store that supports set and get commands using append-only storage. 

## Build
`make`

## Run
./kv

## Commands
| Command | Description |
| --- | --- |
| SET <key> <value>| Stores a value with a key | 
| GET <key> | Retrieves a value | 
| EXIT | Gracefully closes the program | 
| DEL <key> | Removes a key | 
| EXISTS <key> | Checks if a key exists | 
| MSET <k1> <v1> ... | Sets multiple key-value pairs at once| 
| MGET <k1> <v1> ... | Retrieves multiple keys at once | 
| RANGE <start> <end>| Retrieves keys within a lexicographical range | 
| BEGIN | Starts a transaction block | 
| COMMIT | Saves the transaction block to disk | 
| ABORT | Rolls back the block | 
| HSET <hash> <key> <value>| Sets a field in a hash map | 
| HGET <hash> <key> | Gets a hash field | 
| HGETALL <hash> | Gets all fields in a hash | 
| LPUSH <key> <value> | Prepends to a list|
| RPUSH <key> <value> | Appends to a list |
| LRANGE <key> <start> <stop> | Returns a range of elements from a list |
| INCR <key> | Increments a numeric key |
| DECR <key> | Decrements a numeric key |
| FLUSHDB | Deletes all keys and empties the database |

## Compiling & Running Tests
```
g++ -std=c++17 -o test kv_Test.cpp keyValue.cpp
./test
```
