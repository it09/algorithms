// Interview practice problems: strings, arrays, sliding windows, heaps, graphs, recursion, C++ experiments
// Many problems from techiedelight.com, plus small tests of C++ features.
// No input; self-tests print "N checks, M failed".
// Needs C++11 or later; tested with g++ 12 and Apple clang.
#include <ostream>
#include <iostream>
#include <iomanip>
#include <ios>
#include <cmath>
#include <fstream>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <ctime>
#include <vector>
#include <memory>
#include <new>
#include <map>
#include <list>
#include <thread>
#include <cassert>
#include <stack>
#include <queue>
#include <stddef.h>
#include <string.h>
#include <typeinfo>
#include <complex.h>
#include <random>
#include <regex>
#include <exception>
#include <mutex>
#include <future>
#include <cstdio>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <array>
#include <functional>
#include <climits>
#include <sstream>
  //#include <gtest/gtest.h>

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

void thFun(int i){
    std::cout<<i<<endl;
}
template<typename T, int N>
class RandomNumbers{
    vector<double>probabilities = {0.01, 0.3, 0.58, 0.1,0.01};
    vector<T> randomNums;
public:
    RandomNumbers(){
        srand(static_cast<unsigned int>(time(NULL)));
    }
    RandomNumbers(const initializer_list<T>& l):randomNums(l){
        srand(static_cast<unsigned int>(time(NULL)));
    }
    ~RandomNumbers(){}
    double sumProbabilities(int n){
        double sum = 0.0;
        for(int i = 0; i < n; ++i)
            sum +=probabilities[i];
        return sum;
    }
    int nextNum(){
        double next = static_cast<double>(rand())/RAND_MAX;
        int i;
        for(i = 0; i < N; ++i)
            if(next < sumProbabilities(i+1))
                return randomNums[i];
        
        return randomNums[N-1];
    }
    // void print(){ for_each(probabilities.begin(), probabilities.end(),[&](int n){cout<<n<<endl;});  }
};//qt algorithms cs fund ds/alg test design well written practical


class v{
public:
    ~v(){
        std::cout<<"v"<<endl;
    }
};
class e{
public:
    ~e(){
        std::cout<<"e"<<endl;
    }
};
class t: public v{
public:
    ~t(){
        std::cout<<"t"<<endl;
    }
};


// template<typename T, typename A>
// vector<T,A>::iterator vector<T,A>::insert(iterator p, const T& val)
// {
    
//     int index = p - begin();
//     if(size() == capacity()){
//         reserve((size()==0 ? 8 : 2 * size()));
//     }
//     alloc.construct(p + sz, *back());
//     ++sz;
//     iterator pp = p + index;
//     for(int pos = end() - 1; pos != pp; --pos){
//         *pos = *(pos-1);
//     }
//     *(begin() + index) = val;
//     return pp;
// }
// template<typename T, typename A>
// vector<T,A>::iterator vector<T,A>::erase(iterator p){

//     if(p == end()) return end();
//     for(iterator pp = p+1; pp != end(); ++pp){
//         *pp = *(pp - 1);
//     }
//     alloc.destroy(&*(end()-1));
//     return p;
// }
// template<typename In, typename T>

// In find(In first, In last, const T& val){
//     while(first != last && *first != val) ++first;
//     return first;
// }



void f(vector<int>& v, int x){
    auto p = find(v.begin(), v.end(), x);
    if(p != v.end()){
        std::cout<<*p<<endl;
    }
    else{
        std::cout<<x<<" is not found"<<endl;
    }
}

struct Record{
    string name;
    char addr [24];
};

// struct Comp_By_Name{
//     bool operator() (const Record& l, const Record& r)const{
//         return l.name < r.name;
//     }
// };
struct Comp_By_Name{
    bool operator() (const Record& l, const Record& r)const{
        return strcmp(l.addr,r.addr)<0;
    }
};
 

template<typename In, typename T>
T accamulate(In first, In last, T init){
    while(first != last){
        init +=*first;
        ++first;
    }
    return init;
}

void f4(const vector<double>& v, int* p, int n){
    double sum = accumulate(v.begin(), v.end(), 0.0);
    double sum2 = accumulate(p,p+n, 0);
}
template<typename In, typename In2, typename T>

T inner_product(In first, In last, In2 first2, T init){
    while(first != last){
        init += (*first) * (*first2);
        ++first;
        ++first2;
    }
    return init;
}


template <typename T>
class Array_ref{
public:
    Array_ref(T* pp, int s){
      p = pp;
      sz = s;
    }
    T& operator[](int x){return p[x];}
    const T& operator[](int x) const{return p[x];}
    bool assign(Array_ref a){
        if(a.sz != sz) return false;
        for(int i = 0; i < sz; ++i)
            p[i] = a.p[i];
        return true;
    }
    void reset(Array_ref a){reset(a.p,a.sz);}
    void reset(T* pp, int s){p=pp; sz = s;}
    int size() const {return sz;}
    
private:
    T* p;
    int sz;
};
template<typename T> Array_ref<T> make_ref(T* pp, int s){
    return (pp) ? Array_ref<T>(pp,s) : Array_ref<T>(nullptr,0);
}
template<typename T> Array_ref<T> make_ref(vector<T>& v){
    return (v.size()) ? Array_ref<T>(&v[0], v.size()) : Array_ref<T>(nullptr, 0);
}

class LinearProbingHash{
    int M = 300;
    string *values = new string[M];
    int* keys = new int[M];
    int hash(int key){ return key* rand();}
public:
    void put(int key, string value){
        int i;
        for(i = hash(key); keys[i] != 0; i = (i+1) % M){
            if(key == keys[i]) break;
            keys[i] = key;
            values[i] = value;
        }
    }
    string get(int key){
        for(int i = hash(key); keys[i] != 0; i = (i+1) % M){
            if(key == keys[i])
                return values[i];
        }
        return "";
    }
};


struct Node{
    int data;
    Node *next;
    Node *prev;
};
//Insert node in sorted double linked list
Node* insertNode(Node* head, int data){
    if(!head){
        head = new Node();
        head->data = data;
        return head;
    }
    if(head->data <= data){
        head->next = insertNode(head->next, data);
        head->next->prev = head;
    }
    else if(head->data > data)
    {
        Node* n = new Node();    n->data = data;
        n->prev = head->prev;
        n->next = head;
        head->prev = n;
        head = n;
    }
    return head;
}

  //   Node* root = nullptr;
  //   vector<int> v = {2,1,4,3};
  //   for(int e:v){
  //       root = insertNode(root,e);
  //       Node* t = root;
  //       while(t){
  //           std::cout<<t->data<<" ";
  //           t = t->next;
  //       }
  //       std::cout<<"\n";
  //  }
  //   return 0;



