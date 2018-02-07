// Stacks, queues and priority queues, five versions, as self-checking tests
// Cracking the Coding Interview (5th edition), chapter 3: three stacks in one array, a queue from two stacks, sorting a stack, a heap.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <algorithm>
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

// ---------- version 1: a queue and a stack of nodes ----------
namespace v1{
 class Node{
 public:
    Node* next;
    int data;
    Node(int x): data(x), next(NULL){}
    Node(Node * n): data(n->data), next(n->next){}
 };

 class Queue{
 public:
    Node* head;
    Node* tail;
    Queue():head(nullptr), tail(nullptr){}
    Queue(int x): head(new Node(x)), tail(head){}
    void enqueue(int x){
        if(!head){
            head = new Node(x);
            tail = head;
        } else{
            tail->next = new Node(x);
            tail = tail->next;
        }
        return;
    }
    int dequeue(){
        if(!head)
            return NULL;
        int x = head->data;
        head = head->next;
        return x;
    }
};

class Stack{
public:
    Node* top;
    Stack(): top(nullptr){}
    Stack(Node *n):top(n){}
    void push(int x){
        Node* n = new Node(x);
        n->next = top;
        top = n;
        return;
    }
    void pop(){
        if(top)
            top = top->next;
        return;
    }
    int peek(){
        if(top)
            return top->data;
        return NULL;
    }
};
}

// ---------- version 2: three stacks in one array ----------
namespace v2{
class StackArray{
public:
    int stackSize = 100;
    int * buffer = new int[stackSize * 3];
    int stackPoint[3] = {-1,-1,-1};
    
    int numBuffer(int stackNum){
        return stackSize * stackNum + stackPoint[stackNum];
    }
    bool isEmpty(int stackNum){
        return stackPoint[stackNum] == -1;
    }
    void push(int stackNum, int x){
        if (stackPoint[stackNum] + 1 >= stackSize)
            return;
        stackPoint[stackNum]++;
        buffer[numBuffer(stackNum)] = x;
    }
    
    int pop(int stackNum){
        if(isEmpty(stackNum))
            return NULL;
        int x = buffer[numBuffer(stackNum)];
        buffer[numBuffer(stackNum)] = 0;
        stackPoint[stackNum]--;
        return x;
    }
    int peek(int stackNum){
        if(isEmpty(stackNum))
            return NULL;
        return buffer[numBuffer(stackNum)];
    }
};
}

/*
class QueueFromStack{
public:
	Stack bottom = new Stack();
	Stack top = new Stack();
	void moveStacks(Stack from, Stack to){
		while (!from.isEmpty()){
			to.push(from.top());
			from.pop();
		}
	}
	int push(int x){
		moveStacks(top, bottom);
		top.push(x);
	}
	void pop(){
		moveStacks(bottom, top);
		top.pop();
	}
	int top(){
		moveStacks(bottom, top);
		top.top();
	}
	bool isEmpty(){
		return bottom.isEmpty() && top.isEmpty();
	}
};
*/

// ---------- version 3: a priority queue ----------
namespace v3{
// Function to find maximum length sub-array with sum S present
// in the given array
class PriorityQueue{
    vector<int> a;
    int parent(int i){
        return (i-1)/2;
    }
    int left(int i){
        return 2*i + 1;
    }
    int right(int i){
        return 2*i + 2;
    }
    void heapify_up(int i){
        if(i > 0 and a[parent(i)] < a[i]){
            swap(a[parent(i)], a[i]);
            heapify_up(parent(i));
        }
    }
    void heapify_down(int i){
        int l = left(i);
        int r = right(i);
        int largest = i;
        if(l < a.size() and a[l] > a[largest])
            largest = l;
        if(r < a.size() and a[r] > a[largest])
            largest = r;
        if(largest != i){
            swap(a[largest], a[i]);
            heapify_down(largest);
        }
    }
public:
    void push(int x){
        a.push_back(x);
        heapify_up(a.size()-1);
    }
    void pop(){
        a[0] = a.back();
        a.pop_back();
        heapify_down(0);
    }
    int top(){
        return a[0];
    }
};
}

