#include <iostream>

using namespace std;

template<typename T>
class stack<T> {
private:
    struct Node{
        T data;
        Node* next;
    };
    
    Node *head;
    size_t count;

public:
    stack();
    ~stack();

    void pop();
    void push(const T node);
    T &top() const;


    bool empty() const;
    size_t size() const;
    void print() const;
};

template <typename T>
stack<T>::stack() : head(nullptr), count(0) {}

template <typename T>
stack<T>::~stack()
{
    while(!empty()) {
        pop();
    }
}

template <typename T>
bool stack<T>::empty() const { return head==nullptr; }

template <typename T>
size_t stack<T>::size() const { return count; }

template <typename T>
void stack<T>::print() const
{
    Node* ptr = head;
    while(ptr != nullptr) {
        std::cout << ptr->data << std::endl;
        ptr = ptr->next;
    }
}

template <typename T>
void stack<T>::pop() {
    if(empty()) return;

    Node* temp = head;
    head = head->next;
    delete temp;
    count--;
}

template <typename T>
void stack<T>::push(T node) {
    Node *temp = new Node{node, head};
    head = temp;
    count++;
}

template <typename T>
T &stack<T>::top() const {
    return head->data;
}



int main() {
    stack<int> stk;
    stk.push(100);
    stk.push(300);

    stk.print();

    int get_Data = stk.top();
    cout << "get_data = " << get_Data << endl;
    stk.pop();

    stk.print();
}