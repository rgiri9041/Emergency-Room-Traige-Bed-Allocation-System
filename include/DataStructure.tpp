#ifndef DATA_STRUCTURES_TPP
#define DATA_STRUCTURES_TPP

#include <vector>
#include <functional>
#include <string>
#include <utility>
#include <stdexcept>

// A custom singly linked list. It owns its nodes, so it implements the
// destructor, copy constructor and copy assignment operator (Rule of Three).
template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& value) : data(value), next(nullptr) {}
    };
    Node* head;
    std::size_t count;

    // Removes every node and resets the list to an empty state.
    void clear() {
        while (head) { Node* old = head; head = head->next; delete old; }
        count = 0;
    }
public:
    LinkedList() : head(nullptr), count(0) {}

    // Copy constructor makes independent nodes containing copied values.
    LinkedList(const LinkedList& other) : head(nullptr), count(0) {
        for (Node* p = other.head; p; p = p->next) pushBack(p->data);
    }

    // Assignment first builds a copy, then swaps ownership (safe self-assignment).
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) { LinkedList copy(other); swap(copy); }
        return *this;
    }

    // Destructor releases all dynamically allocated nodes.
    ~LinkedList() { clear(); }

    // Swaps two lists without copying their nodes.
    void swap(LinkedList& other) noexcept {
        std::swap(head, other.head); std::swap(count, other.count);
    }

    // Adds a new value at the end; used for chronological treatment events.
    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (!head) head = node;
        else { Node* p = head; while (p->next) p = p->next; p->next = node; }
        ++count;
    }

    // Calls the supplied function for each value from first to last.
    template <typename Function>
    void forEach(Function action) const { for (Node* p = head; p; p = p->next) action(p->data); }

    // Returns the number of stored events.
    std::size_t size() const { return count; }

    // Removes all events, for example before loading a saved event file.
    void clearAll() { clear(); }
};

// A custom max-priority heap. Higher-priority values rise to the root.
// Compare(a,b) must return true when a should be served before b.
template <typename T>
class PriorityQueue {
private:
    std::vector<T> heap;
    std::function<bool(const T&, const T&)> compare;

    // Moves a newly inserted item upward until the heap rule is restored.
    void siftUp(std::size_t index) {
        while (index > 0) {
            std::size_t parent = (index - 1) / 2;
            if (!compare(heap[index], heap[parent])) break;
            std::swap(heap[index], heap[parent]); index = parent;
        }
    }

    // Moves the root downward after removal to restore the heap rule.
    void siftDown(std::size_t index) {
        while (true) {
            std::size_t left = index * 2 + 1, right = left + 1, best = index;
            if (left < heap.size() && compare(heap[left], heap[best])) best = left;
            if (right < heap.size() && compare(heap[right], heap[best])) best = right;
            if (best == index) break;
            std::swap(heap[index], heap[best]); index = best;
        }
    }
public:
    // The comparator is supplied by the application for its patient rules.
    explicit PriorityQueue(std::function<bool(const T&, const T&)> rule) : compare(rule) {}

    // Inserts a value in O(log n) time.
    void push(const T& value) { heap.push_back(value); siftUp(heap.size() - 1); }

    // Removes and returns the most urgent value; throws if the queue is empty.
    T pop() {
        if (heap.empty()) throw std::runtime_error("Priority queue is empty.");
        T result = heap.front(); heap.front() = heap.back(); heap.pop_back();
        if (!heap.empty()) siftDown(0);
        return result;
    }

    // Returns the highest-priority value without removing it.
    const T& top() const {
        if (heap.empty()) throw std::runtime_error("Priority queue is empty.");
        return heap.front();
    }

    // Reports whether there are no waiting values.
    bool empty() const { return heap.empty(); }
    std::size_t size() const { return heap.size(); }
    void clear() { heap.clear(); }
};

// A custom hash table maps unique string keys (case IDs) to values.
// Buckets are vectors; collisions are handled by storing multiple pairs.
template <typename T>
class HashTable {
private:
    std::vector<std::vector<std::pair<std::string, T>>> buckets;
    std::size_t count;

    // Hashes a string into a valid bucket index.
    std::size_t indexFor(const std::string& key) const {
        return std::hash<std::string>{}(key) % buckets.size();
    }
public:
    // Creates a table with a fixed number of buckets.
    explicit HashTable(std::size_t bucketCount = 101) : buckets(bucketCount ? bucketCount : 1), count(0) {}

    // Inserts a key/value pair; duplicate keys are rejected.
    bool insert(const std::string& key, const T& value) {
        auto& bucket = buckets[indexFor(key)];
        for (const auto& item : bucket) if (item.first == key) return false;
        bucket.push_back({key, value}); ++count; return true;
    }

    // Finds a value by key and returns a pointer, or nullptr when absent.
    T* find(const std::string& key) {
        auto& bucket = buckets[indexFor(key)];
        for (auto& item : bucket) if (item.first == key) return &item.second;
        return nullptr;
    }

    // Const version of find is safe to use from read-only functions.
    const T* find(const std::string& key) const {
        const auto& bucket = buckets[indexFor(key)];
        for (const auto& item : bucket) if (item.first == key) return &item.second;
        return nullptr;
    }

    // Erases a key/value pair and reports whether it existed.
    bool erase(const std::string& key) {
        auto& bucket = buckets[indexFor(key)];
        for (auto it = bucket.begin(); it != bucket.end(); ++it)
            if (it->first == key) { bucket.erase(it); --count; return true; }
        return false;
    }

    // Visits every stored key and value, useful for reports and queue rebuilding.
    template <typename Function>
    void forEach(Function action) const {
        for (const auto& bucket : buckets) for (const auto& item : bucket) action(item.first, item.second);
    }

    std::size_t size() const { return count; }
};

#endif
