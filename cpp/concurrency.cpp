// Threads, mutexes, condition variables and futures, and aligned malloc, as self-checking tests
// Notes on C++11 concurrency, plus an aligned malloc and free.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <deque>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <chrono>
#include <cstdlib>
#include <cstdint>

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

// how many lines of text start with prefix
int countLines(const string& text, const string& prefix){
  stringstream in(text);
  string line;
  int n = 0;
  while(getline(in, line))
    if(line.compare(0, prefix.size(), prefix) == 0)
      ++n;
  return n;
}

// ---------- functions being tested ----------

 void *allignedMalloc(size_t required_bytes, size_t alignment){
 size_t offset = alignment - 1 + sizeof(void*);
 void * p = (void*)malloc(required_bytes + offset);
 if(p == NULL)
 return NULL;
 
 void ** q = (void**) (((size_t)(p) + offset) & ~(alignment-1));
 q[-1] = p;
 return q;
 }
 
 void allignedFree(void ** q){
 void * p = ((void**)q)[-1];
 free(p);
 }

 std::mutex mu;
void shared_print(string msg, int id){
    std::lock_guard<std::mutex> guard(mu);//better as its unlock if cout throws
    //mu.lock();//if cout throws mu is locked forever
    cout<<msg<<id<<endl; //cout is global variable so its not under mutex
    //mu.unlock();
}
void f1(){
    cout<<"beauty is only skin deep"<<endl;
}
void f2(){
    for(int i = 0; i > -100; --i)
        shared_print(string{"From t2: "},i);
}
class Fctor{
public:
    void operator()(string& s){
        cout<<"t1 says:"<<s<<endl;
        s = "trust is the mother of deceit";
    }
};
class LogFile{
    std::mutex _mu, _mu2;
    ofstream f;
public:
    LogFile(){
        f.open("log.txt");
    }
    void shared_print(string id, int value){
        std::lock_guard<mutex> locker(_mu);
        f<< "From: "<< id << " : "<< value <<endl;
    }
    void shared_print2(string s, int val){
        std::lock(_mu,_mu2);
        std::lock_guard<mutex> locker(_mu, std::adopt_lock);
        std::lock_guard<mutex> locker2(_mu2, std::adopt_lock);
        cout<<"from : " << s << ": " << val << endl;
    }
    void shared_print3(string s, int val){
        std::lock(_mu,_mu2);
        std::lock_guard<mutex> locker(_mu, std::adopt_lock);
        std::lock_guard<mutex> locker2(_mu2, std::adopt_lock);
        cout<<"from : " << s << ": " << val << endl;
    }
  //  ~LogFile(){
  //      f.close();
  //  }
    //Never return f to the outside world
    //user access f without mutex
    //ofstream& getStream(){return f;}
    //Never pass f as an argument to the user provided func
    //because user can do anything to resaurce f
    //void processf(void fun(ofstream&)){fun(f); }
};
void f3(LogFile& log){
    for(int i = 0; i > -100; --i)
        log.shared_print2(string{"From t1: "}, i);
}

//4
class Stack{
    int* _data;
    std::mutex _mu;
public:
    void pop(){}
    int& top(){static int i = 1; return i;}
};
void f4(Stack& s){
    int v = s.top(); //two threads can have top el
    s.pop(); // A-thread takes element, and process it
    //process(v)
    //B-thread takes next element and process the same top el
    //not thread safe
    //solution: have top and pop together int& pop - not exception safe
}

std::mutex mu6;
deque<int> q;
condition_variable cond;
void producer(){
    int count = 10;
    while(count > 0){
        std::unique_lock<mutex> locker(mu6);
        q.push_front(count);
        locker.unlock();
        cond.notify_one();//notify one waiting thread if there is one
        std::this_thread::sleep_for(chrono::seconds(1));
        --count;
    }
}
void consumer(){
    int data = 0;
    while( data != 1){
        std::unique_lock<mutex> locker(mu6);
        cond.wait(locker, [](){return !q.empty();});//spirious wake
        data = q.back();
        q.pop_back();
        locker.unlock();
        cout<<"consumer has value: "<<data<<endl;
    }
}

int factor(future<int>& f){
    int res = 1;
    int n = f.get();
    for(int i = 1; i <= n; ++i)
        res *= i;

    cout<<" Result: "<< res <<endl;
    return res;
}

class LogFile1{
  std::mutex mu;
  std::mutex mu2;
  std::once_flag _flag;
  ofstream f;
public:
  LogFile1(){  }
  void shared_print(string id, int i){
    std::lock(mu, mu2);
    //
    lock_guard<mutex> locker(mu, std::adopt_lock);
    lock_guard<mutex> locker2(mu2, std::adopt_lock);
    cout<<"from"<<id<<" : "<< i<<endl;
  }
  void shared_print2(string id, int i){
    std::lock(mu, mu2);
    lock_guard<mutex> locker(mu, std::adopt_lock);
    lock_guard<mutex> locker2(mu2, std::adopt_lock);
    cout<<"from" << id<<" : "<< i<<endl;
  }
  void shared_print_right(string id, int i){
    {
      lock_guard<mutex> locker(mu);
      
      //do stuff
    }
    {
      lock_guard<mutex> locker2(mu2);
      //do other stuff
      }
    cout<<"from" << id<<" : "<< i<<endl;
  }
  //unique lock lazy initiallization
  void shared_print_unique_lock(string s, int i){
    //if you want to open file not in ctor but here
      std::call_once(_flag,[&](){f.open("log.txt");});
    //unique_lock can be locked/unlocked several times
    std::unique_lock<mutex> locker (mu, std::defer_lock);
    cout<<"from "<< s<< " : "<<i<<endl;
  }
};
void f_1(LogFile1& log){
  for(int i = 0; i < 100; ++i)
    log.shared_print(string ("from t"), i);
}

