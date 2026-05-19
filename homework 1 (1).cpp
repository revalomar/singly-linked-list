#include <iostream>
using namespace std;
template <typename E>
class SLLNode {
public:
    E elem;
    SLLNode<E>* next;
    
    SLLNode(E value) {
        elem = value;
        next = nullptr;
    }
};
template <typename E>
class SLL {
private:
    SLLNode<E>* head;

public:
    SLL() {
        head = nullptr;
    }
    ~SLL() {
        SLLNode<E>* current = head;
        while (current != nullptr) {
            SLLNode<E>* temp = current;
            current = current->next;
            delete temp;
        }
    }
    SLL(E A[], int size) {
        head = nullptr;
        for (int i = 0; i < size; i++) {
            addLast(A[i]);
        }
    }
    bool empty() {
        return head == nullptr;
    }
    E front() {
        if (empty()) {
            cout << "list is empty"<<endl;
                return 0;
        }
        return head->elem;
    }
    void addLast(E e) {
        SLLNode<E>* node = new SLLNode<E>(e);
        if (!head) {
            head = node;
        }
        else {
            SLLNode<E>* ptr = head;
            while (ptr->next) ptr = ptr->next;
            ptr->next = node;
        }
    }
    void removeLast() {
        if (!head) return;
        if (!head->next) {
            delete head;
            head = nullptr;
            return;
        }
        SLLNode<E>* ptr = head;
        while (ptr->next->next) ptr = ptr->next;
        delete ptr->next;
        ptr->next = nullptr;
    }
    void insertBefore(E e1, E e2) {
        if (!head) return;
        if (head->elem == e2) {
            SLLNode<E>* node = new SLLNode<E>(e1);
            node->next = head;
            head = node;
            return;
        }
        SLLNode<E>* ptr = head;
        while (ptr->next && ptr->next->elem != e2)
            ptr = ptr->next;
        if (!ptr->next) return;
        SLLNode<E>* node = new SLLNode<E>(e1);
        node->next = ptr->next;
        ptr->next = node;
    }
    void sort() {
        if (head == nullptr || head->next == nullptr) return;
        bool swapped;
        SLLNode<E>* ptr;
        SLLNode<E>* lptr = nullptr;
        do {
            swapped = false;
            ptr = head;
            while (ptr->next != lptr) {
                if (ptr->elem > ptr->next->elem) {
                    E temp = ptr->elem;
                    ptr->elem = ptr->next->elem;
                    ptr->next->elem = temp;
                    swapped = true;
                }
                ptr = ptr->next;
            }
            lptr = ptr;
        } while (swapped);
    }
    bool exists(E e) {
        SLLNode<E>* ptr = head;
        while (ptr) {
            if (ptr->elem == e) return true;
            ptr = ptr->next;
        }
        return false;
    }
    void remove(E e) {
        while (head && head->elem == e) {
            SLLNode<E>* temp = head;
            head = head->next;
            delete temp;
        }
        SLLNode<E>* ptr = head;
        while (ptr && ptr->next) {
            if (ptr->next->elem == e) {
                SLLNode<E>* temp = ptr->next;
                ptr->next = temp->next;
                delete temp;
            }
            else {
                ptr = ptr->next;
            }
        }
    }
    void print() {
        SLLNode<E>* ptr = head;
        while (ptr) {
            cout << ptr->elem << " ";
            ptr = ptr->next;
        }
        cout << endl;
    }
    bool isEqual(const SLL<E>& Other) {
        SLLNode<E>* p1 = head;
        SLLNode<E>* p2 = Other.head;
        while (p1 && p2) {
            if (p1->elem != p2->elem) return false;
            p1 = p1->next;
            p2 = p2->next;
        }
        return (!p1 && !p2);
    }
    E* SLLToArray() {
        int size = 0;
        SLLNode<E>* ptr = head;
        while (ptr) {
            size++;
            ptr = ptr->next;
        }
        E* arr = new E[size];
        ptr = head;
        int i = 0;
        while (ptr) {
            arr[i++] = ptr->elem;
            ptr = ptr->next;
        }
        return arr;
    }
};
int main() {
    int K[5] = { 5, 8,4,1,9 };
    SLL<int> b(K, 5);
    int* A = b.SLLToArray();
    for (int i = 0; i < 5; i++) cout << A[i];
    cout << endl;
    b.print();
    b.removeLast();
    b.addLast(17);
    b.print();
    b.insertBefore(4, 8);
    b.remove(1);
    b.sort();
    b.print();
    int* A2 = b.SLLToArray();  
    delete[] A2; 

    return 0;
}