// ---------- version 4: a queue, a stack, and sorting a stack ----------
namespace v4{
struct Node{
    Node* next = nullptr;
    int x;
    Node(int v): x(v){}
};
class Queue{
public:
    Node* head;
    Node* tail;
    Queue():head(nullptr),tail(nullptr){}
    void enqueue(int x){
        if(!head){
            head = new Node(x);
            tail = head;
        }else{
            tail ->next = new Node(x);
            tail = tail->next;
        }
    }
    int dequeue(){
        if(!head)
            return 0;
        int x = head->x;
        head = head->next;
        return x;
    }
};
class Stack{
public:
    Node* top = nullptr;
    void push(int x){
        Node* n = new Node(x);
        n->next = top;
        top = n;
    }
    void pop(){
        if(top)
            top = top->next;
    }
    int top_(){
        if(top)
            return top->x;
        return -1;
    }
};
void sortStacks(stack<int> &s){
    int temp;
    stack<int> res;
    while(!s.empty()){
        temp = s.top(), s.pop();
        while(!res.empty() && res.top() > temp){
            s.push(res.top()); res.pop();
        }
        res.push(temp);
    }
    s=res;
}
}

// ---------- version 5 ----------
namespace v5{
struct Node{
  Node* next;
  int data;
  Node():next(nullptr),data(0){}
  Node(int x):next(nullptr),data(x){}
};
class Stack{
  Node* head{};
public:
  Stack(){}
  Stack(int x):head(new Node(x)){}
  void push(int x){
    if(head){
      Node* n = new Node(x);
      n->next = head;
      head = n;
    }
    else {
      head = new Node(x);
    }
  }
  void pop(){
    head = head->next;
  }
  int top(){
    if(head)
      return head->data;
    return -1;
  }
  size_t size(){
    size_t size {0};
    Node* n{head};
    while(n){
      ++size;
      n = n->next;
    }
    return size;
  }
  bool isEmpty(){
    return !head;
  }
  void print(){
    Node* n{head};
    while(n->next){
      cout<<n->data<<"->";
      n = n->next;
    }
    cout<<n->data<<"\n";
  }
};
struct node{
  node *next{nullptr},*prev{nullptr};
  int data{0};
  node() = default;
  node(int x):data(x){}
};

class Queue{
  node* head{}, *tail{};
public:
  Queue(){}
  Queue(int x):head(new node(x)),tail(head){}
  void enqueue(int x){
    if(tail){
      tail->next = new node(x);
      tail = tail->next;
    }  else  {
      head = new node(x);
      tail = head;
    }
  }
  
  int dequeue(){
    int x {-1};
    if(head){
      x = head->data;
      head = head->next;
      if(!head)
        tail = nullptr;
    }
    return x;
  }
  void print(){
    node* n = head;
    while(n->next){
      cout<<n->data<<"->";
      n = n->next;
    }
    cout<<n->data<<"\n";
  }
};

class QueueFromStack{
  stack<int> first{};
  stack<int> second{};
public:
  QueueFromStack(){}
  void move(stack<int>& from, stack<int>& in){
    while(!from.empty()){
      in.push(from.top());
      from.pop();
      }
  }
  void push(int x){
    move(second,first);
    first.push(x);
  }
  void pop(){
    move(first,second);
    second.pop();
  }
  int top(){
    move(first,second);
    return second.top();
  }
  bool isEmpty(){
    return first.empty() && second.empty();
  }
  int size(){
    return first.size() + second.size();
  }
};
class PriorityQueue{
  vector<int> a;
  int left(int i){
    return i*2+1;
  }
  int right(int i){
    return i*2+2;
  }
  int parent(int i){
    return (i-1)/2;
  }
  void heapifyUp(int i){
    if(parent(i) < a.size() and a[i] > a[parent(i)]){
      swap(a[parent(i)],a[i]);
      heapifyUp(parent(i));
    }
  }
  void heapifyDown(int i){
    int l = left(i);
    int r = right(i);
    int largerst{i};
    if(l < a.size() and a[l] > a[largerst])
      largerst = l;
    if(r < a.size() and a[r] > a[largerst])
        largerst = r;
    if(largerst != i)
    {
      swap(a[largerst],a[i]);
      heapifyDown(largerst);
    }
  }
public:
  PriorityQueue(){}
  void push(int x){
    a.push_back(x);
    heapifyUp(a.size()-1);
  }
  void pop(){
    a[0] = a.back();
    a.pop_back();
    heapifyDown(0);
  }
  int top(){
    return a[0];
  }
  
};
}

// ---------- tests ----------

