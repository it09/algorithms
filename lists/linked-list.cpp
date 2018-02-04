// Linked lists, five versions, as self-checking tests
// Cracking the Coding Interview (5th edition), chapter 2: add, delete, kth to last, remove duplicates, loop start, palindrome, reverse.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <cstddef>

using namespace std;

// CHECK(cond) passes check() the result, the condition as text and its line.
#define CHECK(cond) check((cond), #cond, __LINE__)

int checks = 0, failures = 0;

void check(bool ok, const char* expr, int line){
  checks++;
  if(!ok){
    failures++;
    cout<<"FAIL line "<<line<<": "<<expr<<endl;
  }
}

// runs f and returns what it printed instead of printing it
template<class F> string printed(F f){
  stringstream out;
  streambuf* old = cout.rdbuf(out.rdbuf());
  f();
  cout.rdbuf(old);
  return out.str();
}

// ---------- functions being tested ----------

// ---------- version 1: a node that adds to its own tail ----------
namespace v1{
class Node{
public:
    Node* next;
    int data;
    Node(int x):data(x),next(NULL){}
    void addToTail(int x){
        Node * n = new Node(x);
        Node * temp = this;
        while(temp->next != NULL){
            temp = temp->next;
        }
        temp->next = n;
    }
    
};
}

// ---------- version 2: a list made of nodes, and functions on nodes ----------
namespace v2{
class Node{
public:
    Node* next;
    int data;
    Node(int x): data(x), next(NULL){}
    Node(Node * n): data(n->data), next(n->next){}
};

class LinkedList: public Node{
public:
    Node* head;
    LinkedList(Node* n):Node(n){ head = n;}
    void addNode(int x);
    void deleteNode(int x);
    Node* kthToLast(Node* n, int k, int& i){
        if(n == NULL)
            return NULL;
        Node * nd = kthToLast(n->next, k, i);
        i++;
        if(i == k)
            return n;
        
        return nd;
    }
};

void LinkedList::addNode(int x){
    Node * n = new Node(x);
    Node* temp = head;
    if(head->data == x){
        n->next = head;
        head = n;
    }  else  {
        while(temp->next != NULL)
            temp = temp->next;
        
        temp->next = n;
    }
}

void LinkedList::deleteNode(int x){
    if(head->data == x){
        head = head->next;
    } else  {
        Node * temp = head;
        while(temp->next != NULL){
            if(temp->next->data == x){
                temp->next = temp->next->next;
                return;
            }
            temp = temp->next;
        }
    }
}
    void deleteDups2(Node* head){
        Node * cur = head;
        Node * runner = cur;
        
        while(cur){
            runner = cur;
            while(runner->next){
                if(runner->next->data == cur->data){
                    runner->next = runner->next->next;
                } else {
                    runner = runner->next;
                }
            }
            cur = cur->next;
        }
    }
    

    Node* kElement2(Node* head, int k){
        Node* cur = head;
        Node* runner = head;
        
        for(int i = 0; i < k; i++){
            if(runner== NULL) return NULL;
            
            runner = runner->next;
        }
        while(runner){
            runner = runner->next;
            cur = cur->next;
        }
        return cur;
    }
 

Node* findCollision(Node* head){
    Node* slow = head;
    Node* fast = head;
    
    while(fast && fast->next){
        slow = slow->next;
        fast = fast->next->next;
        if(slow==fast)
            break;
    }
    
    fast = head;
    
    while(slow != fast){
        slow = slow->next;
        fast = fast->next;
    }
    return fast;
}

bool isPalindrom(Node* head){
    Node* slow = head, *fast = head;
    stack<int> s;
    while(fast && fast->next){
        s.push(slow->data);
        slow = slow->next;
        fast = fast->next->next;
    }
    if(fast)
        slow = slow->next;
    fast = slow;
    while(fast){
        if(s.top() != fast->data)
            return false;
        fast = fast->next;
        s.pop();
    }
    return true;
}
}

