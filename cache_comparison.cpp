#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
using namespace std::chrono;

// Include the cache implementations (you would normally use headers)
// For this demo, I'll include simplified versions

class SimpleLRU {
private:
    int capacity, size;
    vector<pair<int, int>> cache;
    
public:
    SimpleLRU(int cap) : capacity(cap), size(0) {}
    
    int get(int key) {
        for (int i = 0; i < size; i++) {
            if (cache[i].first == key) {
                // Move to front
                auto temp = cache[i];
                for (int j = i; j > 0; j--) {
                    cache[j] = cache[j-1];
                }
                cache[0] = temp;
                return temp.second;
            }
        }
        return -1;
    }
    
    void put(int key, int value) {
        // Check if key exists
        for (int i = 0; i < size; i++) {
            if (cache[i].first == key) {
                cache[i].second = value;
                // Move to front
                auto temp = cache[i];
                for (int j = i; j > 0; j--) {
                    cache[j] = cache[j-1];
                }
                cache[0] = temp;
                return;
            }
        }
        
        // New key
        if (size < capacity) {
            cache.resize(size + 1);
            size++;
        }
        
        // Shift elements and insert at front
        for (int i = size - 1; i > 0; i--) {
            cache[i] = cache[i-1];
        }
        cache[0] = {key, value};
    }
};

class SimpleFIFO {
private:
    int capacity, size, front;
    vector<pair<int, int>> cache;
    
public:
    SimpleFIFO(int cap) : capacity(cap), size(0), front(0) {
        cache.resize(cap);
    }
    
    int get(int key) {
        for (int i = 0; i < size; i++) {
            int idx = (front + i) % capacity;
            if (cache[idx].first == key) {
                return cache[idx].second;
            }
        }
        return -1;
    }
    
    void put(int key, int value) {
        // Check if key exists
        for (int i = 0; i < size; i++) {
            int idx = (front + i) % capacity;
            if (cache[idx].first == key) {
                cache[idx].second = value;
                return;
            }
        }
        
        // New key
        if (size < capacity) {
            int idx = (front + size) % capacity;
            cache[idx] = {key, value};
            size++;
        } else {
            // Replace oldest
            cache[front] = {key, value};
            front = (front + 1) % capacity;
        }
    }
};

// Performance testing function
void performanceTest() {
    const int CACHE_SIZE = 100;
    const int NUM_OPERATIONS = 10000;
    
    SimpleLRU lru(CACHE_SIZE);
    SimpleFIFO fifo(CACHE_SIZE);
    
    vector<pair<int, int>> operations;
    
    // Generate random operations
    srand(time(nullptr));
    for (int i = 0; i < NUM_OPERATIONS; i++) {
        int key = rand() % (CACHE_SIZE * 2);  // 50% hit rate expected
        int value = rand() % 1000;
        operations.push_back({key, value});
    }
    
    cout << "=== Performance Comparison ===" << endl;
    cout << "Cache Size: " << CACHE_SIZE << endl;
    cout << "Operations: " << NUM_OPERATIONS << endl << endl;
    
    // Test LRU
    auto start = high_resolution_clock::now();
    int lru_hits = 0;
    
    for (auto& op : operations) {
        if (lru.get(op.first) != -1) {
            lru_hits++;
        } else {
            lru.put(op.first, op.second);
        }
    }
    
    auto end = high_resolution_clock::now();
    auto lru_time = duration_cast<microseconds>(end - start);
    
    // Test FIFO
    start = high_resolution_clock::now();
    int fifo_hits = 0;
    
    for (auto& op : operations) {
        if (fifo.get(op.first) != -1) {
            fifo_hits++;
        } else {
            fifo.put(op.first, op.second);
        }
    }
    
    end = high_resolution_clock::now();
    auto fifo_time = duration_cast<microseconds>(end - start);
    
    // Results
    cout << "LRU Results:" << endl;
    cout << "  Hit Rate: " << (double)lru_hits / NUM_OPERATIONS * 100 << "%" << endl;
    cout << "  Time: " << lru_time.count() << " microseconds" << endl << endl;
    
    cout << "FIFO Results:" << endl;
    cout << "  Hit Rate: " << (double)fifo_hits / NUM_OPERATIONS * 100 << "%" << endl;
    cout << "  Time: " << fifo_time.count() << " microseconds" << endl << endl;
    
    cout << "Winner: ";
    if (lru_hits > fifo_hits) {
        cout << "LRU (better hit rate)" << endl;
    } else if (fifo_hits > lru_hits) {
        cout << "FIFO (better hit rate)" << endl;
    } else {
        cout << "Tie in hit rate" << endl;
    }
}

int main() {
    cout << "=== Cache Algorithm Comparison ===" << endl << endl;
    
    // Basic functionality demo
    SimpleLRU lru(3);
    SimpleFIFO fifo(3);
    
    cout << "Adding keys 1, 2, 3 to both caches..." << endl;
    lru.put(1, 10); fifo.put(1, 10);
    lru.put(2, 20); fifo.put(2, 20);
    lru.put(3, 30); fifo.put(3, 30);
    
    cout << "Accessing key 1..." << endl;
    cout << "LRU get(1): " << lru.get(1) << endl;
    cout << "FIFO get(1): " << fifo.get(1) << endl;
    
    cout << "Adding key 4 (will cause eviction)..." << endl;
    lru.put(4, 40); fifo.put(4, 40);
    
    cout << "Checking if key 2 still exists:" << endl;
    cout << "LRU get(2): " << lru.get(2) << endl;
    cout << "FIFO get(2): " << fifo.get(2) << endl;
    
    cout << endl;
    
    // Performance comparison
    performanceTest();
    
    return 0;
}