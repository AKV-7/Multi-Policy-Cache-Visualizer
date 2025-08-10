#include <iostream>
#include <unordered_map>
#include <list>
using namespace std;

class LRUCache {
private:
    int capacity;
    list<pair<int, int>> cache;  // doubly linked list to store key-value pairs
    unordered_map<int, list<pair<int, int>>::iterator> map;  // hash map for O(1) access
    
public:
    LRUCache(int capacity) : capacity(capacity) {}
    
    int get(int key) {
        if (map.find(key) == map.end()) {
            return -1;  // key not found
        }
        
        // Move accessed item to front (most recently used)
        auto it = map[key];
        int value = it->second;
        cache.erase(it);
        cache.push_front({key, value});
        map[key] = cache.begin();
        
        return value;
    }
    
    void put(int key, int value) {
        if (map.find(key) != map.end()) {
            // Key exists, update value and move to front
            auto it = map[key];
            cache.erase(it);
            cache.push_front({key, value});
            map[key] = cache.begin();
        } else {
            // New key
            if (cache.size() >= capacity) {
                // Remove least recently used (last element)
                auto last = cache.back();
                map.erase(last.first);
                cache.pop_back();
            }
            
            // Add new item to front
            cache.push_front({key, value});
            map[key] = cache.begin();
        }
    }
    
    void display() {
        cout << "LRU Cache (most recent -> least recent): ";
        for (auto& item : cache) {
            cout << "[" << item.first << ":" << item.second << "] ";
        }
        cout << endl;
    }
    
    int size() {
        return cache.size();
    }
};

// Test function
int main() {
    LRUCache lru(3);
    
    cout << "=== LRU Cache Demo ===" << endl;
    
    lru.put(1, 10);
    lru.put(2, 20);
    lru.put(3, 30);
    lru.display();
    
    cout << "Get key 1: " << lru.get(1) << endl;
    lru.display();
    
    lru.put(4, 40);  // This will evict key 2 (least recently used)
    lru.display();
    
    cout << "Get key 2: " << lru.get(2) << endl;  // Should return -1
    cout << "Get key 1: " << lru.get(1) << endl;
    cout << "Get key 3: " << lru.get(3) << endl;
    cout << "Get key 4: " << lru.get(4) << endl;
    
    return 0;
}