class Point{
  int x;
};
class Shape{
};
class Circle: public Shape{
public:
    Circle(Point c, int r);
};
class X{
public:
    X(){};
};
void do1(int* p1){
    throw std::exception();
}
class Bomb{
    int x;
public:
    Bomb():x(0){}
    ~Bomb()noexcept(false){
        throw "bomb";
    }
    void* operator new(size_t n) throw(){
        printf("operator new calles\n");
        return malloc(n);
    }
    void operator delete(void* p) throw(){
        printf("operator delete called\n");
        if(p != 0) free(p);
    }
};
void f(){
    Bomb myBomb;
    Bomb* pBomb = new Bomb();
    try{
        delete pBomb;
    } catch (...){
        printf("caught exception\n");
    }
    throw 3;
}
// int main(){
//     try{
//         f();
//     }catch (char* message){
//         printf("f throw %s\n", message);
//     }catch(int i){
//         std::cout<<"throws int: "<<i<<endl;
//     }
//     return 0;
    
//     int* p1 = (int*)malloc(sizeof(int));
//     try{
//         do1(p1);
//     }catch(std::exception ex){
//         std::cout<<"exception occured "<<endl;
//     }
//     int* p2 = new int[10];
//     int* p3 = new int (10);
//     free(p1);
//     p1 = 0;
//     delete p2;
//     p2 = 0;
//     delete p3;
//     p3 = 0;
//     int* p4 = new int();
//     int* p5 = new int;
//    // Circle* pc1 = new Circle(Point(4),8);
//     //Circle* pc2= new Circle();
//     X* px1 = new X;
//     X* px2 = new X();
//     X* px3 = new X[10];
    
//     return 0;


//     Link* norse_gods = new Link("Thor", nullptr, nullptr);
//     norse_gods = new Link("Odin", nullptr, norse_gods);
//     norse_gods->prec->succ = norse_gods;
//     norse_gods = new Link("Freia", nullptr, norse_gods);
//     norse_gods->prec->succ = norse_gods;
// }

bool permutation(string& s1, string& s2)
{
  if(s1.size()!= s2.size())
    return false;
  vector<int> arr(256,0);
  for(int i = 0; i < s1.size(); ++i){
    unsigned char c = s1[i];
    ++arr[c];
  }
  for(int i = 0; i < s2.size(); ++i){
    unsigned char c = s2[i];
    if(--arr[c] < 0)
      return false;
  }
  return true;
} 

void groupStrings(vector<string>&v, vector< vector<string> >&res){
  vector<string> cur_res;
  vector<bool> explored(v.size(),false);
  
  for(int i = 0; i < v.size(); ++i){
    string cur = v[i];
    if(!explored[i])
      cur_res.push_back(cur);
    
    for(int j = i+1; j < v.size(); ++j){
        string next = v[j];
      
        if(permutation(cur,next) and !explored[j]){
          cur_res.push_back(next);
          explored[j] = true;
        }
    }
    if(!cur_res.empty())
      res.push_back(cur_res);
    cur_res.clear();
  }
}

void seiveErathosphen(int n){
 vector<bool> v(n,true);

 int i = 2;
 while(i < n){
   for(int j = 2*i; j < n; j= j+i){
     v[j] = false;
   }
   ++i;
   while(i < sqrt(n) and !v[i])
     ++i;
 }
 for(int i = 2; i < n; ++i)
   if(v[i])
     std::cout<<i<<" ";
   std::cout<<endl;
}
int neg(int x){
  int c = x > 0 ? -1 : 1;
  int res = 0;
  while(x != 0){
    x += c;
    res += c;
  }
  return res;
} 
int mult(int x, int y){
  int a = x > y ? x : y;
  int b = x < y ? x : y;
  int res = 0;
  for(int i = 0; i < b; ++i)
    res += a;
  return res;
}
int divide(int x, int y){
  if(y == 0)
    return -1;

  int res = 0;
  while(x>=y){
    x-=y;
    ++res;
  }
  return res;
}

void printLast10Lines(string fileName){
  const int n = 10;
  int k = 0;
  
  vector<string> v(n);
  string s;
  ifstream file(fileName);

  while(getline(file,s)){
    v[k % n] = s;
    k++;
  }
  int max_length = min(k,n);
  int start = k > n ? ( k % n ): 0;
  
  for(int i = start; i < start + max_length; ++i)
    std::cout<<v[i%n]<<" ";
  std::cout<<endl;
}

template<typename T>
class SmartPointer{
  T* ptr;
  int* count;
  void remove(){
    if(*count > 0)
      --*count;
    if(*count == 0){
      delete ptr;
      delete count;
    }
  }
  public:
  SmartPointer(T* t):ptr(new T(*t)), count(new int(1)){}
  SmartPointer(SmartPointer<T>& sp):ptr(new T(sp.ptr)),count(new int(0)){
    *count = sp.*count;
    ++(*count);
  }
  SmartPointer<T>& operator=(SmartPointer<T>& sp){
    if(this == &sp)
      return *this;
    remove();
    ptr = sp.ptr;
    *count = sp.*count;
    ++*count;
  }
  ~SmartPointer(){
    remove();
  }
};

int minDifferenceIndeces(vector<int>& a, int x, int y){
  int minDiff = INT_MAX;
  int minDiffSoFar = 0;
  int start = -1;
  for(int i = 0; i < a.size(); ++i){
    if(a[i] != x and a[i] != y)
      continue;
    if(start != -1 and a[i] != a[start]){
      minDiffSoFar = i - start;
      if(minDiffSoFar < minDiff){
        minDiff = minDiffSoFar;
      }
    }
    start = i;
  }
  
  return minDiff;
}

int kadane(vector<int> & v, int start, int end){
  int maxSoFar = INT_MIN;
  int curSum = 0;
  for(int i = start; i <= end; ++i){
    curSum +=v[i];
    maxSoFar = max(maxSoFar,curSum);
    curSum = max(curSum,0);
  }
  return maxSoFar;
} 

int kadaneNeg(vector<int>&v, int start, int end){
  //neg
  for(int i = start; i <= end; ++i)
    v[i] = -v[i];
  
  int negSum = kadane(v, start, end);
  
  //back to positive
  for(int i = start; i <= end; ++i)
    v[i] = -v[i];
  //int posSum = kadaine(v,start, end);
  return -negSum;
}

int largestDiff(vector<int>&v){
  vector<int> minSumLeft(v.size(),0);
  vector<int> maxSumLeft(v.size(),0);

  vector<int> minSumRight(v.size(),0);
  vector<int> maxSumRight(v.size(),0);
  int absLeft = 0, absRight = 0;
  
  for(int i = 0; i + 1 < v.size(); ++i){
    minSumLeft[i] = kadaneNeg(v,0,i);
    maxSumLeft[i] = kadane(v,0,i);
    minSumRight[i] = kadaneNeg(v,i+1,v.size()-1);
    maxSumRight[i] = kadane(v,i+1,v.size()-1);
    absLeft = max(maxSumLeft[i] - minSumRight[i], absLeft);
    absRight = max(maxSumRight[i] - minSumLeft[i], absRight);
  }
  return max(absLeft, absRight);
}

