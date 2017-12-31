// Array exercises, as self-checking tests
// Combinations, pair sums, Kadane, Dutch flag, duplicates, permutations, knapsack and more.
// Input: none. Output: a line for every failed check, then a summary.

#include <stdio.h>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <stack>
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

// ---------- exercises ----------

//find all combinations of size k
void comb(vector<int>& arr, vector<int> &v, int j, int k, vector<vector<int>> &res)
{
  if(v.size() == k){
    res.push_back(v);
    return;
    }
  for(int i = j; i < arr.size(); ++i){
    v.push_back(arr[i]);
    comb(arr,v,i+1,k,res);
    v.pop_back();
  }
}

//find pair with sum
void findPair(vector<int> &v, int sum){
  unordered_map<int,int> m;
  for(int i = 0; i < v.size(); ++i){
    int num = sum - v[i];
    auto it = m.find(num);
    if(it != m.end())
      cout<<"Sum found, indeces :"<<it->second<<" "<<i<<endl;
    else
      m.insert({v[i],i});
  }
}

//All permutations satisfying given constrains
//3 1 2 1 3 2
//2 3 1 2 1 3
void findAllElements(vector<int>& v, int elem, int n){
  if(elem > n){
    for(int e: v)
      cout<<e<<" ";
    cout<<endl;
  }
  for(int i = 0; i < 2*n; ++i){
    if(v[i] == -1 and (i + elem + 1) < 2*n and v[i + elem + 1] == -1){
      v[i] = elem;
      v[i + elem + 1] = elem;
      
      findAllElements(v,elem+1,n);
      
      v[i] = -1;
      v[i + elem + 1] = -1;
    }
  }
}

void kadane(vector<int> v){
  int largest_sum = 0;
  int sum_here = 0;
  int begin_sum_here = 0;
  int begin = 0, end = 0;
  
  for(int i = 0; i < v.size(); ++i){
    sum_here += v[i];
    if(sum_here <0){
      sum_here = 0;
      begin_sum_here = i+1;
    }
    if(sum_here > largest_sum){
      largest_sum = sum_here;
      begin = begin_sum_here;
      end = i;
    }
  }
  for(int i = begin; i <= end; ++i)
    cout<<v[i]<<" ";
  cout<<endl;
  
  cout<<"sum : "<< largest_sum<<endl;
}

void dutchFlag(vector<int>& f){
  int start = 0, mid = 0, end = f.size()-1;
  int pivot = 1;
  while(mid <= end){
    if(f[mid] < pivot){
      swap(f[mid],f[start]);
      ++start;
      ++mid;
    } else if(f[mid] > pivot){
      swap(f[mid],f[end]);
      --end;
    } else{
      ++mid;
    }
  }
}

int findDuplicate1(vector<int> v){
//hashing
  const int n = v.size();
  int duplicate = -1;
  bool a[n];
  for(auto& e: a)
    e = false;
  for(int e : v){
    if (a[e-1] == false)
      a[e-1] = true;
    else{
      duplicate = e;
      break;
    }
  }
  return duplicate;
}
int findDuplicate2(vector<int> v){
  int duplicate = -1;
  for(int i = 0; i < v.size(); ++i){
    if(v[abs(v[i])-1] >= 0)
      v[abs(v[i])-1] = -v[abs(v[i])-1];
    else{
      duplicate = abs(v[i]);
      break;
    }
  }
  return duplicate;
}
int findDuplicate3(vector<int> v){
  int XOR = 0;
  for(int e: v)
    XOR ^= e;
  for(int i = 1; i < v.size(); ++i)
    XOR ^= i;
  return XOR;
}
int findDuplicate4(vector<int> v){
  int sum = accumulate(v.begin(),v.end(),0);
  int n = v.size();
  int expectedSum = (n * (n+1))/2;
  return n - (expectedSum - sum);
  
}

