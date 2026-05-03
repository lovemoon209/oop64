#include <iostream>
#include <stdexcept>
#include <string>

template <typename T> bool hasDuplicates(T arr[], int size) {
  for (int i = 0; i < size - 1; ++i) {
    for (int j = i + 1; j < size; ++j) {
      if (arr[i] == arr[j])
        return true;
    }
  }
  return false;
}

template <typename T> class CircularDoublyList {
private:
  struct Node {
    T data;
    Node *next;
    Node *prev;
    Node(T val) : data(val), next(nullptr), prev(nullptr) {}
  };

  Node *head;
  size_t count;

public:
  CircularDoublyList() : head(nullptr), count(0) {}

  ~CircularDoublyList() { clear(); }

  void add(T val) {
    Node *newNode = new Node(val);
    if (!head) {
      head = newNode;
      head->next = head;
      head->prev = head;
    } else {
      Node *tail = head->prev;
      tail->next = newNode;
      newNode->prev = tail;
      newNode->next = head;
      head->prev = newNode;
    }
    count++;
  }

  bool remove(T val) {
    if (!head)
      return false;
    Node *curr = head;
    do {
      if (curr->data == val) {
        if (count == 1) {
          delete curr;
          head = nullptr;
        } else {
          curr->prev->next = curr->next;
          curr->next->prev = curr->prev;
          if (curr == head)
            head = curr->next;
          delete curr;
        }
        count--;
        return true;
      }
      curr = curr->next;
    } while (curr != head);
    return false;
  }

  bool find(T val) const {
    if (!head)
      return false;
    Node *curr = head;
    do {
      if (curr->data == val)
        return true;
      curr = curr->next;
    } while (curr != head);
    return false;
  }

  void display() const {
    if (!head)
      return;
    Node *curr = head;
    do {
      std::cout << curr->data << " ";
      curr = curr->next;
    } while (curr != head);
    std::cout << std::endl;
  }

  void clear() {
    while (head)
      remove(head->data);
  }
};

int main() {
  int intArr[] = {1, 5, 3, 4, 2};
  double doubleArr[] = {1.1, 2.2, 1.1, 3.3};

  std::cout << "--- Template Function (Duplicates) ---" << std::endl;
  std::cout << "Int array has duplicates: "
            << (hasDuplicates(intArr, 5) ? "Yes" : "No") << std::endl;
  std::cout << "Double array has duplicates: "
            << (hasDuplicates(doubleArr, 4) ? "Yes" : "No") << std::endl;

  std::cout << "\n--- Circular Doubly List (Template Class) ---" << std::endl;

  CircularDoublyList<int> listInt;
  listInt.add(10);
  listInt.add(20);
  listInt.add(30);
  std::cout << "Int List: ";
  listInt.display();
  std::cout << "Find 20: " << (listInt.find(20) ? "Found" : "Not found")
            << std::endl;
  listInt.remove(20);
  std::cout << "After removing 20: ";
  listInt.display();

  CircularDoublyList<std::string> listStr;
  listStr.add("Lviv");
  listStr.add("Polytechnic");
  std::cout << "\nString List: ";
  listStr.display();

  return 0;
}