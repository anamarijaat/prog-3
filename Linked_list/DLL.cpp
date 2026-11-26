#include <iostream>
#include <climits>

struct DLLNode {
  int data;
  DLLNode* next = nullptr;
  DLLNode* prev = nullptr;

  DLLNode(int d, DLLNode* n = nullptr, DLLNode* p = nullptr): data(d), next(n), prev(p) {}
};

struct DLL {
  DLLNode *start;
  DLLNode *end;

  DLL() : start(nullptr), end(nullptr) {}

  ~DLL(){
    DLLNode *p = start;
    while (p) {
      DLLNode *next = p->next;
      delete p;
      p = next;
    }
  }

  void print(){
    DLLNode *p = start;
    std::cout << "Null<-";
    while (p) {
      std::cout << p->data;
      std::cout << (p->next ? "<->" : "->");
      p = p->next;
    }
    std::cout << "Null";
  }
    
    
  bool addNode(int data, int index = INT_MAX){
    if (index < 0) return false;
    DLLNode *n = new DLLNode(data);

    if (!start) {
      start = end = n;
      return true;
    }

    if (index == 0) {
      n->next = start;
      start->prev = n;
      start = n;
      return true;
    }

   DLLNode *p = start;
    int counter = 0;
    while (p->next && counter < index - 1) {
      p = p->next;
      counter++;
    }

    n->next = p->next;
    n->prev = p;
    if (p->next) p->next->prev = n;
    else end = n;
    p->next = n;
    return true;
  }

  void unlink(DLLNode *p){
    if (p->prev) p->prev->next = p->next;
    else start = p->next;

    if (p->next) p->next->prev = p->prev;
    else end = p->prev;

    delete p;
  }

  bool removeNode(int index){
    if (index < 0 || !start) return false;

    DLLNode *p = start;
    int counter = 0;
    while (p && counter < index) {
      p = p->next;
      counter++;
    }
    if (!p) return false;

    unlink(p);
    return true;
  }

  int removeValue(int n, bool removeAll = false){
    int removed = 0;
    DLLNode *p = start;
    while (p) {
      DLLNode *next = p->next;
      if (p->data == n) {
        unlink(p);
        removed++;
        if (!removeAll) return removed;
      }
      p = next;
    }
    return removed;
  }

  void shiftRight(int k){
    if (!start || !start->next || k <= 0) return;

    int length = 0;
    for (DLLNode *p = start; p; p = p->next) length++;

    k %= length;
    if (k == 0) return;

   DLLNode *newEnd = start;
    for (int i = 0; i < length - k - 1; i++) {
      newEnd = newEnd->next;
    }
    DLLNode *newStart = newEnd->next;

    end->next = start;
    start->prev = end;

    start = newStart;
    end = newEnd;
    end->next = nullptr;
    start->prev = nullptr;
  }
};

int main () {
  DLL l;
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
  
    return 0;
}