void permutation1(string s, int n, string res){
  if(n == 1){
    cout<<res + s<<endl;
    return;
  }
  for(int i = 0; i < n; ++i){
    permutation1(s.substr(1), n-1, res + s[0]);
    rotate(s.begin(), s.begin()+1, s.end());
  }
}
void permutation2(string s, int i){
  if(i == s.size()-1){
    cout<<s<<endl;
    return;
  }
  for(int j = i; j < s.size(); ++j){
    swap(s[i],s[j]);
    permutation2(s, i+1);
    swap(s[i],s[j]);
  }
}

void equilibriumIndex(vector<int> v){
  vector<int> left (v.size(),0);
  left[0] = v[0];
  for(int i = 1; i < v.size(); ++i)
    left[i] = left[i-1] + v[i];
  int right = 0;
  for(int i = v.size()-1; i >=0; --i){
    right += v[i];
    if(right == left[i])
      cout<<"equilibrium is : "<<i<<endl;
  }
}

void rearrange(vector<int> v){
  for(int i = 1; i < v.size(); i+=2){
    if( v[i-1] > v[i] )
      swap(v[i-1],v[i]);
    if( i+1 < v.size() and v[i] < v[i+1])
      swap(v[i],v[i+1]);
  }
  for(int e:v)
    cout<<e<<" ";
  cout<<endl;
}

void rearrange(vector<int> x, vector<int> y){
  int k = 0;
  for(int i = 0; i < x.size(); ++i)
    if(x[i] != 0)
      x[k++] = x[i];
  for(int i = k; i < x.size(); ++i)
    x[i] = 0;
  
  --k;
  int j = y.size() - 1;
  for(int i = x.size()-1; i >= 0; --i){
    if(j < 0 || (k >= 0 && x[k] > y[j]))
      x[i] = x[k--];
    else
      x[i] = y[j--];
  }
  for(int e: x)
  cout<<e<<" ";
  cout<<endl;

}

int majorityVote(vector<int> v){
  unordered_map<int,int> m;
  for(int e:v)
    ++m[e];
  
  for(auto e: m)
    if(e.second > v.size()/2)
      return e.first;
  return -1;
}

void maxDifference(vector<int> v, int m){
  const int n = v.size();
  int max_diff = INT_MIN;
  int max_el = v[n-1];
  
  for(int i = n - 2; i >= 0; --i){
    if(v[i] > max_el)
      max_el = v[i];
    else
      max_diff = max(max_diff, max_el-v[i]);
  }
  cout<<max_diff<<endl;
}

 //k-Partition problem
bool checkSum(int s[] , int k){
    bool res = true;
    for(int i = 0; i < k; ++i)
        if(s[i] != 0)
            res = false;
    return res;
}

bool subsetSum(int s[], int n, int a[], int sumleft[], int k){
    if(checkSum(sumleft,k))
        return true;
    if(n < 0)
        return false;
    bool res = false;
    for(int i = 0; i < k; ++i){
        if(!res and (sumleft[i] - s[n] >= 0)){
            a[n] = i;
            sumleft[i] -= s[n];
            res = subsetSum(s, n-1, a, sumleft,k);
            sumleft[i] += s[n];
        }
    }
    return res;
}
void partition(int s[], int n, int k){
    if(k > n) return;
    int sum = accumulate(s, s+n, 0);
    int a[n], sumleft[k];
    for(int i = 0; i < k; ++i)
        sumleft[i] = sum/k;
  
    bool res = !(sum%k) and subsetSum(s, n-1, a, sumleft, k);
    if(!res){
        cout<<"partition is not possible"<<endl;
        return;
    }
    for(int i = 0; i < n; ++i)
      cout<<s[i]<<" ";
    cout<<"end"<<endl;

    cout<<"Partitions: "<<endl;
    for(int i = 0; i < k; ++i){
        for(int j = 0; j < n; ++j){
            if(a[j] == i)
                cout<<s[j]<<" ";
        }
        cout<<endl;
    }
}

void printWildCard(string s){
  stack<string> stack;
  stack.push(s);
  
  while(!stack.empty()){
    string tmp = stack.top();
    stack.pop();
    
    int index = tmp.find_first_of('?');
    if( index != std::string::npos){
      for(int i = 0; i < 2; ++i){
        tmp[index] = i + '0';
        stack.push(tmp);
      }
    } else {
      cout<<tmp<<endl;
    }
  }
}

