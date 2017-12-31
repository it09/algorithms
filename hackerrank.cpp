// HackerRank exercises, as self-checking tests
// Range additions, stock profit, longest increasing subsequence, tree height and level order, hourglass sum, inversions by merge sort.
// Input: none. Output: a line for every failed check, then a summary.

#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <set>
#include <queue>
#include <algorithm>
#include <climits>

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

// the tree node that height and levelOrder expect
struct Node{
  int data;
  Node* left;
  Node* right;
};
typedef Node node;

// ---------- functions being tested ----------
int f(){
    /*
     You are given a list of size , initialized with zeroes. You have to perform  operations on the list and output the maximum of final values of all the  elements in the list. For every operation, you are given three integers ,  and  and you have to add value  to all the elements ranging from index to (both inclusive)
     */
    long int N,K,p,q,sum,i,max=0,x=0;
    
    cin>>N>>K;
    vector<long int> a(N+1);
    
    for(i=0;i<K;i++)
    {
        cin>>p>>q>>sum;
        a[p]+=sum;
        if((q+1)<=N) a[q+1]-=sum;
    }
    
    for(i=1;i<=N;i++)
    {
        x=x+a[i];
        if(max<x) max=x;
        
    }
    
    cout<<max;
    return 0;
}


void maxProfit(vector<int>& v){
  int minIndex = 0, profit = 0;
  for(int i = 1; i < v.size(); ++i){
    if(v[i-1] > v[i])
      minIndex = i;
    if(v[i-1] < v[i] and (i == v.size()-1 or v[i] > v[i+1])){
      cout<<"buy on day"<< minIndex<<" sell on "<< i<<"\n";
      profit +=(v[i] - v[minIndex]);
    }
  }
  cout<<"total profit "<<profit<<"\n";
}

void longestIncSeq(vector<int> v){
  set<int> s;
  for(int e: v){
    auto ret = s.insert(e);
    set<int>::iterator it = ret.first;
    if(ret.second and ++it != s.end())
      s.erase(it);
  }
    for(int e: s)
      cout<<e<< " ";
    cout<<endl;
}

//height of binary tree
int height(Node* root) {
  if(!root)
    return -1;
  int l = height(root->left);
  int r = height(root->right);
  return 1 + max(l,r);
}

/*
//print the level order traversal of this tree. In level order traversal, we visit the nodes level by level from left to right
     1
      \
       2
        \
         5
        /  \
       3    6
        \
         4  
*/
void levelOrder(node * root) {
    queue<node*> q;
    q.push(root);
    while(!q.empty()){
        node* temp = q.front();
        q.pop();
        cout<<temp->data<<" ";
        if(temp->left)
            q.push(temp->left);
        if(temp->right)
            q.push(temp->right);
    }
}
/*
hourglass :
a b c
  d
e f g

1 1 1 0 0 0
0 1 0 0 0 0
1 1 1 0 0 0
0 0 2 4 4 0
0 0 0 2 0 0
0 0 1 2 4 0
*/
int hourGlassSum(vector<vector<int>> a, int n){
    int sum = 0;
    int maxSum = INT_MIN;
    for(int i = 0; i < n-2; ++i){
        for(int j = 0; j < n-2; ++j){
            sum = a[i][j] + a[i][j+1] + a[i][j+2]
                + a[i+1][j+1]
                + a[i+2][j] + a[i+2][j+1] + a[i+2][j+2];
            maxSum = max(maxSum, sum);
        }
    }
    return maxSum;
}

//count swaps in merge sort
void mergeSort(vector<int>& v, vector<int>& h, int start, int mid, int end, int& swaps){
  for(int i = start; i <= end; ++i)
    h[i] = v[i];
  
  int cur = start, left = start, right = mid+1;
  while(left <= mid and right <= end){
    if(h[left] > h[right]){
      v[cur++] = h[right++];
      swaps+= mid - left +1;
    }
    else
      v[cur++] = h[left++];
  }
  for(int i = left; i <= mid; ++i)
    v[cur++] = h[i];
}