// ---------- version 3 ----------
namespace v3{
class Node{
public:
    Node* next;
    int x;
    Node():next(nullptr),x(0){}
    ~Node(){}
    Node(Node& n):next(n.next),x(n.x){}
    Node(int x1):next(nullptr),x(x1){}
};
class LinkedList{
public:
    Node* head = nullptr;
    void addNode(int x){
        if(head){
            Node* n = head;
            while(n->next)
                n = n->next;
            n->next = new Node(x);
            return;
        }
        else
        {
            head = new Node(x);
            return;
        }
        
    }
    void deleteNode(int x){
        if(head->x == x)
        {
            head = head->next;
            return;
        }
        Node* n = head;
        while(n->next ){
            if(n->next->x == x)
                n->next = n->next->next;
            else
                n = n->next;
        }
    }
    Node* kthToLast(Node* head, int k, int &i){
        if(!head) return nullptr;
        Node* n = kthToLast(head->next, k, i);
        ++i;
        if(k == i)
            return head;
        return n;
    }
    void deleteDups(Node* head){
        Node* fast;
        Node* slow = head;
        while(slow){
            fast = slow;
            while(fast->next){
                if(slow->x == fast->next->x)
                    fast->next = fast->next->next;
                else
                    fast = fast->next;
            }
            slow = slow->next;
        }
    }
    Node* findCollision(Node* head){
        Node* fast = head;
        Node* slow = head;
        do{
            slow = slow->next;
            fast = fast->next->next;
        }while(slow != fast);
        slow = head;
        while(slow != fast){
            slow = slow->next;
            fast = fast->next;
        }
        return fast;
    }
    bool isPalindrom(Node* head){
        Node* fast = head;
        Node* slow = head;
        stack<int> s;
        
        while(fast && fast->next){
            fast = fast->next->next;
            s.push(slow->x);
            slow = slow->next;
        }
        if(fast){
            slow = slow->next;
        }
        while(!s.empty()){
            if(s.top() != slow->x)
                return false;
            s.pop();
            slow = slow->next;
        }
        return true;
    }
    void reverse(Node* head){
        Node* prev = nullptr;
        Node* cur = head;
        Node* next_node;
        while(cur){
            next_node = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next_node;
        }
        this->head = prev;
    }
};
}

// ---------- version 4 ----------
namespace v4{
struct Node{
    int data;
    Node* next;
    Node():data(0),next(nullptr){};
    Node(int x):data(x),next(nullptr){};
    Node(Node* n):data(n->data),next(n->next){};
};

class LinkedList{
public:
    Node* head = nullptr;
    LinkedList()=default;
    LinkedList(Node* n):head(n){}
    void addNode(int x){
        if(!head){
            head = new Node(x);
            return;
        }
        Node* n = head;
        while(n->next)
            n = n->next;
        n->next = new Node(x);
    }
    void deleteNode(int x){
        if(!head) return;
        while(head && head->data == x)
            head = head->next;
        Node* n = head;
        while(n && n->next){
            if(n->next->data == x)
                n->next = n->next->next;
            else
                n = n->next;
        }
    }
    Node* kthToLast(Node* n, int k, int& i){
        if(!n) return nullptr;
        Node* cur = kthToLast(n->next, k, i);
        ++i;
        if(k == i)
            return n;
        return cur;
    }
    void deleteDups(){
        Node* cur = head;
        Node* runner;
        while(cur){
            runner = cur;
            while(runner->next){
                if(runner->next->data == cur->data)
                    runner->next = runner->next->next;
                else
                    runner = runner->next;
            }
            cur = cur->next;
        }
    }
    
    Node* findCollision(){
        Node* fast = head;
        Node* slow = head;
        
        do{
            slow = slow->next;
            fast = fast->next->next;
        }while(fast != slow);
        fast =  head;
        while (fast != slow){
            fast = fast->next;
            slow = slow->next;
        }
        return slow;
    }
    
