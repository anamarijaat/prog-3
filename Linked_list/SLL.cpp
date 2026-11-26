#include <iostream>
#include <climits>

struct SLLNode {
  int data;
  SLLNode* next = nullptr;

  SLLNode(int d, SLLNode* n = nullptr):data(d),next(n){}
};

struct SLL {
  SLLNode *start;

  SLL():start(nullptr){}

  ~SLL(){
    SLLNode *p = start;
    if(p){
      while (p) {
        SLLNode *next;
        next = p->next;
        delete p;
        p = next;
      }
    }
  }

  void print(){
    SLLNode *p = start;
    while (p) {
      std::cout << p->data << "->";
      p = p->next;
    }
    std::cout << "Null";
  }

  bool addNode(int data, int index = INT_MAX){
    SLLNode *n = new SLLNode(data);
    if(!start) {start = n; return true;}
      
    if (!start || index == 0) {
        n->next = start;
        start = n;
        return true;
        }

    SLLNode *p = start;
    int counter = 0;
    while (p->next && counter<index) {
      p = p->next;
      counter++;
    }

    n->next = p->next;
    p->next = n;
    return true;
  }

    bool removeNode(int index){
      if (index < 0 || !start) return false;

      // remove the head
      if (index == 0) {
        SLLNode *toDelete = start;
        start = start->next;
        delete toDelete;
        return true;
      }

      SLLNode *p = start;
      int counter = 0;
      while (p->next && counter < index - 1) {
        p = p->next;
        counter++;
      }
      if (!p->next) return false;

      SLLNode *toDelete = p->next;
      p->next = toDelete->next;
      delete toDelete;
      return true;
    }

    int removeValue(int n, bool removeAll=false){
        int removed = 0;

            while (start && start->data == n) {
              SLLNode *toDelete = start;
              start = start->next;
              delete toDelete;
              removed++;
              if (!removeAll) return removed;
            }

            if (!start) return removed;

           
            SLLNode *p = start;
            while (p->next) {
              if (p->next->data == n) {
                SLLNode *toDelete = p->next;
                p->next = toDelete->next;
                delete toDelete;
                removed++;
                if (!removeAll) return removed;
              } else {
                p = p->next;
              }
            }
            return removed;
          }
    
    void shiftRight(int k){
        if (!start || !start->next || k <= 0) return;

        int length = 1;
        SLLNode *tail = start;
        while (tail->next) {
          tail = tail->next;
          length++;
        }

        k %= length;
        if (k == 0) return;

        SLLNode *newTail = start;
        for (int i = 0; i < length - k - 1; i++) {
          newTail = newTail->next;
        }
        
        tail->next = start;
        start = newTail->next;
        newTail->next = nullptr;
      }
};

int main () {
  SLL l;
  l.addNode(1);
  l.addNode(2);
  l.addNode(3);
  l.addNode(4);
  l.addNode(5);
  l.addNode(6);
    l.print();
    std::cout << '\n';
    /*
    l.removeNode(3);
    l.removeValue(4);
    */
    l.shiftRight(3);
  l.print();
}

