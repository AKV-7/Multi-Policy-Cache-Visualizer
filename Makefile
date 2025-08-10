CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Individual cache implementations
lru: lru_cache.cpp
	$(CXX) $(CXXFLAGS) -o lru_cache lru_cache.cpp

lfu: lfu_cache.cpp
	$(CXX) $(CXXFLAGS) -o lfu_cache lfu_cache.cpp

fifo: fifo_cache.cpp
	$(CXX) $(CXXFLAGS) -o fifo_cache fifo_cache.cpp

# Comparison program
comparison: cache_comparison.cpp
	$(CXX) $(CXXFLAGS) -o cache_comparison cache_comparison.cpp

# Build all
all: lru lfu fifo comparison

# Run individual tests
test-lru: lru
	./lru_cache

test-lfu: lfu
	./lfu_cache

test-fifo: fifo
	./fifo_cache

test-comparison: comparison
	./cache_comparison

# Run all tests
test: all
	@echo "=== Testing LRU Cache ==="
	./lru_cache
	@echo ""
	@echo "=== Testing LFU Cache ==="
	./lfu_cache
	@echo ""
	@echo "=== Testing FIFO Cache ==="
	./fifo_cache
	@echo ""
	@echo "=== Running Comparison ==="
	./cache_comparison

# Clean compiled files
clean:
	rm -f lru_cache lfu_cache fifo_cache cache_comparison

.PHONY: all test test-lru test-lfu test-fifo test-comparison clean