// the values a stack<int> holds, from the top down
string fromTop(stack<int> s){
  string res;
  while(!s.empty()){
    res += to_string(s.top()) + " ";
    s.pop();
  }
  return res;
}

void test_v1(){
  v1::Queue q;
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);
  CHECK(q.dequeue() == 1);
  CHECK(q.dequeue() == 2);
  CHECK(q.dequeue() == 3);
  CHECK(q.dequeue() == 0);
  v1::Stack s(new v1::Node(1));
  s.push(2);
  s.push(3);
  CHECK(s.peek() == 3);
  s.pop();
  CHECK(s.peek() == 2);
  s.pop();
  CHECK(s.peek() == 1);
  s.pop();
  CHECK(s.peek() == 0);
  v1::Stack e;
  e.push(5);
  CHECK(e.peek() == 5);
}

void test_v2(){
  v2::StackArray a;
  a.push(0, 1);
  a.push(0, 2);
  a.push(1, 10);
  a.push(2, 20);
  CHECK(a.peek(1) == 10);
  CHECK(a.pop(0) == 2);
  CHECK(a.pop(0) == 1);
  CHECK(a.isEmpty(0));
  CHECK(a.pop(2) == 20);
  // stack 0 holds 100; the 101st push is refused and stack 1 is untouched
  for(int i = 0; i <= 100; ++i)
    a.push(0, i);
  CHECK(a.pop(1) == 10);
  a.push(1, 7);
  CHECK(a.pop(1) == 7);
  CHECK(a.pop(0) == 99);
}

void test_v3(){
  v3::PriorityQueue p;
  p.push(1);
  p.push(5);
  CHECK(p.top() == 5);
  v3::PriorityQueue q;
  for(int x : {9,1,8,2,7})
    q.push(x);
  string order;
  for(int i = 0; i < 5; ++i){
    order += to_string(q.top()) + " ";
    q.pop();
  }
  CHECK(order == "9 8 7 2 1 ");
}

void test_v4(){
  v4::Stack s;
  s.push(1);
  s.push(2);
  CHECK(s.top_() == 2);
  s.pop();
  CHECK(s.top_() == 1);
  s.pop();
  CHECK(s.top_() == -1);
  v4::Queue q;
  q.enqueue(1);
  q.enqueue(2);
  CHECK(q.dequeue() == 1);
  CHECK(q.dequeue() == 2);
  CHECK(q.dequeue() == 0);
  // the largest ends up on top
  stack<int> t;
  for(int x : {3,1,2})
    t.push(x);
  v4::sortStacks(t);
  CHECK(fromTop(t) == "3 2 1 ");
  stack<int> u;
  for(int x : {5,1,4,2,3})
    u.push(x);
  v4::sortStacks(u);
  CHECK(fromTop(u) == "5 4 3 2 1 ");
}

// the old main
void test_v5_main(){
  using v5::Stack;
  using v5::Queue;
  CHECK(printed([&]{
  Stack s (1);
  s.push(2), s.push(3), s.push(4);
  s.print(),  s.pop(),  s.print();
  cout<<s.top()<<endl;
  Queue q(1);
  q.enqueue(2), q.enqueue(3), q.enqueue(4);
  q.dequeue(), q.print();
  vector<int> v2{5,12,64,1,37};
  }) == "4->3->2->1\n3->2->1\n3\n2->3->4\n");
}

void test_v5(){
  v5::Stack s(1);
  s.push(2);
  CHECK(s.size() == 2);
  CHECK(!s.isEmpty() && s.top() == 2);
  v5::Queue e;
  e.enqueue(5);
  CHECK(e.dequeue() == 5);
  v5::Queue q(1);
  q.dequeue();
  q.enqueue(2);
  CHECK(q.dequeue() == 2);
  v5::QueueFromStack f;
  f.push(1);
  f.push(2);
  f.pop();
  f.push(3);
  CHECK(f.top() == 2 && f.size() == 2);
  f.pop();
  CHECK(f.top() == 3);
  v5::PriorityQueue p;
  for(int x : {9,8,7,1,2})
    p.push(x);
  string order;
  for(int i = 0; i < 5; ++i){
    order += to_string(p.top()) + " ";
    p.pop();
  }
  CHECK(order == "9 8 7 2 1 ");
}

int main(){
  test_v1();
  test_v2();
  test_v3();
  test_v4();
  test_v5_main();
  test_v5();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