int rodCut(vector<int> v, int n){
    if(n == 0)
        return 0;
    int maxValue = INT_MIN;
    for(int i = 1; i <= n; ++i){
        int cost = v[i-1] + rodCut(v, n - i);
        maxValue = (cost > maxValue ? cost : maxValue);
    }
    return maxValue;
}

int reductionCost(int num[], int n) {
        int sum;
    int res = 0;
    while(n > 1){
        sum = num[n-1] + num[n-2];
        res += sum;
        num[n-2] = sum;
        cout<<sum<<" "<<res<<endl;
        for(int i = 0; i < n; ++i)
            cout<<num[i]<<" ";
        cout<<endl;

        --n;
    }
    return num[0];
}

//compares each number with its neighbour, not with the last one chosen
int seqUtil(vector<int> v, int start,  bool flag){
    int res = 0;
    int i = start;
    if(start >= v.size())
        return 0;
    if(v[i-1] < v[i] and flag)
        res = max(res,1 + seqUtil(v,i+1,!flag));
     else if(v[i-1] > v[i] and !flag)
         res = max(res,1+ seqUtil(v,i+1,!flag));
     else res = max(res,seqUtil(v,i+1,flag));

    return res;
}
int longestSequence(vector<int> v){
    return 1+  max(seqUtil(v,1,true),seqUtil(v,1,false));
}

int countDenom(vector<int> v, int n, int x){
    if(x == 0)
        return 1;
    if(x < 0 || n < 0)
        return 0;
    
    int exc = countDenom(v, n, x - v[n]);
    int inc = countDenom(v, n-1, x);
    return exc+inc;
}

void comb(vector<int>& v, int ind, int n){
    if(ind > n){
        for(int e: v)
            cout<<e<<" ";
      cout<<"\n";
    }
    
    for(int i = 0; i < 2*n; ++i){
        if( v[i] == -1 and
            i+ind+1 < 2*n && v[i+ind+1] == -1){
            v[i] = v[i+ind+1] = ind;
            comb(v,ind+1,n);
            v[i] = v[i+ind+1] = -1;
        }
    }
}

string decode(string s){
    string res;
    stack<int> st;
    for(int i = 0; i <= s.length(); ++i){
        st.push(i+1);
        if(s.length() == i || s[i] == 'I'){
            while(!st.empty()){
              res.append(to_string(st.top()));
              st.pop();
            }
        }
    }
    return res;
}

void alphabetSeq(vector<int> v, string s, int index){
    if(index == v.size()){
        cout<<s<<"\n";
    }
    string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int sum = 0;
    for(int i = index; i <= std::min(index+1, static_cast<int>(v.size()-1)); ++i){
        sum = (sum*10) + v[i];
        if(sum <=26)
            alphabetSeq(v,s+alphabet[sum-1],i+1);
    }
    
}

void printAlphabet(vector<int> v, int start, string s){
    if(start == v.size()){
        cout<<s<<endl;
        return;
    }
    int sum = 0;
    string alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int size = (int)v.size()-1;
    for(int i = start; i <= min(start+1, size); ++i){
        sum = (sum*10) + v[i];
        if(sum <=26)
            printAlphabet(v,i+1,s+alphabet[sum-1]);
    }
}

int change(vector<int> denom, int n){
    if(n == 0) return 0;
    if(n < 0) return INT_MAX;
    
    int res = 0;
    int minCount = INT_MAX;
    for(int i = 0; i < denom.size(); ++i){
        cout<<res<<" "<< n<<endl;
        res = change(denom, n-denom[i]);
        if(res != INT_MAX)
            minCount = min(minCount, res+1);
    }
    return minCount;
}