void findMirrorPairs(vector<std::pair<int,int> > & v){
  set<std::pair<int,int> > s;
  std::pair<int,int> mir;
  for(int i = 0; i < v.size(); ++i){
    s.insert(v[i]);
    mir = make_pair(v[i].second,v[i].first);
    if(s.find(mir) != s.end()){
      std::cout<<"{"<<v[i].first<<","<<v[i].second<<":"<<mir.first<<","<<mir.second<<"}"<<endl;
    }
  }
}
//Count distinct elements in sub-array of size k
void distinctNums(vector<int>&v, int k){
  for(int i = 0; i < v.size() - k + 1; ++i){
    set<int> s (v.begin() + i, v.begin() + i + k);
    std::cout<<"{"<<i<<","<<i+k-1<<"}= "<<s.size()<<endl;
  }
}
  //find permutations of y - string in x - string
void permutationSubstring(string& x, string& y){
  int n, m;
  if((n = x.size()) < (m = y.size()))
     return;
  
  multiset<char> w;//y
  multiset<char> v;//x
  
  for(int i = 0; i < m; ++i)
    w.insert(y[i]);
  
  for(int i = 0; i < n; ++i){
    if(i < m){
      v.insert(x[i]);
    }
    else {
      v.insert(x[i]);
      auto search = v.find(x[i-m]);
      if(search != v.end())
        v.erase(search);
    }
    if(w == v){
      string res {x.begin() + i - m+1,x.begin() + i+1};
      std::cout<<res<<endl;
    }
  }
}

void findTripletWithMaxProd(vector<int>& v){
  if(v.size() < 3)
    return;
  const int n = v.size();
  sort(v.begin(),v.end());
  if(v[n-1]*v[n-2]*v[n-3] > v[n-1]*v[0]*v[1])
    std::cout<<"Max triplet:"<<v[n-1]<<" "<<v[n-2]<<" "<<v[n-3]<<endl;
  else
    std::cout<<"Max triplet:"<<v[n-1]<<" "<<v[0]<<" "<<v[1]<<endl;
  
}

int knapsack(vector<int>& v, vector<int>& w, int maxW, int ind){
  if(maxW < 0)
    return INT_MIN;
  if(ind < 0 or maxW == 0)
    return 0;
  
  int include = v[ind] + knapsack(v, w, maxW - w[ind], ind - 1);
  
  int exclude = knapsack(v, w, maxW, ind - 1);
  
  return max(include, exclude);
}

void largestSubArray(vector<int>& v, vector<vector<int> >&res){
  set<int> s;
  int i = 0;
  auto it = s.find(v[i]);
  while(it == s.end() and i < v.size()){
    s.insert(v[i]);
    ++i;
    it = s.find(v[i]);
  }
  
  int start = 0;
  for(int end = i; end < v.size(); ++end){
    it = s.find(v[end]);

    if(it != s.end()){
      while(v[start] != v[end]){
        s.erase(v[start]);
        ++start;
        it = s.find(v[end]);
      }
      if(v[start] == v[end])
        ++start;
    }
    else
      s.insert(v[end]);
    
    res.push_back(vector<int>(v.begin()+start,v.begin() + end + 1));
  }
}

void findLongestActivity(vector<std::pair<int,int> >& v, vector<std::pair<int,int> >& res){
  int begin = 0,end = 0;
  
  for(auto el: v){
    if(begin <= el.first and end <= el.first){
      begin = el.first;
      end = el.second;
      res.push_back(el);
    }
  }
}

int findJobSequence(map<int,std::pair<int,int> >&m){
  int res = 0;
  vector<int>schedule(10,0);
  int i = 0;
  
  for(auto it = m.rbegin(); it != m.rend(); ++it){
    std::cout<<it->first<<endl;
    while((it->second.second - 1 - i) >= 0 and schedule[it->second.second - 1 - i] != 0)
      ++i;

    if((it->second.second - 1 - i) >= 0){
      schedule[it->second.second - 1 - i] = it->second.first;
      res += it->first;
    }
    i = 0;
  }
  return res;
}

void sortArrayOfLists(vector<list<int> >& v){
  int minEl = 0, minInd = 0;
  
  while(minEl != INT_MAX){
    minEl = INT_MAX;
    for(int i = 0; i < v.size(); ++i){
      if(!v[i].empty() and v[i].front() < minEl){
        minEl = v[i].front();
        minInd = i;
      }
    }
    if(minEl != INT_MAX){
      std::cout<<v[minInd].front()<<" ";
      v[minInd].pop_front();
    }
  }
  std::cout<<endl;
}

//smallest range with at least one element from each of the given lists
void smallestRange(vector<vector<int> >&v){
  vector<int> res(v.size(),0);
  int diff = INT_MAX;
  int minInd = 0;
  std::pair<int,int> result{0,INT_MAX};//min,max
  std::pair<int,int> cur{INT_MAX,INT_MIN};

  for(int k = 0; k < v[0].size(); ++k){
    res[0] = v[0][k];
    
    for(int i = 1; i < v.size(); ++i){
      for(int j = 0; j < v[i].size(); ++j){
        if(abs(res[0]-v[i][j]) < diff){
          minInd = j;
          diff = abs(res[0]-v[i][j]);
        }
      }
      res[i] = v[i][minInd];
      diff = INT_MAX;
    }
    //find min/max in res
    for(auto e: res){
      if(cur.first > e) cur.first = e;
      if(cur.second < e) cur.second = e;
    }
    //if range in cur < result
    if((cur.second - cur.first) < (result.second - result.first))
      result = cur;
    
    //reset cur for next iteration
    cur.first = INT_MAX;
    cur.second = INT_MIN;
  }
  std::cout<<"min range is: "<< result.first<<" - "<< result.second<<endl;
}

struct Node1{
  int value, array, ind;
  Node1(int v, int a, int i):value(v),array(a),ind(i){}
}; 

struct comp{
  bool operator()(Node1 l, Node1 r)const{
    return l.value > r.value;
  }
};

