#include <iostream>
#include <stdexcept>
#include <cstddef>

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
    };

    Node* head;
    Node* tail;
    size_t count;

public:
    Queue();
    ~Queue();

    void push(const T& data);
    void pop();

    T& front();
    const T& front() const;

    bool empty() const;
    size_t size() const;
    void print() const;
};

template <typename T>
Queue<T>::Queue() : head(nullptr), tail(nullptr), count(0) {}

template <typename T>
Queue<T>::~Queue() {
    while (!empty())
        pop();
}

template <typename T>
void Queue<T>::push(const T& data) {
    Node* node = new Node{data, nullptr};

    if (empty()) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++count;
}

template <typename T>
void Queue<T>::pop() {
    if (empty())
        throw std::runtime_error("queue is empty");

    Node* temp = head;
    head = head->next;
    delete temp;
    --count;

    if (head == nullptr)
        tail = nullptr;
}

template <typename T>
T& Queue<T>::front() {
    if (empty())
        throw std::runtime_error("queue is empty");
    return head->data;
}

template <typename T>
const T& Queue<T>::front() const {
    if (empty())
        throw std::runtime_error("queue is empty");
    return head->data;
}

template <typename T>
bool Queue<T>::empty() const {
    return head == nullptr;
}

template <typename T>
size_t Queue<T>::size() const {
    return count;
}

template <typename T>
void Queue<T>::print() const {
    Node* ptr = head;
    while (ptr) {
        std::cout << ptr->data << '\n';
        ptr = ptr->next;
    }
}

int main() {
    Queue<int> q;
    q.push(100);
    q.push(300);

    q.print();
    std::cout << "front: " << q.front() << '\n';

    q.pop();
    q.print();
}
