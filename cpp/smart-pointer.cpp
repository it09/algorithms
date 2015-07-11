// Last lines of a file, a smart pointer and a shifted list, as self-checking tests
// Cracking the Coding Interview (5th edition), chapter 13: C and C++.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <cstdlib>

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

void printLast10Lines(string fileName){
    const int K = 10;
    ifstream file(fileName);
    string s[K];
    int size = 0;
    
    string line;
    while(getline(file, line)){
        s[size%K] = line;
        ++size;
    }
    int start = size > K ? (size % K) : 0;
    int count = min(K,size);
    for(int i = start; i  < start + count; ++i){
        cout<<s[i%K]<<endl;
    }
    //printLast10Lines("in.dat");
}

template<typename T> class SmartPointer{
    T* t;
    unsigned *refCount;
public:
    SmartPointer(T* temp){
        t = temp;
        refCount = (unsigned*)malloc(sizeof(unsigned));
        *refCount = 1;
    }
    SmartPointer(SmartPointer<T> &t1){
        t = t1.t;
        refCount = t1.refCount;
        ++(*refCount);
    }
    ~SmartPointer(){
        remove();
    }
    SmartPointer<T>& operator=(SmartPointer<T>& t1){
        if(this == &t1) return *this;
        if(refCount != 0)
            remove();
        t = t1.t;
        refCount = t1.refCount;
        ++(*refCount);
        return *this;
        
    }
protected:
    void remove(){
        if(*refCount>0)
            --(*refCount);
        if(*refCount == 0){
            delete t;
            free (refCount);
        }
    }
};

template<typename T> class ShiftedList{
    T* arr;
    int size, offset;
public:
    ShiftedList(int s):arr(new T[s]), size(s),offset(0){}
    ~ShiftedList(){
        delete[] arr;
    }
    void shiftBy(int n){
        offset = (offset + n) % size;
    }
    T getAt(int i ){
        return arr[convertIndex(i)];
    }
    void setAt(int x, int i){
        arr[convertIndex(i)] = x;
    }
private:
    int convertIndex(int i){
        int index = (i - offset) % size;
        while(index < 0)
            index += size;
        return index;
    }
};

// ---------- tests ----------

// writes lines line1..line<n> to a file
void writeLines(const string& fileName, int n){
  ofstream file(fileName);
  for(int i = 1; i <= n; ++i)
    file<<"line"<<i<<"\n";
}

// the lines from first to last, one per line
string lines(int first, int last){
  string res;
  for(int i = first; i <= last; ++i)
    res += "line" + to_string(i) + "\n";
  return res;
}

void test_printLast10Lines(){
  const string fileName = "printLast10Lines.tmp";
  writeLines(fileName, 3);
  CHECK(printed([&]{ printLast10Lines(fileName); }) == lines(1, 3));
  writeLines(fileName, 10);
  CHECK(printed([&]{ printLast10Lines(fileName); }) == lines(1, 10));
  writeLines(fileName, 12);
  CHECK(printed([&]{ printLast10Lines(fileName); }) == lines(3, 12));
  writeLines(fileName, 25);
  CHECK(printed([&]{ printLast10Lines(fileName); }) == lines(16, 25));
  remove(fileName.c_str());
}

// counts how many are alive, to see when SmartPointer deletes one
struct Counted{
  static int alive;
  Counted(){ ++alive; }
  ~Counted(){ --alive; }
};
int Counted::alive = 0;

void test_SmartPointer(){
  {
    SmartPointer<Counted> p(new Counted);
    CHECK(Counted::alive == 1);
    {
      SmartPointer<Counted> q(p);       // a copy shares it
      CHECK(Counted::alive == 1);
    }
    CHECK(Counted::alive == 1);         // still held by p
    SmartPointer<Counted> r(new Counted);
    CHECK(Counted::alive == 2);
    r = p;                              // r's old one has no owner left
    CHECK(Counted::alive == 1);
    r = r;
    CHECK(Counted::alive == 1);
  }
  CHECK(Counted::alive == 0);           // the last owner deleted it
}

// the old main: 0 1 2 3, then 3 0 1 2 after shiftBy(1)
void test_ShiftedList(){
    int size = 4;
    ShiftedList<int> * list = new ShiftedList<int>(size);
    for(int i = 0; i < size; ++i)
        list->setAt(i,i);
    CHECK(printed([&]{
    for(int i = 0; i < size; ++i)
        cout<<list->getAt(i)<<endl;//0 1 2 3
    }) == "0\n1\n2\n3\n");
    list->shiftBy(1);
    
    CHECK(printed([&]{
    for(int i = 0; i < size; ++i)
        cout<<list->getAt(i)<<endl;//3 0 1 2
    }) == "3\n0\n1\n2\n");
    delete list;
}

int main(){
  test_printLast10Lines();
  test_SmartPointer();
  test_ShiftedList();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