std::pair<int,int> smallestRange2(vector<vector<int> > & v){
  std::pair<int,int> p {0,INT_MAX};
  priority_queue<Node1,vector<Node1>,comp> pq;
  int maxEl = INT_MIN;
  
  for(int i = 0; i < v.size(); ++i){
    Node1 n(v[i][0],i,0);
    pq.emplace(n);
    maxEl = max(maxEl, n.value);
  }
  p = std::pair<int,int>(pq.top().value, maxEl);
  
  while(true){
    Node1 n = pq.top();
    int row = n.array;
    int ind = n.ind;
    pq.pop();
    
    if(ind+1 > v[row].size()-1)
      return p;
    
    pq.push(Node1(v[row][ind+1],row,ind+1));
    maxEl = max(maxEl,v[row][ind+1]);
    
    if(maxEl - pq.top().value < p.second - p.first)
      p = std::pair<int,int>(pq.top().value,maxEl);
  }
  return p;
}

int kthSmallest(vector<int>& a, const int k){
  if (a.size() < k)
    return -1;

  priority_queue<int,vector <int> > pq;
  for(int i = 0; i < k; ++i)
    pq.push(a[i]);

  for(int i = k; i < a.size(); ++i)
    if(a[i] < pq.top()){
      pq.pop();
      pq.push(a[i]);
    }

  return pq.top();
}

int indexLongestOnes(vector<int>&v){
  int count = 0;
  int start = 0;
  int maxLength = -1, maxInd = -1;
  int zeroInd = -1;
  
  for(int j = 0; j < v.size(); ++j){
    if(v[j] == 0 ){
      if(count == 1)
        start = zeroInd + 1;
      count = 1;
      zeroInd = j;
    }
    if(count == 1 and maxLength < j - start + 1){
      maxLength = j - start + 1;
      maxInd = zeroInd;
    }
  }
  return maxInd;
}

string longestDistinctSubstring(string& s){
  int start = 0;
  int maxLength = 0,maxStart = 0;
  unordered_map<char,int> m;
  
  for(int i = 0; i < s.size(); ++i){
    auto it = m.find(s[i]);
    
    //not distinct element
    if(it != m.end()){
      while(s[start] != s[i] and start < i){
          m.erase(s[start]);
        ++start;
      }
      if(s[start] == s[i])
        ++start;
      
    } else {
      m.insert({s[i],1});
    }
    if(maxLength < i - start + 1){
      maxLength = i - start + 1;
      maxStart = start;
    }
  }
  return string(s, maxStart, maxLength);
}

string longestDistinctSubstring2(string& s){
  int maxLength = 0, maxStart = 0;
  int start = 0;
  vector<bool> v(256,false);
  
  for(int i = 0; i < s.size(); ++i){

    if(v[s[i]]){
      while(s[i] != s[start]){
        v[s[start]] = false;
        ++start;
      }
      ++start;
    }
    else {
      
      v[s[i]] = true;
      if(maxLength < i - start + 1){
        maxLength = i - start + 1;
        maxStart = start;
      }
    }
    
  }
  return string(s, maxStart, maxLength);
}

std::pair<int,int> minSumSubArray(vector<int>&v, int k){
  priority_queue<int,vector<int> > pq;
  
  for(int i = 0; i < k; ++i)
    pq.push(v[i]);

  for(int i = k; i < v.size(); ++i){
    if(v[i] < pq.top()){
      pq.pop();
      pq.push(v[i]);
    }
  }
  int first = pq.top();
  for(int i = 0; i < pq.size(); ++i)
    pq.pop();
  
  return make_pair(first,pq.top());
}

bool findSubArray(vector<int> v, int sum){
  
  unordered_set<int> s;
  int sumSoFar = 0;
  
  s.insert(0);
  for(int i = 0; i < v.size(); ++i){
    sumSoFar += v[i];
    
    if(s.find(sumSoFar - sum) != s.end())
      return true;
    s.insert(sumSoFar);
  }
  
  return false;
}

 const int sizeArray = 4;
int findSum(array<int,sizeArray> &a, int ind, int target){
  if(target == 0)
    return 1;
  if(ind < 0)
    return 0;
  
  int include = 0, exclude = 0;
  
  include = findSum(a, ind-1, target + a[ind])
           + findSum(a, ind-1, target - a[ind]);
  
  exclude = findSum(a, ind-1, target);

  return include + exclude;
  
   //http://www.techiedelight.com/find-ways-calculate-target-elements-array/
   //array<int,sizeArray> a3 = {5,3,-6,2};
   //std::cout<<findSum(a3,sizeArray-1, 6)<<endl;
   
} 

 struct Edge{
  int src;
  int dest;
};

class Graph{
  vector<vector<int> > adjList;
  int n = 0;
public:
  Graph(vector<Edge>& v, int size): adjList(size,vector<int>()), n(size){
    for(int i = 0; i < v.size(); ++i){
      adjList[v[i].src].push_back(v[i].dest);
      adjList[v[i].dest].push_back(v[i].src);
    }
  }
   void bfs(int w, vector<bool>& explored){
    explored[w] = true;
    queue<int> q;
    q.push(w);
    while(!q.empty()){
      int temp = q.front(); q.pop();
      std::cout<<temp<<" ";
      for(int e: adjList[temp]){
        if(!explored[e]){
          explored[e] = true;
          q.push(e);
        }
      }
    }
  } 

  void bfsRecursive(queue<int>& q, vector<bool>& explored){
    int w = q.front();
    q.pop();
   
    explored[w] = true;
    std::cout<<w<<" ";
    for(int u: adjList[w]){
      if(!explored[u]){
        explored[u] = true;
        q.push(u);
      }
    }
    if(!q.empty())
      bfsRecursive(q, explored);
  }
  void dfs(int w, vector<bool>& explored){
    stack<int> s;
    s.push(w);

    while(!s.empty()){
      int v = s.top();
      s.pop();
      
      if(explored[v])
        continue;
      
      explored[v] = true;
      std::cout<<v<<" ";
      for(auto it = adjList[v].rbegin(); it != adjList[v].rend(); ++it){
        if(!explored[*it])
          s.push(*it);
      }
      
    }
  }
  void dfsRecursive(int w, vector<bool>& explored){
    explored[w] = true;
    std::cout<<w<<" ";
    for(auto u: adjList[w]){
      if(!explored[u])
        dfsRecursive(u, explored);
    }
  }
}; 

int sum(){
  const vector<int> v = {1,2,3,4};
  int sum = 0;
  
  for(size_t i = 0; i < v.size(); ++i)
    sum += v[i];
  
  return sum;
}

template<typename T>
void sortVector(vector<T>& arr){
  sort(arr.begin(), arr.end());
}

template<typename T>
void printVector(vector<T>& arr){
  for(auto e: arr)
    std::cout<<e<<" ";
  std::cout<<endl;
}