    bool isPalindrom(){
        Node* slow = head;
        Node* fast = head;
        stack<int> s;
        while(fast && fast->next){
            s.push(slow->data);
            slow = slow->next;
            fast = fast->next->next;
        }
        if(fast)
            slow = slow->next;
        while(slow){
            if(slow->data != s.top())
                return false;
            s.pop();
            slow = slow->next;
        }
        return true;
    }
};
}

// ---------- version 5: print and reverse ----------
namespace v5{
struct Node{
  Node* next{};
  int data{};
  Node(int x):next(nullptr),data(x){}
  Node():next(nullptr),data(0){}
};

class LinkedList{
  Node* head{};
public:
  LinkedList(int x):head(new Node(x)){}
  void addNode(int x){
    if(!head){
      head = new Node(x);
      return;
    }
    Node* cur = head;
    while(cur->next)
      cur = cur->next;
    cur->next = new Node(x);
  }
  size_t size(){
    return 0;
  }
  void print(){
    Node* n = head;
    while(n and n->next){
      cout<<n->data<<"->";
      n = n->next;
    }
    cout<<n->data<<endl;
  }

  void traverse(){
    Node* prev{nullptr}, *cur{head}, *next{nullptr};
    while(cur){
      next = cur->next;
      cur->next = prev;
      prev = cur;
      cur = next;
    }
   head = prev;
  }
};
}

// ---------- tests ----------

// builds a list from values and returns its head
template<class N> N* build(const vector<int>& values){
  N* head = NULL;
  N* tail = NULL;
  for(int x : values){
    N* n = new N(x);
    if(!head)
      head = n;
    else
      tail->next = n;
    tail = n;
  }
  return head;
}

// the values in a list, each followed by a space; stops after 50 in case of a loop
template<class N> string str(N* n){
  string s;
  for(int i = 0; n && i < 50; ++i, n = n->next)
    s += to_string(n->data) + " ";
  return s;
}
string str(v3::Node* n){
  string s;
  for(int i = 0; n && i < 50; ++i, n = n->next)
    s += to_string(n->x) + " ";
  return s;
}

// the node at position i, counting from 0
template<class N> N* nth(N* n, int i){
  while(i-- > 0)
    n = n->next;
  return n;
}

void test_v1(){
  v1::Node n(1);
  n.addToTail(2);
  n.addToTail(3);
  CHECK(str(&n) == "1 2 3 ");
}

void test_v2_LinkedList(){
  v2::LinkedList l(new v2::Node(1));
  l.addNode(2);
  l.addNode(3);
  CHECK(str(l.head) == "1 2 3 ");
  l.addNode(1);   // the same value as the head goes in front of it
  CHECK(str(l.head) == "1 1 2 3 ");
  l.deleteNode(2);
  CHECK(str(l.head) == "1 1 3 ");
  l.deleteNode(1);
  CHECK(str(l.head) == "1 3 ");
  int i = 0;
  CHECK(l.kthToLast(l.head, 1, i)->data == 3);
  i = 0;
  CHECK(l.kthToLast(l.head, 2, i)->data == 1);
  i = 0;
  CHECK(l.kthToLast(l.head, 3, i) == NULL);
}