// ---------- tests ----------

// the block is aligned, and its start is stored just before it for allignedFree
void test_allignedMalloc(){
  size_t alignments[] = {8, 16, 64, 4096};
  size_t sizes[] = {1, 10, 100};
  for(size_t alignment : alignments)
    for(size_t required_bytes : sizes){
      void* q = allignedMalloc(required_bytes, alignment);
      void* p = ((void**)q)[-1];
      CHECK((uintptr_t)q % alignment == 0);
      // q[-1] and the required bytes fit in what malloc gave
      CHECK((char*)q - sizeof(void*) >= (char*)p);
      CHECK((char*)q + required_bytes <= (char*)p + required_bytes + alignment - 1 + sizeof(void*));
      allignedFree((void**)q);
    }
}

void test_f1(){
  CHECK(printed(f1) == "beauty is only skin deep\n");
}

// f4 only shows the problem: top and pop are two steps
void test_Stack(){
  Stack s;
  CHECK(s.top() == 1);
  f4(s);
}

//1 a thread runs a functor; the string is passed by reference, so the thread changes it
void test_1_thread(){
  string out = printed([&]{
   string s = "where is no trust, there is no love";
    
   cout<<std::this_thread::get_id()<<endl;
   cout<<std::thread::hardware_concurrency()<<endl;
   std::thread t1{Fctor(),std::ref(s)};
   std::thread t2=std::move(t1);//only move ownship, no copy
   t2.join();
  CHECK(s == "trust is the mother of deceit");
  });
  CHECK(out.find("t1 says:where is no trust, there is no love\n") != string::npos);
}

//2 data race and mutex: each line is printed whole
void test_2_mutex(){
  string out = printed([&]{
    std::thread t1(f2);
    for(int i =0; i < 100; ++i)
        shared_print(string{"From main: "},i);
    t1.join();
  });
  CHECK(countLines(out, "From main: ") == 100);
  CHECK(countLines(out, "From t2: ") == 100);
}

//3 main writes to log.txt, t1 prints to cout
void test_3_LogFile(){
  string out = printed([&]{
    LogFile log;
    std::thread t1(f3, std::ref(log));
    
    for(int i = 0; i < 100; ++i)
        log.shared_print(string{"From main: "}, i);
    
    t1.join();
  });
  CHECK(countLines(out, "from : From t1: ") == 100);
  ifstream file("log.txt");
  stringstream log;
  log<<file.rdbuf();
  file.close();
  CHECK(countLines(log.str(), "From: From main: ") == 100);
  remove("log.txt");
}

//5 deadlock
void test_5_deadlock(){
  string out = printed([&]{
    LogFile log;
    std::thread t1(f3, std::ref(log));
    for(int i = 0; i < 100; ++i)
        log.shared_print3(string{"from main: "},i);
    
    t1.join();
    //Avoid deadlock
    //1. prefer locking single mutex
    //2. avoid locking mutex and then calling a user pro func
    //3. use std::lock() to lock more than one mutex
    //4. use mutexes in the same order
  });
  CHECK(countLines(out, "from : From t1: ") == 100);
  CHECK(countLines(out, "from : from main: ") == 100);
  remove("log.txt");
}

//6 conditional variable: the consumer gets 10 down to 1, in order
void test_6_condition_variable(){
  string expected;
  for(int i = 10; i >= 1; --i)
    expected += "consumer has value: " + to_string(i) + "\n";
  CHECK(printed([&]{
    std::thread t61(producer);
    std::thread t62(consumer);
    t61.join();
    t62.join();
  }) == expected);
}

//7 Future, Promis, Async: 4! is 24
void test_7_future(){
  CHECK(printed([&]{
    std::promise<int> p;
    std::future<int> f = p.get_future();
    std::future<int> fu = std::async(std::launch::async, factor,ref(f));
    //do something
    this_thread::sleep_for(chrono::milliseconds(20));
    p.set_value(4);
    int x = fu.get();
    cout<<"get from child: "<< x <<endl;
  }) == " Result: 24\nget from child: 24\n");
}

// the old main
void test_LogFile1(){
  string out = printed([&]{
 int x;
  std::promise<int> p;
  std::future<int> fu = p.get_future();
  std::this_thread::sleep_for(std::chrono::seconds(1));
  p.set_value(4);
  x = fu.get();
  cout<<"value is : "<<x<<endl;
  cout<<thread::hardware_concurrency()<<endl;
  LogFile1 log;

  std::thread t1(f_1, std::ref(log));
  for(int i = 0; i > -100; --i)
    log.shared_print2(string("from main "), i);
  
  t1.join();

  return 0;
  });
  CHECK(out.compare(0, 13, "value is : 4\n") == 0);
  CHECK(countLines(out, "fromfrom t : ") == 100);
  CHECK(countLines(out, "fromfrom main  : ") == 100);
}

// shared_print_right prints after both blocks; shared_print_unique_lock opens log.txt once
void test_LogFile1_other(){
  LogFile1 log;
  CHECK(printed([&]{ log.shared_print_right("a", 1); }) == "froma : 1\n");
  CHECK(printed([&]{
    log.shared_print_unique_lock("b", 2);
    log.shared_print_unique_lock("b", 3);
  }) == "from b : 2\nfrom b : 3\n");
  remove("log.txt");
}

int main(){
  test_allignedMalloc();
  test_f1();
  test_Stack();
  test_1_thread();
  test_2_mutex();
  test_3_LogFile();
  test_5_deadlock();
  test_6_condition_variable();
  test_7_future();
  test_LogFile1();
  test_LogFile1_other();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