int missingTerm(vector<int>& v){
  size_t start = 0, end = v.size()-1;
  size_t mid = 0;
  int step = (v[end] - v[start])/v.size();
  
  while(start < end){
    mid = (end - start)/2 + start;
    
    if(v[mid] - v[0] == static_cast<int>(mid) * step)
      start = mid + 1;
    else
      end = mid;
  }
  return v[start] - step;
  //http://www.techiedelight.com/find-missing-term-sequence-ologn-time/
  //  vector<int> v13 = {5,7,9,11,15};
  //  std::cout<<"missing number: "<<missingTerm(v13)<<"\n";
   
}

void seq2N(vector<int>&v, int cur, const int n){
  //check for full vector
  if(cur > n){
    std::cout<<"result array: ";
    for(int e: v)
      std::cout<<e<<" ";
    std::cout<<"\n";
    return;
  }
  
  for(int i = 0; i < 2*n; ++i){

  if(i + cur + 1 < 2*n and v[i] == 0 and v[i+cur+1] == 0){
      v[i] = v[i+cur+1] = cur;
 
      seq2N(v, cur+1, n);
    
      v[i] = v[i+cur+1] = 0;
    }
  }
  //http://www.techiedelight.com/find-combinations-of-elements-satisfies-given-constraints/
  //  int n{3};
  //  vector<int> v14(2*n,0);
  //  seq2N(v14, 1, n);
   
}

string decodeMinNumberFromString(string& s){
  string r {};
  stack<int> stk;
  for(int i = 0; i <= s.size(); ++i){
    stk.push(i+1);
    
    if(i == s.size() or s[i] == 'I'){
      while(!stk.empty()){
        r += to_string(stk.top());
        stk.pop();
      }
    }
  }
  return r;
  //calling//http://www.techiedelight.com/decode-the-given-sequence-construct-minimum-number-without-repeated-digits/
  //  string s6 {"DDDDD"};
  //  std::cout<<decodeMinNumberFromString(s6);
   
}

void digitsToLetters(vector<int>& v, size_t n, size_t index, string res){
  if(index == n){
    std::cout<<res<<"\n";
    return;
  }
  string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  int sum = 0;
  for(size_t j = index; j <= std::min(index+1, n-1); ++j){
    sum = (sum * 10) + v[j];
    if(sum <= 26)
      digitsToLetters(v,n, j+1, res + alphabet[sum-1]);
  }
  //calling http://www.techiedelight.com/combinations-of-words-formed-replacing-given-numbers-corresponding-english-alphabet/
  //  vector<int> v15 {1,2,2};
  //  string s7;
  //  digitsToLetters(v15, v15.size(), 0, s7);
   
}

bool balancedParenthesis(string exp){
  stack<char> s;
  for(char e: exp){
    if( e == '(' or e == '{' or e == '[' )
      s.push(e);
    
    if( e == ')' or e == '}' or e == ']' ){
      
      if(s.empty())
        return false;
      
      char top = s.top();
      s.pop();
      
      if ((top == '(' and e != ')') or
          (top == '{' and e != '}') or
          (top == '[' and e != ']'))
        return false;
      
    }
  }
  return s.empty();
  //http://www.techiedelight.com/check-given-expression-balanced-expression-not/
  //  string s10 = "{[}]}"; //"{}[]()";
  //  cout<<balancedParenthesis(s10)<<endl;
   
}

int findSubarray2(vector<int> a, int k){
  int sum  = 0;
  int maxLength  = 0;
  int low  = 0, high  = 0;
  
  for(low = 0; low < a.size(); ++low){
    
    while(high < a.size() and (sum + a[high]) <= k){
      sum += a[high];
      ++high;
    }
      sum = sum - a[low];
    
    maxLength = max(maxLength, high - low );
  }

  return maxLength;
  //  vector<int> v15 = {1, 2, 1, 0, 1, 1, 0};
  //  std::cout<<findSubarray2(v15, 4)<<endl;

   
}

void dfs(vector<vector<int> > & matrix, const int n, vector<bool>& explored,
         vector<bool>& exploring, int i){
  if(!explored[i]){
    explored[i] = true;
    for(int j = 0;j < n; ++j){
      if(matrix[i][j] == 1 and !explored[j]){
        exploring[j] = true;
        dfs(matrix, n, explored, exploring, j);
        explored[j] = true;
      }
    }
  }
}
int zombie(vector<string>& v){
  int res = 0;
  const int n = v.size();
  vector<vector<int> > matrix(n, vector<int>(n,0));
  for(int i = 0; i < v.size(); ++i)
    for(int j = 0; j < v[i].size(); ++j)
      matrix[i][j] =  v[i][j] - '0';
    
  
  vector<bool> explored(n);
  vector<bool> exploring(n);

  for(int i = 0; i < n; ++i){
    if(!explored[i]){
      exploring[i] = true;
      dfs(matrix, n, explored, exploring, i);
      explored[i] = true;
      ++res;
    }
  }
  return res;
  
  //  vector<string> v16{"1100",
  //  "1110",
  //  "0110",
  //  "0001"};
  //  std::cout<<zombie(v16)<<endl;  
}

 std::pair<int,int> translate(string& s){
  size_t ind = 0;
  while( s[ind] >= '0' and s[ind] <= '9')
    ++ind;

  int x = stoi(s.substr(0, ind),0,10) - 1;
 // ++ind;

  int y = 0;
  if(s[ind] <= 'H')
    y = s[ind] - 'A';
  else
    y = s[ind] - 'A' - 1;
  
 // cout<<s<<" "<<ind<<" "<<s[ind]<<" "<<y<<endl;
  return make_pair(x,y);
} 
int s1(int N, string& s){
  int res = 0;
  istringstream iss(s);
  vector<string> reservations{istream_iterator<string>{iss},
    istream_iterator<string>{}};
  
  vector<vector<bool> > seats(N,vector<bool>(10,true));
  
  for(auto r: reservations){
    std::pair<int,int> p = translate(r);
    seats[p.first][p.second] = false;
  }
  
  for(int i = 0; i < N; ++ i){
    if(seats[i][0] and seats[i][1] and seats[i][2])
      ++res;
    
    if((seats[i][3] and seats[i][4] and seats[i][5]) or
      (seats[i][4] and seats[i][5] and seats[i][6]))
      ++res;
    
    if(seats[i][7] and seats[i][8] and seats[i][9])
      ++res;
    
  }
  
  return res;
}

mutex mu;
void shared_print(string s, int i){
  lock_guard<mutex> guard(mu);
  std::cout<<s<< i<<"\n";

    // for(int i = 0; i < 100; ++i)
    // shared_print(string("from main: "), i);

} 

void function1(){
  for(int i = 0; i > -100; --i)
    shared_print(string("from thread1: "), i);
}

struct tree{
  int x;
  tree* l;
  tree* r;
  tree(int n):x(n),l(nullptr),r(nullptr){}
};

