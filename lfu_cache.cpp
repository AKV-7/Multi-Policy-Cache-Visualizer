#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <list>
using namespace std;

class LFUCache {
private:
    int capacity;
    int minFreq;
    unordered_map<int, int> keyToVal;      // key -> value
    unordered_map<int, int> keyToFreq;     // key -> frequency
    unordered_map<int, list<int>> freqToKeys;  // frequency -> list of keys with that frequency
    unordered_map<int, list<int>::iterator> keyToIter;  // key -> iterator in frequency list
    
public:
    LFUCache(int capacity) : capacity(capacity), minFreq(0) {}
    
    int get(int key) {
        if (keyToVal.find(key) == keyToVal.end()) {
            return -1;
        }
        
        // Update frequency
        updateFreq(key);
        return keyToVal[key];
    }
    
    void put(int key, int value) {
        if (capacity <= 0) return;
        
        if (keyToVal.find(key) != keyToVal.end()) {
            // Key exists, update value and frequency
            keyToVal[key] = value;
            updateFreq(key);
        } else {
            // New key
            if (keyToVal.size() >= capacity) {
                // Remove least frequently used key
                evictLFU();
            }
            
            // Add new key with frequency 1
            keyToVal[key] = value;
            keyToFreq[key] = 1;
            freqToKeys[1].push_back(key);
            keyToIter[key] = prev(freqToKeys[1].end());
            minFreq = 1;
        }
    }
    
private:
    void updateFreq(int key) {
        int freq = keyToFreq[key];
        
        // Remove key from current frequency list
        freqToKeys[freq].erase(keyToIter[key]);
        if (freqToKeys[freq].empty() && freq == minFreq) {
            minFreq++;
        }
        
        // Add key to new frequency list
        keyToFreq[key] = freq + 1;
        freqToKeys[freq + 1].push_back(key);
        keyToIter[key] = prev(freqToKeys[freq + 1].end());
    }
    
    void evictLFU() {
        // Remove the first key from minimum frequency list
        int keyToRemove = freqToKeys[minFreq].front();
        freqToKeys[minFreq].pop_front();
        
        keyToVal.erase(keyToRemove);
        keyToFreq.erase(keyToRemove);
        keyToIter.erase(keyToRemove);
    }
    
public:
    void display() {
        cout << "LFU Cache: ";
        for (auto& kv : keyToVal) {
            cout << "[" << kv.first << ":" << kv.second << "(f:" << keyToFreq[kv.first] << ")] ";
        }
        cout << endl;
    }
    
    int size() {
        return keyToVal.size();
    }
};

// Test function
int main() {
    LFUCache lfu(3);
    
    cout << "=== LFU Cache Demo ===" << endl;
    
    lfu.put(1, 10);
    lfu.put(2, 20);
    lfu.put(3, 30);
    lfu.display();
    
    cout << "Get key 1: " << lfu.get(1) << endl;
    cout << "Get key 1: " << lfu.get(1) << endl;  // Increase frequency of key 1
    lfu.display();
    
    lfu.put(4, 40);  // This will evict key 2 or 3 (least frequently used)
    lfu.display();
    
    cout << "Get key 2: " << lfu.get(2) << endl;
    cout << "Get key 1: " << lfu.get(1) << endl;
    cout << "Get key 3: " << lfu.get(3) << endl;
    cout << "Get key 4: " << lfu.get(4) << endl;
    
    return 0;
}