void merge(vector<int>& v, vector<int>& h, int start, int end, int& swaps){
  if(end - start < 1)
    return;

  int mid = (end + start)/2;
  merge(v,h,start,mid,swaps);
  merge(v,h,mid+1,end,swaps);
  mergeSort(v,h,start,mid,end,swaps);
}

// ---------- tests ----------

// runs f with in as its standard input and returns what it printed
template<class F> string printedWithInput(const string& in, F f){
  stringstream input(in);
  streambuf* old = cin.rdbuf(input.rdbuf());
  string out = printed(f);
  cin.rdbuf(old);
  return out;
}

// 1..5 +3, 4..8 +7, 6..9 +1: positions 4 and 5 reach 10
void test_f(){
  CHECK(printedWithInput("10 3\n1 5 3\n4 8 7\n6 9 1\n", f) == "10");
  CHECK(printedWithInput("5 1\n1 5 7\n", f) == "7");
}

// the old main: rises 0-1, 2-4 and 6-7
void test_maxProfit(){
  vector<int> v = {1,5,2,3,7,6,4,5};
  CHECK(printed([&]{ maxProfit(v); }) == "buy on day0 sell on 1\nbuy on day2 sell on 4\nbuy on day6 sell on 7\ntotal profit 10\n");
  vector<int> up = {1,2,3};
  CHECK(printed([&]{ maxProfit(up); }) == "buy on day0 sell on 2\ntotal profit 2\n");
  vector<int> down = {5,4,3};
  CHECK(printed([&]{ maxProfit(down); }) == "total profit 0\n");
}

// the set ends up the size of the longest increasing subsequence
void test_longestIncSeq(){
  vector<int> v1 = {2,6,3,4,1,2,9,5,8};
  CHECK(printed([&]{ longestIncSeq(v1); }) == "1 2 4 5 8 \n");
  CHECK(printed([&]{ longestIncSeq({1,2,1}); }) == "1 2 \n");
  CHECK(printed([&]{ longestIncSeq({3,3,3}); }) == "3 \n");
}

// the tree drawn above levelOrder: 1, 2, 5, then 3 and 6, then 4
void test_tree(){
  Node n4{4, nullptr, nullptr};
  Node n3{3, nullptr, &n4};
  Node n6{6, nullptr, nullptr};
  Node n5{5, &n3, &n6};
  Node n2{2, nullptr, &n5};
  Node n1{1, nullptr, &n2};
  CHECK(height(&n1) == 4);
  CHECK(height(&n6) == 0);
  CHECK(height(nullptr) == -1);
  CHECK(printed([&]{ levelOrder(&n1); }) == "1 2 5 3 6 4 ");
}

void test_hourGlassSum(){
  vector<vector<int>> a = {{1, 1, 1, 0, 0, 0},
                           {0, 1, 0, 0, 0, 0},
                           {1, 1, 1, 0, 0, 0},
                           {0, 0, 2, 4, 4, 0},
                           {0, 0, 0, 2, 0, 0},
                           {0, 0, 1, 2, 4, 0}};
  CHECK(hourGlassSum(a, 6) == 19);
  vector<vector<int>> b(3, vector<int>(3, -1));
  CHECK(hourGlassSum(b, 3) == -7);
}

// the old main: 16 pairs are out of order
void test_merge(){
  CHECK(printed([&]{
  vector<int> data = {2,0,0,8,3,1,4,7,0,6};
  vector<int> h{};
  h.resize(data.size());
  int swaps{};
  merge(data, h, 0, data.size()-1,swaps);
  for(int e: data)
    cout<<e<<" ";
  cout<<endl;
  cout<<"swaps: "<<swaps<<endl;
  }) == "0 0 0 1 2 3 4 6 7 8 \nswaps: 16\n");
}

int main(){
  test_f();
  test_maxProfit();
  test_longestIncSeq();
  test_tree();
  test_hourGlassSum();
  test_merge();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