int rootToLeaf(tree* t, map<int,int> m){
  
  if(!t){
   // std::cout<<m.size()<<endl;
    return m.size();
  }

  int count = 0;
  
  auto it = m.find(t->x);
  if (it != m.end())
    m[t->x] = 1;
  else
    ++m[t->x];
 // std::cout<<t->x<<" "<<m.size()<<endl;

  int l = rootToLeaf(t->l, m);
  int r = rootToLeaf(t->r, m);
  count = max(count,l);
  count = max(count,r);
  
  return count;
  // tree* t1 = new tree(4);
  // t1->l = new tree(5);
  // t1->r = new tree(6);
  // t1->r->l = new tree(1);
  // t1->r->r = new tree(6);
  
  // t1->l->l = new tree(4);
  // t1->l->l->l = new tree(7);
  // std::cout<<rootToLeaf(t1, m)<<endl;
}





// ---------- tests ----------

// your old main, run as it was and its output checked
void test_main(){
  CHECK(printed([&]{
  
  //map<int,int> m;
//  m[5] = 1;
//  std::cout<<m.size()<<endl;
//  ++m[5];
//  std::cout<<m[5]<<endl;  
 // std::thread t1(function1);
  
 // t1.join();


  vector<Edge> edges = {{1,2},{1,3},{1,4},{2,5},{2,6},
                        {5,9},{5,10},{4,7},{4,8},{7,11},{7,12}};
  const int n = 15;
  Graph g(edges, n);
  vector<bool> explored(n,false);
  queue<int> q;
  q.push(edges[0].src);
  
  for(int i = 1; i < edges.size(); ++i)
    if(!explored[i] and !q.empty())
        //g.bfsRecursive(q, explored);
        //g.bfs(i,explored);
        g.dfs(i,explored);
        // g.dfsRecursive(i, explored);
  std::cout<<endl;
  }) == "1 2 5 9 10 6 3 4 7 11 12 8 \n");


/*  printLast10Lines("in.dat");
  SmartPointer<int> sp1(new int(3));
  SmartPointer<int> sp2(new int(3));
  int* i1 = new int(1);
  std::cout<<i1<<" "<<*i1<<" " << &i1<<endl;
  shared_ptr<int> pt1(new int(30));
  seiveErathosphen(20);
  std::cout<<neg(9)<<endl;
  std::cout<<mult(3,4)<<endl;
  std::cout<<divide(12,1)<<endl;
  vector<string> v = {"cat","abc","act"};
//  vector<vector<string> > res{};
//  groupStrings(v,res);
  for(auto vec: res){
    for(auto s: vec)
      std::cout<<s<<" ";
    std::cout<<endl;
  }
  */
 /*   float* b = new float[10]();
    float *e = new float[10];
    std::cout<<*b<<" "<<*e<<endl;
    return 0;
    
    char gs[5] = {'a','b','c','d','e'};
    char* ptr = &gs[2];
    char g = *ptr;// *(++ptr);
  //  std::cout<<*ptr<<" "<<g<<endl;
*/
    /*
    auto a1 = 5;
    auto a2 = f();
    decltype(a2) d4;
    decltype(f()) d5 = 5;
    double a3 = 4.0;
    auto &a6 = a3;
    std::cout<<typeid(decltype(a2)).name()<<endl;
    std::cout<<d5<<endl;
     */
  //  std::regex:smart matches;
 //   auto x = std::regex_search(target,matches, expr);
 /*
    int r = 0;
    int arr[5] = {2,4,6};
    int* p = arr;
//    r = p+2;
  //  r = *(arr+2);
    r = p[2];
   // r = *arr[2];
    r = *(arr + *p);
    std::cout<<r<<endl;
    return 0;
   */
    
    
    /*const int N = 5;
    const int Repeats = 100;
    vector<int> sums {0, 0, 0, 0, 0};

    RandomNumbers<int,N> r = {-1, 0, 1, 2, 3};
    for(int i = 0; i < 100; ++i)
        ++sums[r.nextNum()];
    for_each(sums.begin(), sums.end(),[&](int n){std::cout<<n<<endl;});
    return 0;
   */
    
    /*  auto p = make_shared<int>(2);
    weak_ptr<int> wp = p;
    {
        auto sp = wp.lock();
        std::cout<<*sp<<endl;
    }
    p.reset();
    if(wp.expired())
        std::cout<<"wp is expired"<<endl;
    
*/
/*
    std::vector<int>v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    std::for_each(std::begin(v),std::end(v), [](int n){std::cout<<n<<endl;});
    auto is_odd = [](int n){return n%2 == 1;};
    auto pos = std::find_if(std::begin(v), std::end(v),is_odd);
    if(pos!=std::end(v))
        std::cout<<*pos<<endl;
    
    std::cout<<endl;
    std::function<int(int)> fib = [&fib](int n){return n < 2 ? 1 : fib(n-1)+fib(n-2);};

    std::cout<<fib(5)<<endl;
 
  */
      /*   std::cout<<*ptrS<<" "<<ptrS<<endl;
    {
        auto_ptr<Base> ptr1 (new Base());
        std::cout<<ptr1->s<<endl;
        auto_ptr<Base> ptr2 (ptr1);
        unique_ptr<Base> ptr3(new Base());
        unique_ptr<Base> ptr4(move(ptr3));
    }*/
}

