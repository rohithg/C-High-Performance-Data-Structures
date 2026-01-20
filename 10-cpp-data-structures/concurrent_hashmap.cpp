#include <iostream>
#include <vector>
#include <mutex>
#include <shared_mutex>
#include <memory>
#include <functional>

/**
 * Thread-Safe Hash Map
 * Demonstrates: C++ templates, RAII, move semantics, concurrency
 */

template<typename K, typename V>
class ConcurrentHashMap {
private:
    struct Node {
        K key;
        V value;
        std::unique_ptr<Node> next;
        
        Node(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };
    
    struct Bucket {
        std::unique_ptr<Node> head;
        mutable std::shared_mutex mutex;
        
        void insert(const K& key, const V& value) {
            std::unique_lock<std::shared_mutex> lock(mutex);
            
            auto* current = &head;
            while (*current) {
                if ((*current)->key == key) {
                    (*current)->value = value;
                    return;
                }
                current = &(*current)->next;
            }
            
            *current = std::make_unique<Node>(key, value);
        }
        
        bool find(const K& key, V& value) const {
            std::shared_lock<std::shared_mutex> lock(mutex);
            
            auto* current = head.get();
            while (current) {
                if (current->key == key) {
                    value = current->value;
                    return true;
                }
                current = current->next.get();
            }
            return false;
        }
        
        bool remove(const K& key) {
            std::unique_lock<std::shared_mutex> lock(mutex);
            
            auto** current = &head;
            while (*current) {
                if ((*current)->key == key) {
                    *current = std::move((*current)->next);
                    return true;
                }
                current = &(*current)->next;
            }
            return false;
        }
    };
    
    std::vector<Bucket> buckets;
    std::hash<K> hasher;
    
    size_t getBucketIndex(const K& key) const {
        return hasher(key) % buckets.size();
    }

public:
    explicit ConcurrentHashMap(size_t bucket_count = 16) 
        : buckets(bucket_count) {}
    
    void insert(const K& key, const V& value) {
        buckets[getBucketIndex(key)].insert(key, value);
    }
    
    bool find(const K& key, V& value) const {
        return buckets[getBucketIndex(key)].find(key, value);
    }
    
    bool remove(const K& key) {
        return buckets[getBucketIndex(key)].remove(key);
    }
    
    // Move semantics
    ConcurrentHashMap(ConcurrentHashMap&& other) noexcept 
        : buckets(std::move(other.buckets)) {}
    
    ConcurrentHashMap& operator=(ConcurrentHashMap&& other) noexcept {
        if (this != &other) {
            buckets = std::move(other.buckets);
        }
        return *this;
    }
    
    // Delete copy
    ConcurrentHashMap(const ConcurrentHashMap&) = delete;
    ConcurrentHashMap& operator=(const ConcurrentHashMap&) = delete;
};

int main() {
    ConcurrentHashMap<std::string, int> map(32);
    
    map.insert("Alice", 25);
    map.insert("Bob", 30);
    map.insert("Charlie", 35);
    
    int age;
    if (map.find("Alice", age)) {
        std::cout << "Alice's age: " << age << std::endl;
    }
    
    map.remove("Bob");
    
    if (!map.find("Bob", age)) {
        std::cout << "Bob not found" << std::endl;
    }
    
    std::cout << "Concurrent HashMap demo complete!" << std::endl;
    return 0;
}
