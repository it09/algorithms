// Arithmetic with addition only, and recursion and dynamic programming exercises, as self-checking tests
// Negate, subtract, multiply and divide by adding; matrix chain cost; the largest a[l]-a[k]+a[j]-a[i]; equal and closest splits of a set.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <climits>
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
int neg(int a){
    int res = 0;
    int sign = a < 0 ? 1 : -1;
    while( a != 0){
        a +=sign;
        res+= sign;
    }
    return res;
}

int myMinus(int a, int b){
    return a + neg(b);
}

int myAbs(int a){
    if(a < 0)
        return neg(a);
    return a;
}

int myMult(int a, int b){
    int sum = 0;
    for(int i = 0; i < myAbs(b); i++){
        sum +=a;
    }
    if(b < 0)
        return neg(sum);
    
    return sum;
}

int myDiv(int a, int b){
    int x = 0;
    int prod = 0;
    bool negative = (a < 0) != (b < 0);
    
    a = myAbs(a);
    b = myAbs(b);
    while(prod + b <= a){
        prod +=b;
        x++;
    }
    
    
    return negative ? neg(x) : x;
}

int matrixChainMultiply(vector<int> dims, int i, int j){
    if(j <=i+1) return 0;
    int min = INT_MAX;
    
    for(int k = i+1; k < j; ++k){
        int cost =matrixChainMultiply(dims, i, k);
        cost+= matrixChainMultiply(dims, k, j);
        cost+= dims[i] * dims[j] * dims[k];
        if(cost < min)
            min = cost;
    }
    return min;
}

int maximizeExpression(vector<int> a){
    const int n = a.size();
    int L1[n+1], L2[n], L3[n-1], L4[n-2];
    for( int i = 0; i < n-2; ++i)
        L1[i] = L2[i] = L3[i] = L4[i] = INT_MIN;
    L1[n-2] = L2[n-2] = L3[n-2] = INT_MIN;
    L1[n-1] = L1[n] = L2[n-1] = INT_MIN;
    
    for(int i = a.size()-1; i >=0; --i){
        L1[i] = max(L1[i+1],a[i]);
        cout<<L1[i]<<endl;
    }
    cout<<endl;

    for(int i = a.size()-2; i >=0; --i){
        L2[i] = max(L2[i+1],L1[i+1]-a[i]);
        cout<<L2[i]<<endl;
    }
    
    cout<<endl;
    
    for(int i = a.size()-3; i >=0; --i){
        L3[i] = max(L3[i+1],L2[i+1]+a[i]);
        cout<<L3[i]<<endl;
    }
    cout<<endl;

    for(int i = a.size()-4; i >=0; --i){
        L4[i] = max(L4[i+1],L3[i+1]-a[i]);
        cout<<L4[i]<<endl;
    }
    return L4[0];
}

//#include "numeric"
bool halfSet(vector<int> v, int sum, int n){
    if(sum == 0)
        return true;
    if(n < 0 || sum < 0)
        return false;
    //for(int i = 0; i < n; ++i){
    int include = halfSet(v, sum - v[n], n-1);
        int exclude = halfSet(v, sum,n-1);
    return include || exclude;
}
bool twoSubsets(vector<int> v){
    int sum = std::accumulate(v.begin(), v.end(),0);
    return !(sum & 1) && halfSet(v, sum/2, v.size()-1);
}

int twoSubsets(vector<int> v, int n, int s1, int s2){
    if(n < 0) return abs(s1-s2);
    int include = twoSubsets(v,n-1,s1-v[n],s2);
    int exclude = twoSubsets(v, n-1, s1, s2-v[n]);
    
    return min(include, exclude);
}

// ---------- tests ----------

// the old main, with its commented-out calls as checks
void test_arithmetic(){
    int i = 4;
    //   cout<<neg(i)<<endl;
    //   i = myMinus(5,1);
    //   i = myMult(4,-4);
    //   i = myDiv(9,3);
    //   cout<<i<<endl;
  CHECK(neg(i) == -4);
  CHECK(myMinus(5,1) == 4);
  CHECK(myMult(4,-4) == -16);
  CHECK(myDiv(9,3) == 3);
  CHECK(neg(0) == 0 && neg(-7) == 7);
  CHECK(myAbs(-7) == 7 && myAbs(7) == 7);
  CHECK(myMult(-3,4) == -12 && myMult(-3,-4) == 12 && myMult(5,0) == 0);
  CHECK(myDiv(10,3) == 3);
  CHECK(myDiv(2,5) == 0 && myDiv(0,5) == 0);
  CHECK(myDiv(-9,3) == -3 && myDiv(9,-3) == -3 && myDiv(-9,-3) == 3);
}

// the old main: (AB)C costs 10*30*5 + 10*5*60 = 4500
void test_matrixChainMultiply(){
  CHECK(printed([&]{
    vector<int> dims={10,30,5,60};
    cout<<matrixChainMultiply(dims,0,dims.size()-1)<<endl;
  }) == "4500\n");
  vector<int> dims2 = {40,20,30,10,30};
  CHECK(matrixChainMultiply(dims2,0,dims2.size()-1) == 26000);
  vector<int> one = {10,20};
  CHECK(matrixChainMultiply(one,0,one.size()-1) == 0);
}

// the old main: 40 - 1 + 10 - 3 = 46; the function also prints its tables
void test_maximizeExpression(){
  string out = printed([&]{
    vector<int> a = {3,9,10,1,30,40};
    if(a.size() > 4)
        cout<<maximizeExpression(a)<<endl;
  });
  CHECK(out.size() >= 3 && out.compare(out.size() - 3, 3, "46\n") == 0);
  int res = 0;
  printed([&]{ res = maximizeExpression({1,2,3,4}); });
  CHECK(res == 2);
  printed([&]{ res = maximizeExpression({4,3,2,1}); });
  CHECK(res == -2);
}

// the old main: {3,2} and {1,1,3}
void test_halfSet(){
  CHECK(printed([&]{
    vector<int> a = {3,2,1,1,3};
    if(twoSubsets(a))
        cout<<"yes"<<endl;
    else
        cout<<"no"<<endl;
  }) == "yes\n");
  CHECK(!twoSubsets({1,2,4}));
  CHECK(!twoSubsets({1,1,4}));
  CHECK(halfSet({5}, 5, 0));
  CHECK(halfSet({1,2}, 3, 1));
  CHECK(!halfSet({1,2}, 4, 1));
}

// the old main: {10,25} and {20,15,5} differ by 5
void test_twoSubsets(){
  CHECK(printed([&]{
    vector<int> v = {10,20,15,5,25};
    cout<<"min difference: "<<twoSubsets(v, static_cast<int>(v.size()-1), 0, 0);
  }) == "min difference: 5");
  vector<int> v2 = {1,6,11,5};
  CHECK(twoSubsets(v2, static_cast<int>(v2.size()-1), 0, 0) == 1);
}

int main(){
  test_arithmetic();
  test_matrixChainMultiply();
  test_maximizeExpression();
  test_halfSet();
  test_twoSubsets();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