// the calls from the commented-out part of your old main
void test_old_main(){
  CHECK(printed([&]{
  vector<int> v12{0,5,-7,1,-4,7,6,1,4,1,10};
  
  std::cout<<"sorting array: "<<endl;
  printVector(v12);
  sortVector(v12);
  printVector(v12);
  
  if(findSubArray(v12,15))
    std::cout<<"sub array exists"<<endl;
  else
    std::cout<<"sub array doesnt exists"<<endl;
  const bool found = any_of(begin(v12),end(v12),[](int i){return i > 9;});
  std::cout<<"found is "<<found<<endl;
  }) == "sorting array: \n"
        "0 5 -7 1 -4 7 6 1 4 1 10 \n"
        "-7 -4 0 1 1 1 4 5 6 7 10 \n"
        "sub array exists\n"
        "found is 1\n");
  // current output; what the pair should be is unclear
  CHECK(printed([&]{
  vector<int> v11{10,4,2,5,6,3,8,1};
  std::pair<int,int> res11 = minSumSubArray(v11, 3);
  std::cout<<"minSumSubArray: ("<<res11.first<<" , "<<res11.second<<")"<<endl;
  }) == "minSumSubArray: (3 , 1)\n");
  CHECK(printed([&]{
  string s3{"findlongestsubstring"};
  std::cout<<longestDistinctSubstring(s3)<<endl;
  std::cout<<longestDistinctSubstring2(s3)<<endl;
  }) == "dlongest\ndlongest\n");
  CHECK(printed([&]{
  vector<int> v10 = {1,0,1,1,0,1,1,1,1,0,0};

  std::cout<<"Index to swap 0->1 to get longest sequence of '1' is :"
      <<indexLongestOnes(v10)<<endl;
  }) == "Index to swap 0->1 to get longest sequence of '1' is :4\n");
  CHECK(printed([&]{
  vector<int> a1 = {7,4,6,3,9,1};
  std::cout<<"K th smallest element is: "<<kthSmallest(a1,3)<<endl;
  }) == "K th smallest element is: 4\n");
  CHECK(printed([&]{
  vector<vector<int> > v9{{3,6,8,10,15},{1,5,12},{4,8,15,15},{2,6}};
  smallestRange(v9);
  std::pair<int,int> p = smallestRange2(v9);
  std::cout<<p.first<<" "<<p.second<<endl;
  }) == "min range is: 4 - 6\n4 6\n");
  CHECK(printed([&]{
  vector<list<int> > v8{{10,20,30,40},{15,25,35,45},{27,29,37,48},{32,33,39,50},{16,18,22,28}};
  sortArrayOfLists(v8);
  }) == "10 15 16 18 20 22 25 27 28 29 30 32 33 35 37 39 40 45 48 50 \n");
  CHECK(printed([&]{
  //profit std::pair<task,deadline>
  map<int,std::pair<int,int> > m3{{15,{1,9}},{2,{2,2}},{18,{3,5}},{1,{4,7}},{25,{5,4}},
    {20,{6,2}},{8,{7,5}},{10,{8,7}},{12,{9,4}},{5,{10,3}}};
  std::cout<<"maximum profit of job sequencing with deadlines: "<<findJobSequence(m3)<<endl;
  }) == "maximum profit of job sequencing with deadlines: 25\n"
        "20\n"
        "18\n"
        "15\n"
        "12\n"
        "10\n"
        "8\n"
        "5\n"
        "2\n"
        "1\n"
        "109\n");
  CHECK(printed([&]{
  vector<std::pair<int,int> > v7 {{1,4},{3,5},{0,6},{5,7},{3,8},
    {5,9},{6,10},{8,11},{8,12},{2,13},{12,14}};
  vector<std::pair<int,int> >res4{};
  findLongestActivity(v7,res4);
  std::cout<<"Longest activity without intersection: "<<endl;
  for(auto e: res4)
    std::cout<<"{"<<e.first<<","<<e.second<<"}"<<endl;
  }) == "Longest activity without intersection: \n"
        "{1,4}\n"
        "{5,7}\n"
        "{8,11}\n"
        "{12,14}\n");
  // current output; which subarrays should be listed is unclear
  CHECK(printed([&]{
  vector<int> v6 = {5,2,3,5,4,3};
  vector<vector<int> > res2{};
  largestSubArray(v6,res2);
  std::cout<<"Subarrays with distinct elements : "<<endl;
  for(auto s: res2){
    for(int i: s)
      std::cout<<i<<" ";
    std::cout<<endl;
  }
  }) == "Subarrays with distinct elements : \n"
        "2 3 5 \n"
        "2 3 5 4 \n"
        "5 4 3 \n");
  CHECK(printed([&]{
  vector<int> values = {20,5,10,40,15,25};
  vector<int> weights = {1,2,3,8,7,4};
  std::cout<<knapsack(values,weights, 10, values.size()-1)<<endl;
  }) == "60\n");
  CHECK(printed([&]{
  vector<int> v5 = {-4,1,-8,9,6};
  findTripletWithMaxProd(v5);
  }) == "Max triplet:9 -8 -4\n");
  CHECK(printed([&]{
  string s4{"XYYZXZYZXZYZ"};
  string s5{"XYZ"};
  permutationSubstring(s4, s5);
  }) == "YZX\n"
        "XZY\n"
        "YZX\n"
        "XZY\n");
  CHECK(printed([&]{
  vector<int>v2 = {2,1,2,3,2,1,4,5};
  int k = 5;
  distinctNums(v2,k);
  }) == "{0,4}= 3\n"
        "{1,5}= 3\n"
        "{2,6}= 4\n"
        "{3,7}= 5\n");
  CHECK(printed([&]{
  vector<std::pair<int,int> > v1={make_pair(2,3),make_pair(2,4),make_pair(3,2),
                           make_pair(1,3),make_pair(0,3)};
  findMirrorPairs(v1);
  }) == "{3,2:2,3}\n");
  CHECK(printed([&]{
  vector<int>v4={-3,-2,6,-3,5,-9,3,4,-1,-8,2};
   std::cout<<"largest circular sum (kadane): "<<largestDiff(v4)<<endl;
  }) == "largest circular sum (kadane): 19\n");
  CHECK(printed([&]{
  int x = 2;
  int y = 5;
  vector<int> a2 = {1,3,5,4,8,2,4,3,6,5};
  std::cout<<"MinDifference: "<<minDifferenceIndeces(a2,x,y)<<endl;
  }) == "MinDifference: 3\n");
}

// the example calls kept in comments inside the functions
void test_examples(){
  CHECK(printed([&]{
     Node* root = nullptr;
     vector<int> v = {2,1,4,3};
     for(int e:v){
         root = insertNode(root,e);
         Node* t = root;
         while(t){
             std::cout<<t->data<<" ";
             t = t->next;
         }
         std::cout<<"\n";
    }
    while(root){
      Node* next = root->next;
      delete root;
      root = next;
    }
  }) == "2 \n"
        "1 2 \n"
        "1 2 4 \n"
        "1 2 3 4 \n");
  CHECK(printed([&]{
   array<int,sizeArray> a3 = {5,3,-6,2};
   std::cout<<findSum(a3,sizeArray-1, 6)<<endl;
  }) == "4\n");
  CHECK(printed([&]{
    vector<int> v13 = {5,7,9,11,15};
    std::cout<<"missing number: "<<missingTerm(v13)<<"\n";
  }) == "missing number: 13\n");
  CHECK(printed([&]{
    int n{3};
    vector<int> v14(2*n,0);
    seq2N(v14, 1, n);
  }) == "result array: 3 1 2 1 3 2 \nresult array: 2 3 1 2 1 3 \n");
  CHECK(printed([&]{
    string s6 {"DDDDD"};
    std::cout<<decodeMinNumberFromString(s6);
  }) == "654321");
  CHECK(printed([&]{
    vector<int> v15 {1,2,2};
    string s7;
    digitsToLetters(v15, v15.size(), 0, s7);
  }) == "ABB\nAV\nLB\n");
  CHECK(printed([&]{
    string s10 = "{[}]}"; //"{}[]()";
    cout<<balancedParenthesis(s10)<<endl;
  }) == "0\n");
  CHECK(printed([&]{
    vector<int> v15 = {1, 2, 1, 0, 1, 1, 0};
    std::cout<<findSubarray2(v15, 4)<<endl;
  }) == "5\n");
  CHECK(printed([&]{
    vector<string> v16{"1100",
    "1110",
    "0110",
    "0001"};
    std::cout<<zombie(v16)<<endl;  
  }) == "2\n");
  CHECK(printed([&]{
    map<int,int> m;
   tree* t1 = new tree(4);
   t1->l = new tree(5);
   t1->r = new tree(6);
   t1->r->l = new tree(1);
   t1->r->r = new tree(6);
  
   t1->l->l = new tree(4);
   t1->l->l->l = new tree(7);
   std::cout<<rootToLeaf(t1, m)<<endl;
    delete t1->l->l->l; delete t1->l->l; delete t1->l;
    delete t1->r->l; delete t1->r->r; delete t1->r; delete t1;
  }) == "3\n");
}

