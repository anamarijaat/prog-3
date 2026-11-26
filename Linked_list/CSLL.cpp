#include <iostream>
#include <climits>

struct SLLNode {
  int data;
  SLLNode* next = nullptr;

  SLLNode(int d, SLLNode* n = nullptr) : data(d), next(n) {}
};

struct CSLL {
  SLLNode *start;
  int size;

  CSLL() : start(nullptr), size(0) {}

  ~CSLL(){
    SLLNode *p = start;
    for (int i = 0; i < size; i++) {
      SLLNode *next = p->next;
      delete p;
      p = next;
    }
  }

    void print(){
      if (!start) { std::cout << "Empty"; return; }
      std::cout << start->data << "->";
      SLLNode *p = start->next;
      while (p != start) {
        std::cout << p->data << "->";
        p = p->next;
      }
    }

  SLLNode* walk(int steps){
    SLLNode *p = start;
    for (int i = 0; i < steps; i++) p = p->next;
    return p;
  }

  bool addNode(int data, int index = INT_MAX){
    if (index < 0) return false;
    SLLNode *n = new SLLNode(data);

    if (!start) {
      n->next = n;
      start = n;
      size = 1;
      return true;
    }

    if (index > size) index = size;

    SLLNode *prev = walk(index == 0 ? size - 1 : index - 1);

    n->next = prev->next;
    prev->next = n;

    if (index == 0) start = n;
    size++;
    return true;
  }

  bool removeNode(int index){
    if (index < 0 || index >= size) return false;

    if (size == 1) {
      delete start;
      start = nullptr;
      size = 0;
      return true;
    }

    SLLNode *prev = walk(index == 0 ? size - 1 : index - 1);

    SLLNode *toDelete = prev->next;
    prev->next = toDelete->next;
    if (toDelete == start) start = toDelete->next;
    delete toDelete;
    size--;
    return true;
  }

  int removeValue(int n, bool removeAll = false){
    if (!start) return 0;

    int removed = 0;
    int count = size;
    SLLNode *prev = walk(size - 1);

    for (int i = 0; i < count; i++) {
      SLLNode *cur = prev->next;
      if (cur->data == n) {
        removed++;
        if (size == 1) {
          delete cur;
          start = nullptr;
          size = 0;
          return removed;
        }
        prev->next = cur->next;
        if (cur == start) start = cur->next;
        delete cur;
        size--;
        if (!removeAll) return removed;

      }
      else {
        prev = cur;
      }
    }
    return removed;
  }

  void shiftRight(int k){
    if (size < 2 || k <= 0) return;
    k %= size;
    start = walk(size - k);
  }
};

int main () {
  CSLL l;
  l.addNode(1);
  l.addNode(2);
  l.addNode(3);
  l.addNode(4);
  l.addNode(5);
  l.addNode(6);

  l.print();
  std::cout << '\n';

  l.removeNode(3);
  l.removeValue(4);
  l.print();
  std::cout << '\n';

  l.shiftRight(3);
  l.print();
  std::cout << '\n';
}