int maxSum(vector<int> v, int start, int end){
    if(start == end)
        return v[end];
    int mid = (start + end)/2;
    int sum = 0;
    int left = INT_MIN, right = INT_MIN;
    
    for(int i = mid; i >= start; --i){
        sum += v[i];
        if(left < sum)
            left = sum;
    }
    sum = 0;
    for(int i = mid+1; i <= end; ++i){
        sum +=v[i];
        if(right < sum)
            right = sum;
    }
    int res = max(maxSum(v, start, mid), maxSum(v,mid+1,end));
    return max(res, left + right);
}

int knapsak(vector<int> values, vector<int>weights, unordered_map<string,int>lookup, int n, int w){
    if(w < 0)
        return INT_MIN;
    if(n < 0 || w == 0)
        return 0;
    string key = to_string(n)+"+"+to_string(w);
    if(lookup.find(key) == lookup.end()){
        int inc = values[n] + knapsak(values, weights, lookup, n-1, w - weights[n]);
        int exc = knapsak(values,weights, lookup, n-1, w);
        lookup[key] = max(inc,exc);
    }
    return lookup[key];
}

// ---------- tests ----------

void test_comb(){
  vector<int> arr = {1,2,3};
  vector<int> v{};
  vector<vector<int>> res{};
  comb(arr,v,0,2,res);
  CHECK(res == vector<vector<int>>({{1,2},{1,3},{2,3}}));
}

void test_findPair(){
  vector<int> arr = {8,7,2,5,3,1};
  CHECK(printed([&]{ findPair(arr,10); }) ==
        "Sum found, indeces :0 2\nSum found, indeces :1 4\n");
}

// both orders of 1 1 2 2 3 3 where the two k's have k numbers between them
void test_findAllElements(){
  int n = 3;
  vector<int> v (2*n,-1);
  CHECK(printed([&]{ findAllElements(v, 1, n); }) == "3 1 2 1 3 2 \n2 3 1 2 1 3 \n");
  vector<int> v2(2*n,-1);
  CHECK(printed([&]{ comb(v2,1,n); }) == "3 1 2 1 3 2 \n2 3 1 2 1 3 \n");
}

void test_kadane(){
  vector<int> v2 = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
  CHECK(printed([&]{ kadane(v2); }) == "4 -1 2 1 \nsum : 6\n");
}

void test_dutchFlag(){
  vector<int> flag = {0,1,2,1,0,0,0,2,1,1,0};
  dutchFlag(flag);
  CHECK(flag == vector<int>({0,0,0,0,0,1,1,1,1,2,2}));
}

void test_findDuplicate(){
  vector<int> v = {1,2,2,3,4};
  CHECK(findDuplicate1(v) == 2);
  CHECK(findDuplicate2(v) == 2);
  CHECK(findDuplicate3(v) == 2);
  CHECK(findDuplicate4(v) == 2);
}

void test_permutation(){
  string s = "ABC";
  string res{};
  CHECK(printed([&]{ permutation1(s, s.size(), res); }) == "ABC\nACB\nBCA\nBAC\nCAB\nCBA\n");
  CHECK(printed([&]{ permutation2(s, 0); }) == "ABC\nACB\nBAC\nBCA\nCBA\nCAB\n");
}

void test_equilibriumIndex(){
  vector<int> v = {0, -3, 5, -4, -2, 3, 1, 0};
  CHECK(printed([&]{ equilibriumIndex(v); }) ==
        "equilibrium is : 7\nequilibrium is : 3\nequilibrium is : 0\n");
}

void test_rearrange(){
  //rearrange that every second element is greater than left
  //and right elements
  vector<int> v{9,6,8,3,7};
  CHECK(printed([&]{ rearrange(v); }) == "6 9 3 8 7 \n");
  //put els from y into x into order
  vector<int> x = {0, 2, 0, 3, 0, 5, 6, 0, 0};
  vector<int> y = {1, 8, 9, 10, 15};
  CHECK(printed([&]{ rearrange(x,y); }) == "1 2 3 5 6 8 9 10 15 \n");
}

void test_majorityVote(){
  vector<int> v = {2,1,4,6,2,4,2,2,2,1,2,2,5};
  CHECK(majorityVote(v) == 2);
  CHECK(majorityVote({1,2,3}) == -1);
}

