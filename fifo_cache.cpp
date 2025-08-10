#include <iostream>
#include <unordered_map>
#include <queue>
using namespace std;

class FIFOCache {
private:
    int capacity;
    queue<int> insertionOrder;  // queue to maintain insertion order
    unordered_map<int, int> cache;  // key -> value mapping
    
public:
    FIFOCache(int capacity) : capacity(capacity) {}
    
    int get(int key) {
        if (cache.find(key) == cache.end()) {
            return -1;  // key not found
        }
        return cache[key];
    }
    
    void put(int key, int value) {
        if (cache.find(key) != cache.end()) {
            // Key exists, just update the value
            cache[key] = value;
        } else {
            // New key
            if (cache.size() >= capacity) {
                // Remove the first inserted key (FIFO)
                int oldestKey = insertionOrder.front();
                insertionOrder.pop();
                cache.erase(oldestKey);
            }
            
            // Add new key
            cache[key] = value;
            insertionOrder.push(key);
        }
    }
    
    void display() {
        cout << "FIFO Cache (insertion order): ";
        queue<int> temp = insertionOrder;  // Copy queue for display
        while (!temp.empty()) {
            int key = temp.front();
            temp.pop();
            cout << "[" << key << ":" << cache[key] << "] ";
        }
        cout << endl;
    }
    
    int size() {
        return cache.size();
    }
};

// Test function
int main() {
    FIFOCache fifo(3);
    
    cout << "=== FIFO Cache Demo ===" << endl;
    
    fifo.put(1, 10);
    fifo.put(2, 20);
    fifo.put(3, 30);
    fifo.display();
    
    cout << "Get key 1: " << fifo.get(1) << endl;
    cout << "Get key 2: " << fifo.get(2) << endl;
    fifo.display();
    
    fifo.put(4, 40);  // This will evict key 1 (first in, first out)
    fifo.display();
    
    cout << "Get key 1: " << fifo.get(1) << endl;  // Should return -1
    cout << "Get key 2: " << fifo.get(2) << endl;
    cout << "Get key 3: " << fifo.get(3) << endl;
    cout << "Get key 4: " << fifo.get(4) << endl;
    
    return 0;
}