void test_v2_functions(){
  v2::Node* a = build<v2::Node>({1,2,1,3,2});
  v2::deleteDups2(a);
  CHECK(str(a) == "1 2 3 ");
  v2::Node* b = build<v2::Node>({1,2,2,3});
  v2::deleteDups2(b);
  CHECK(str(b) == "1 2 3 ");
  v2::Node* c = build<v2::Node>({1,2,3,4,5});
  CHECK(v2::kElement2(c, 1)->data == 5);
  CHECK(v2::kElement2(c, 2)->data == 4);
  CHECK(v2::kElement2(c, 5)->data == 1);
  CHECK(v2::kElement2(c, 6) == NULL);
  // 1 2 3 4 5, then back to 3
  v2::Node* d = build<v2::Node>({1,2,3,4,5});
  nth(d, 4)->next = nth(d, 2);
  CHECK(v2::findCollision(d) == nth(d, 2));
  CHECK(v2::isPalindrom(build<v2::Node>({1,2,2,1})));
  CHECK(v2::isPalindrom(build<v2::Node>({1,2,1})));
  CHECK(v2::isPalindrom(build<v2::Node>({1})));
  CHECK(!v2::isPalindrom(build<v2::Node>({1,2,3})));
  CHECK(!v2::isPalindrom(build<v2::Node>({1,2})));
}

void test_v3(){
  v3::LinkedList l;
  l.addNode(1);
  l.addNode(2);
  l.addNode(3);
  CHECK(str(l.head) == "1 2 3 ");
  l.deleteNode(3);
  CHECK(str(l.head) == "1 2 ");
  l.deleteNode(1);
  CHECK(str(l.head) == "2 ");
  v3::LinkedList m;
  m.addNode(1);
  m.addNode(2);
  m.addNode(3);
  int i = 0;
  CHECK(m.kthToLast(m.head, 1, i)->x == 3);
  i = 0;
  CHECK(m.kthToLast(m.head, 3, i)->x == 1);
  v3::Node* a = build<v3::Node>({1,2,1,3,2});
  m.deleteDups(a);
  CHECK(str(a) == "1 2 3 ");
  v3::Node* b = build<v3::Node>({1,1,1});
  m.deleteDups(b);
  CHECK(str(b) == "1 ");
  v3::Node* d = build<v3::Node>({1,2,3,4,5});
  nth(d, 4)->next = nth(d, 2);
  CHECK(m.findCollision(d) == nth(d, 2));
  CHECK(m.isPalindrom(build<v3::Node>({1,2,2,1})));
  CHECK(m.isPalindrom(build<v3::Node>({1,2,1})));
  CHECK(!m.isPalindrom(build<v3::Node>({1,2,3})));
  CHECK(!m.isPalindrom(build<v3::Node>({1,2})));
  m.reverse(m.head);
  CHECK(str(m.head) == "3 2 1 ");
}

void test_v4(){
  v4::LinkedList l;
  l.addNode(1);
  l.addNode(2);
  l.addNode(1);
  l.addNode(3);
  l.addNode(2);
  l.deleteDups();
  CHECK(str(l.head) == "1 2 3 ");
  l.deleteNode(3);
  CHECK(str(l.head) == "1 2 ");
  l.deleteNode(1);
  CHECK(str(l.head) == "2 ");
  l.deleteNode(2);
  CHECK(l.head == nullptr);
  v4::LinkedList m(build<v4::Node>({1,2,3}));
  int i = 0;
  CHECK(m.kthToLast(m.head, 1, i)->data == 3);
  v4::Node* d = build<v4::Node>({1,2,3,4,5});
  nth(d, 4)->next = nth(d, 2);
  v4::LinkedList c(d);
  CHECK(c.findCollision() == nth(d, 2));
  CHECK(v4::LinkedList(build<v4::Node>({1,2,2,1})).isPalindrom());
  CHECK(v4::LinkedList(build<v4::Node>({1,2,1})).isPalindrom());
  CHECK(!v4::LinkedList(build<v4::Node>({1,2,3})).isPalindrom());
}

// the old main: traverse reverses the list
void test_v5(){
  using v5::LinkedList;
  CHECK(printed([&]{
  LinkedList l(1);
  l.addNode(2);
  l.addNode(3);
  l.print();
  l.traverse();
  l.print();
  }) == "1->2->3\n3->2->1\n");
}

int main(){
  test_v1();
  test_v2_LinkedList();
  test_v2_functions();
  test_v3();
  test_v4();
  test_v5();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