// the failing inputs from the review, one or more per fix
void test_fixes(){
  string ab = "Ab", ba = "bA", cat = "cat", act = "act", abc = "abc";
  CHECK(permutation(ab, ba));
  CHECK(permutation(cat, act) && !permutation(cat, abc));

  CHECK(printed([]{ seiveErathosphen(20); }) == "2 3 5 7 11 13 17 19 \n");
  CHECK(divide(7,2) == 3 && divide(12,4) == 3 && divide(12,1) == 12);
  CHECK(neg(9) == -9 && neg(-4) == 4 && mult(3,4) == 12);

  {
    ofstream out("last10-test.txt");
    for(int i = 1; i <= 12; ++i)
      out<<i<<"\n";
  }
  CHECK(printed([]{ printLast10Lines("last10-test.txt"); }) == "3 4 5 6 7 8 9 10 11 12 \n");
  {
    ofstream out("last10-test.txt");
    out<<"1\n2\n3\n";
  }
  CHECK(printed([]{ printLast10Lines("last10-test.txt"); }) == "1 2 3 \n");
  remove("last10-test.txt");

  vector<int> values{9,7}, weights{5,4};
  CHECK(knapsack(values, weights, 1, 1) == 0);
  CHECK(knapsack(values, weights, 9, 1) == 16);

  vector<vector<int> > lists{{3,5,7,16},{0}};
  CHECK(smallestRange2(lists) == make_pair(0,3));

  string s1 = "pwwkew", s2 = "abcabcbb", s3 = "aa";
  CHECK(longestDistinctSubstring(s1) == "wke" && longestDistinctSubstring2(s1) == "wke");
  CHECK(longestDistinctSubstring(s2) == "abc" && longestDistinctSubstring2(s2) == "abc");
  CHECK(longestDistinctSubstring(s3) == "a" && longestDistinctSubstring2(s3) == "a");

  vector<Edge> cycle = {{0,1},{0,2},{1,3},{2,3}};
  Graph g(cycle, 4);
  vector<bool> explored(4,false);
  queue<int> q;
  q.push(0);
  CHECK(printed([&]{ g.bfsRecursive(q, explored); }) == "0 1 2 3 ");

  string d1 = "IIDDD", d2 = "DDIDDIID", d3 = "D";
  CHECK(decodeMinNumberFromString(d1) == "126543");
  CHECK(decodeMinNumberFromString(d2) == "321654798");
  CHECK(decodeMinNumberFromString(d3) == "21");

  vector<int> sub{4,1,1,5,1};
  CHECK(findSubarray2(sub, 2) == 2);

  vector<string> zombies{"1000","0101","0011","0111"};
  CHECK(zombie(zombies) == 2);

  // 100000 draws: each value close to its probability, no other values
  RandomNumbers<int,5> r = {-1, 0, 1, 2, 3};
  map<int,int> counts;
  for(int i = 0; i < 100000; ++i)
    ++counts[r.nextNum()];
  CHECK(counts.size() == 5 && counts.begin()->first == -1 && counts.rbegin()->first == 3);
  CHECK(abs(counts[-1] - 1000) < 300 && abs(counts[0] - 30000) < 1500 && abs(counts[1] - 58000) < 1500);
  CHECK(abs(counts[2] - 10000) < 800 && abs(counts[3] - 1000) < 300);

  vector<int> nums{1,2,3};
  int arr[] = {4,5};
  CHECK(accamulate(nums.begin(), nums.end(), 0) == 6);
  CHECK(make_ref(nums).size() == 3 && make_ref(nums)[2] == 3 && make_ref(arr,2)[1] == 5);
}

// the functions that were rewritten
void test_rewrites(){
  vector<int> a{1,3,5,4,8,2,4,3,6,5};
  CHECK(minDifferenceIndeces(a, 2, 5) == 3);
  vector<int> b{5,1,1,2,9,9,9,5};
  CHECK(minDifferenceIndeces(b, 2, 5) == 3);

  vector<int> c{1,2}, d{-10,-6}, e{-3,-2,6,-3,5,-9,3,4,-1,-8,2};
  CHECK(largestDiff(c) == 1);
  CHECK(largestDiff(d) == 4);
  CHECK(largestDiff(e) == 19);

  vector<int> f{0,0,1,0,1,1,1,0,1,1}, h{1,1,1}, z{0};
  CHECK(indexLongestOnes(f) == 7);
  CHECK(indexLongestOnes(h) == -1);
  CHECK(indexLongestOnes(z) == 0);

  vector<int> m1{2,4,6,8,10,12,16}, m2{1,2,3,5}, m3{1,5,7,9};
  CHECK(missingTerm(m1) == 14);
  CHECK(missingTerm(m2) == 4);
  CHECK(missingTerm(m3) == 3);
}

// a few of the small functions
void test_small(){
  CHECK(sum() == 10);
  vector<int> v{1,2,3};
  CHECK(printed([&]{ f(v, 2); f(v, 9); }) == "2\n9 is not found\n");

  vector<Edge> edges = {{1,2},{1,3},{1,4},{2,5},{2,6},
                        {5,9},{5,10},{4,7},{4,8},{7,11},{7,12}};
  Graph g(edges, 15);
  vector<bool> e1(15,false), e2(15,false);
  CHECK(printed([&]{ g.bfs(1, e1); }) == "1 2 3 4 5 6 7 8 9 10 11 12 ");
  CHECK(printed([&]{ g.dfsRecursive(1, e2); }) == "1 2 5 9 10 6 3 4 7 11 12 8 ");

  vector<string> words = {"cat","abc","act"};
  vector<vector<string> > groups{};
  groupStrings(words, groups);
  CHECK(groups.size() == 2 && groups[0].size() == 2 && groups[1][0] == "abc");
}

int main(){
  test_main();
  test_old_main();
  test_examples();
  test_fixes();
  test_rewrites();
  test_small();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