void test_maxDifference(){
  vector<int> v = {2,7,9,1,3,5};
  CHECK(printed([&]{ maxDifference(v,7); }) == "7\n");
}

// k partitions with equal sums: 60 / 5 = 12 each
void test_partition(){
  int s[] = {7, 3, 5, 12, 2, 1, 5, 3, 8, 4, 6, 4};
  int n = sizeof(s)/sizeof(s[0]);
  CHECK(printed([&]{ partition(s, n, 5); }) ==
        "7 3 5 12 2 1 5 3 8 4 6 4 end\nPartitions: \n2 6 4 \n8 4 \n3 1 5 3 \n12 \n7 5 \n");
  int s2[] = {1, 2};
  CHECK(printed([&]{ partition(s2, 2, 2); }) == "partition is not possible\n");
}

void test_printWildCard(){
  string s11{"1?10??"};
  CHECK(printed([&]{ printWildCard(s11); }) ==
        "111011\n111010\n111001\n111000\n101011\n101010\n101001\n101000\n");
}

void test_rodCut(){
  vector<int> price = {1,5,8,9,10};
  CHECK(rodCut(price, 4) == 10);   // two pieces of 2
}

// the total of the numbers, not the cost (see questions)
void test_reductionCost(){
  int n[] = {3,1,2,3};
  int res = 0;
  printed([&]{ res = reductionCost(n,4); });
  CHECK(res == 9);
}

void test_longestSequence(){
  vector<int> v2 = {8,9,6,4,5,7,3,2,4};
  CHECK(longestSequence(v2) == 6);   // 8 9 6 7 3 4
}

void test_countDenom(){
  vector<int>v = {1,2,3};
  CHECK(countDenom(v,static_cast<int>(v.size() - 1),4) == 4);   // 1111 112 22 13
}

void test_decode(){
  CHECK(decode("IIDDI") == "125436");
  CHECK(decode("DD") == "321");
  CHECK(decode("I") == "12");
}

void test_alphabet(){
  vector<int> v1{1,2,2};
  string s;
  CHECK(printed([&]{ alphabetSeq(v1, s, 0); }) == "ABB\nAV\nLB\n");
  CHECK(printed([&]{ printAlphabet(v1, 0, s); }) == "ABB\nAV\nLB\n");
  vector<int> v2{1,9,2,7};   // S, and no letter for 27
  CHECK(printed([&]{ alphabetSeq(v2, s, 0); }) == "AIBG\nSBG\n");
  CHECK(printed([&]{ printAlphabet(v2, 0, s); }) == "AIBG\nSBG\n");
}

void test_change(){
  vector<int> denom = {1,2,3};
  int res = 0;
  printed([&]{ res = change(denom,4); });
  CHECK(res == 2);
}

void test_maxSum(){
  vector<int> v5 = {2, -4, 1, 9, -6, 7, -3};
  CHECK(maxSum(v5, 0, v5.size()-1) == 11);   // 1 9 -6 7
  vector<int> v6 = {1, -1, 1};
  CHECK(maxSum(v6, 0, v6.size()-1) == 1);   // not 2: 1 and 1 are not next to each other
}

void test_knapsak(){
  unordered_map<string, int> lookup;
  vector<int> weights = {1,2,3,8,7,4};
  vector<int> values = {20,5,10,40,15,25};
  CHECK(knapsak(values,weights,lookup, 5,10) == 60);
  CHECK(knapsak({10},{5},lookup, 0,3) == 0);   // too heavy
}

int main(){
  test_comb();
  test_findPair();
  test_findAllElements();
  test_kadane();
  test_dutchFlag();
  test_findDuplicate();
  test_permutation();
  test_equilibriumIndex();
  test_rearrange();
  test_majorityVote();
  test_maxDifference();
  test_partition();
  test_printWildCard();
  test_rodCut();
  test_reductionCost();
  test_longestSequence();
  test_countDenom();
  test_decode();
  test_alphabet();
  test_change();
  test_maxSum();
  test_knapsak();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
