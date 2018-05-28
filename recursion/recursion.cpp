// Recursion and backtracking, as self-checking tests
// Cracking the Coding Interview (5th edition), chapter 9, and problems from techiedelight.com: n queens, robot path, magic index, subsets, parentheses, paint fill, coin change, permutations, knight's tour, maze.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <ostream>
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
#include <climits>
#include <sstream>
using namespace std;
/*
int fibonacci(int i, int * buf){
    if(i == 0) return 0;
    if(i == 1) return 1;
    if(buf[i]!= 0) return buf[i];
    buf[i] = fibonacci(i-1, buf) + fibonacci(i-2, buf);
    return buf[i];
}

int countWays(int n, int* buf){
    if(n < 0) return 0;
    if(n == 0) return 1;
    if(n == 1) return 1;
    if(buf[n] != -1) return buf[n];
    buf[n] = countWays(n-1, buf) + countWays(n-2, buf) + countWays(n-3, buf);
    return buf[n];
}
*/

/*
enum Color{ BLACK, YELLOW, GREEN, RED};

bool paintFill(Color **screen, int x, int y, Color prevColor, Color newColor, int N){
    if(x < 0 || x >= N || y < 0 || y >= N)
        return false;
    
    if(screen[y][x] == prevColor){
        screen[y][x] = newColor;
        paintFill(screen, x-1, y, prevColor, newColor, N);
        paintFill(screen, x+1, y, prevColor, newColor, N);
        paintFill(screen, x, y-1, prevColor, newColor, N);
        paintFill(screen, x, y+1, prevColor, newColor, N);
    }
    return true;
}

int makeChange(int n, int denom[], int index, int ** cashe){
    if(cashe[n][index] > 0) return cashe[n][index];
    if(index >= sizeof(denom)/sizeof(int) -1 ) return 1;
    int denomAmount = denom[index];
    int ways = 0;
    for(int i = 0; i* denomAmount < n; ++i){
        int amountRemaining = n - i * denomAmount;
        ways += makeChange(amountRemaining, denom, index +1, cashe);
    }
    map[n][index] = ways;
    return ways;
}

class Box{};

list<Box*> createStack(Box* boxes, Box bottom, hashmap<Box*, list<Box*>> m){
    if(m.comtains(bottom)) return m.getKey(bottom);
    int maxHeight = 0;
    list<Box*> maxStack = nullptr;
    for(int i = 0; i < N; ++i){
        if(boxes[i].canBeAbove(bottom)){
            list<Box*> newStack = createStack(boxes, boxes[i]);
            int newHeight = stackHeight(newStack);
            if(maxHeight < newHeight){
                maxHeight = newHeight;
                maxStack = newStack;
            }
        }
    }
    if(maxStack == nullptr)
        maxStack = 0;
    
    if(bottom != nullptr)
        maxStack.add(0, bottom);
    
    m.put(&bottom,maxStack);
    return maxStack;
}

int f(string str, bool res, int s, int e, hashmap<string, int> m){
    string key = str + s + e;
    if(m.contains(key)) return m.getValue(key);
    if(s == e){
        if(str[s] == '1' && res)
            return true;
        if(str[s] == '0' && !res)
            return true;
        return false;
    }
    
    int c = 0;
    if(res){
        for(int i = s+1; i < e; i += 2){
            char op = str[i];
            if(op == '&'){
                c += f(str, true, s, i-1,m) * f(str, true, i+1, e,m);
            }
            if(op == '|'){
                c+= f(str, true, s, i-1,m) * f(str, false, i+1, e,m);
                c+= f(str, false, s, i-1,m) * f(str, true, i+1, e,m);
                c+= f(str, true, s, i-1,m) * f(str, true, i+1, e,m);
            }
            if(op == '^'){
                c+= f(str, true, s, i-1,m) * f(str, false, i+1, e,m);
                c+= f(str, false, s, i-1,m) * f(str, true, i+1, e,m);
            }
        }
    }
    else{
        for(int i = s+1; i < e; i+=2){
            char op =str[i];
            if(op == '&'){
                c+= f(str, false, s, i-1,m) * f(str, false, i+1, e,m);
                c+= f(str, true, s, i-1,m) * f(str, false, i+1, e,m);
                c+= f(str, false, s, i-1,m) * f(str, true, i+1, e,m);
            }
            if(op == '|'){
                c+= f(str, false, s, i-1,m) * f(str, false, i+1, e,m);
            }
            if(op == '^'){
                c+= f(str, true, s, i-1,m) * f(str, true, i+1, e,m);
                c+= f(str, false, s, i-1,m) * f(str, false, i+1, e,m);
            }
        }
    }
    m.put(key,c);
    return c;
}


int main(int argc, char* argv[])
{
    int size, i, n;
    int arr[] = {1, 2, 3, 5};
    size = sizeof(arr)/sizeof(int);
    
    //get the number until which we need to iterate
    n = pow(2.0,(int)size);
    cout<<"The power set of {";
    for(i = 0; i < size-1; i++)
        cout<<arr[i]<<", ";
    cout<<arr[size-1];
    cout<<"} is:\n{\n";
    
    for(i = 0; i < n; i++)
        printSet(i,arr, size);
    cout<<"}\n";
    
    
    return 0;
}
*/

/*
void printSet(vector<int> v, int x){
    cout<<"{";
    for(int i = 0; i < v.size(); ++i){
        if((x & 1 ) == 1)
            cout<<v[i]<<",";
        x >>= 1;
    }
    cout<<"}"<<endl;
}

void printPermutation(vector<int> a){
    for(int i = 0; i < pow(2.0,a.size()); ++i){
        printSet(a, i);
    }
}
*/

/*
int findNumOnes(int a[], int n){
    
    if(a[n-1] == 0)
        return 0;
    if(a[0] == 1)
        return n;
    return findNumOnes(a, n/2) + findNumOnes(a+n/2, n-n/2);
}
void decode(vector<char> v){
    
    string res{};
    stack<char> s;
    for(int i = 0; i <= v.size(); ++i){
        s.push(i+1);
        if(i == v.size() or v[i] == 'I'){
            while(!s.empty()){
                res+=to_string(s.top());
                s.pop();
            }
        }
    }
    cout<<res<<endl;
}
int rodCut(vector<int>price, int n){
    if(n == 0)
        return 0;
    int res = INT_MIN;
    for(int i = 1; i <= n; ++i){
        int cost =price[i-1] + rodCut(price,n-i);
            if(cost> res)
                res = cost;
    }
    return res;
}
*/
/*
void addParen(int left, int right, string& res, vector<string>& v){
    if((left < 0) || (left > right) || (right < 0))
        return;
    if(left == 0 && right == 0){
        cout<<res<<endl;
        v.push_back(res);
        return;
    }
    if(left > 0){
        string s = res + '(';
        addParen(left-1, right, s, v);
    }
    if(right > left){
        string s = res + ')';
        addParen(left, right-1, s, v);
    }
}
*/
/*
int magicFast(std::vector<int> a, int start, int end){
    if(start > end || start < 0 || end >= a.size())
        return -1;
    
    int midIndex = (start + end)/2;
    int midValue = a[midIndex];
    if(midIndex == midValue)
        return midIndex;
    int leftIndex = min(midIndex-1,midValue);
    int left = magicFast(a, start, leftIndex);
    if(left >=0)
        return left;
    
    int rightIndex = max(midIndex+1,midValue);
    int right = magicFast(a, rightIndex,end);
    if(right>=0)
        return right;
    return -1;
}
*/

/*int main(){
 //   vector<int> v = {1,2,3,4,5};
    // int n = pow(2,v.size());
  //  for(int i = 0; i < n; ++i){
  //      printSet(v,i);
  //  }
  //  fib_even();
    
}
*/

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
bool isSafe(vector<vector<char>>& board, int r, int c){
  //check column
  for(int i = 0; i < r; ++i)
    if(board[i][c] == 'Q')
      return false;
  //check \ diagonal is empty
  for(int i = r, j = c; i >= 0 and j >= 0; --i, --j)
    if(board[i][j] == 'Q')
      return false;
  //check / diagonal
  for(int j = c, i = r; j < board[0].size() and i >= 0; ++j, --i)
    if(board[i][j] == 'Q')
      return false;

  return true;
}

void placeQueens(vector<vector<char>>& board,  int row, const int n){
  //check if all queens are placed, then print result
  if(row == n)
  {
    for(vector<char> r: board){
      for(char c: r)
        cout<<c;
      cout<<endl;
    }
    cout<<endl;
    return;
  }
  //row is fixed, looping through columns
  for(int i = 0; i < n; ++i){
    if(isSafe(board,row,i)){
      board[row][i] = 'Q';
      placeQueens(board,row+1,n);
      board[row][i] = '-';
    }
  }
  /*
   const int n = 4;
   vector<vector<char>> v(n,vector<char>(n,'-'));
   placeQueens(v,0,n);
   */
}

void getPath(vector<vector<bool>>& board, int r, int c, vector<vector<bool>>& exp,
            vector<pair<int,int>>& res){
  if(c > board[0].size()-1 or r > board.size()-1)
    return ;
  if(exp[r][c])
    return;
  else
    exp[r][c] = true;
  if(!board[r][c])
    return;
  res.push_back(make_pair(r,c));
  
  if(r == board.size()-1 and c == board[0].size()-1)
  {
    cout<<"path is: "<<endl;
    for(auto e: res)
      cout<<e.first<<","<<e.second<<" ";
    cout<<endl;
  }
  getPath(board,r+1,c,exp,res);
  getPath(board,r,c+1,exp,res);
  res.pop_back();
}

int magicFast(vector<int>& nums, int start, int end){
   if(start < 0 or start > nums.size()-1 or end < 0
      or end > nums.size()-1 or (end-start) < 0)
    return -1;
  int ind = (start + end)/2;

  if(nums[ind] == ind) return ind;
  int leftEnd = min(nums[ind],ind-1);
  int left = magicFast(nums, start, leftEnd);
  if(left>=0) return left;
  
  int rightStart = max(nums[ind], ind+1);
  int right = magicFast(nums, rightStart, end);
 if(right >= 0)
   return right;
  return -1;
}

void permutation(vector<int>& v, int i){
cout<<"{ ";
for(int j = 0; j < v.size(); ++j){
 if(i & 1)
   cout<<v[j]<<" ";
 i = i >> 1;
}
cout<<" }";
}

void parenthesis(string s, int n, int left, int right, vector<string>& res){
  if(left < 0 or right < 0 or right < left)
    return;
  if(left == 0 and right == 0)
    res.push_back(s);
  
  if(left < right){
    parenthesis(s + ')', n, left, right - 1, res);
  }
  if(left > 0){
    parenthesis(s + '(', n, left - 1, right ,res);
  }
}
enum Color{  White,  Black };
void paintFill(vector<vector<Color>>& board, int y, int x, Color & newColor, Color& oldColor){
  if(y < 0 or y >= board.size() or x < 0 or x >= board[0].size())
    return;
   // cout<<y<<" "<< board.size()<<" "<<x<<" "<<board[0].size()<<endl;

  if(board[y][x] == oldColor){
    board[y][x] = newColor;
    paintFill(board, y - 1,x, newColor, oldColor);
    paintFill(board, y + 1,x, newColor, oldColor);
    paintFill(board, y,x - 1, newColor, oldColor);
    paintFill(board, y,x + 1, newColor, oldColor);
  }
}

void makeChange(vector<int>& coins, int change, vector<vector<int>>& a, vector<int> cur, int& res){
  if(change < 0) return ;
 
  if(change == 0){
    ++res;
    a.push_back(cur);
  }
  //cout<<res<<" "<<change<<endl;
  for(int i = 0; i < coins.size(); ++i){
    change -= coins[i];
    cur.push_back(coins[i]);
    makeChange(coins, change, a, cur, res);
    change += coins[i];
    cur.pop_back();
  }
}

int fib(int n){
  int x{1}, y{1};
  if(n == 0 or n == 1)
    return 1;
  int k = 2;
  
  while(k < n){
    if(k%2 == 0)
      x += y;
    else
      y += x;
    
    ++k;
  }
  return x + y;
}
void permutation(string s, size_t ind, vector<string>& res){
  if(ind > s.size()-1){
    res.push_back(s);
    return;
  }
  for(size_t i = ind; i < s.size(); ++i){
    swap(s[ind],s[i]);
    permutation(s, ind+1, res);
    swap(s[ind],s[i]);
  }
}
void findAllCombinations(vector<int> v, int num){
  if(num > v.size()/2){
    for(int e:v) cout<<e<<" ";
    cout<<"\n";
    return;
  }
  for(int i = 0; i < v.size(); ++i){
    if((i + num + 1) < v.size() and v[i] == -1 and v[i+num+1] == -1){
      
      v[i] = v[i+num+1] = num;
      
      findAllCombinations(v, num+1);
      
      v[i] = v[i+num+1] = -1;
    }
  }
  /*//http://www.techiedelight.com/find-combinations-of-elements-satisfies-given-constraints/
   vector<int> v17(2*3,-1);
   findAllCombinations(v17,1);
   */
}

void printPermutOfStr(string s, const size_t index){
  if(index == s.size() -1){
    cout<<s<<"\n";
    return;
  }
  for(size_t i{index}; i < s.length(); ++i){
    swap(s[i],s[index]);
    printPermutOfStr(s, index+1);
    swap(s[index],s[i]);
  }
  /*//http://www.techiedelight.com/find-permutations-given-string/
   string s10{"ABC"};
   printPermutOfStr(s10, 0);
   */
}

void knightChess(vector<vector<int>> v, int r, int c, int cur){
  if(r >= v.size() or r < 0 or
     c >= v.size() or c < 0 or
     v[r][c])
    return;
  
  v[r][c] = cur + 1;
  if(cur == v.size()*v.size()-1 ){
    for(auto vv: v){
      for(int e: vv)
        cout<<e<<" ";
      cout<<endl;
    }
    return;
  }
  vector<int> row = {2, 1, -1, -2, -2, -1, 1, 2};
  vector<int> col = {1, 2, 2, 1, -1, -2, -2, -1};
  
  for(int i = 0; i < 8; ++i)
    knightChess(v, r + row[i], c + col[i], cur+1);
  
  v[r][c] = 0;
  /*//http://www.techiedelight.com/print-possible-knights-tours-chessboard/
   const int n = 5;
   vector<vector<int>> v(n, vector<int>(n,0));
   knightChess(v, 0, 0, 0);
   */
}

int shortestPathMeze(vector<vector<int>> v,
                     vector<vector<int>> exp,
                     int x, int y,
                     int end_x, int end_y){
  if(x < 0 or x >= v.size() or
     y < 0 or y >= v.size() or
     v[x][y] == 0 or exp[x][y] == 1)
    return INT_MIN;
  
  if(x == end_x and y == end_y)
    return 0;
  
  exp[x][y] = 1;
  vector<int> res (4,0);
  res[0] = shortestPathMeze(v, exp, x+1, y, end_x, end_y);
  res[1] = shortestPathMeze(v, exp, x-1, y, end_x, end_y);
  res[2] = shortestPathMeze(v, exp, x, y+1, end_x, end_y);
  res[3] = shortestPathMeze(v, exp, x, y-1, end_x, end_y);
  
  int min_res {INT_MAX};
  for(auto e:res){
    if(e != INT_MIN)
      min_res = min(min_res,e);
  }
  if(min_res == INT_MAX)
    return INT_MIN;
  return min_res + 1;
  /*//http://www.techiedelight.com/find-shortest-path-in-maze/
   random_device rd;
   mt19937 rand (rd());
   uniform_int_distribution<int> zero_ones(0,1);
   const int n = 4;
   vector<vector<int>> v16(n,vector<int>(n));
   
   for(auto &v:v16)
   for(auto& e: v)
   e = zero_ones(rand);
   
   for(auto &v:v16){
   for(auto& e: v)
   cout<<e<<" ";
   cout<<"\n";
   }
   vector<vector<int>> exp(n,vector<int>(n,0));
   cout<<shortestPathMeze(v16,exp,0,0,3,1)<<"\n";
   */
}

// ---------- tests ----------

// how many blocks of lines, separated by blank lines, a text has
int countBlocks(const string& text){
  stringstream in(text);
  string line;
  int blocks = 0, rows = 0;
  while(getline(in, line)){
    if(line.empty()){
      if(rows > 0)
        ++blocks;
      rows = 0;
    } else {
      ++rows;
    }
  }
  return blocks;
}

// solutions: 2 for 4 queens, 10 for 5, 4 for 6, 92 for 8
void test_placeQueens(){
  int expected[] = {0, 0, 0, 0, 2, 10, 4, 0, 92};
  for(int n : {4, 5, 6, 8}){
    vector<vector<char>> board (n,vector<char>(n,'-'));
    CHECK(countBlocks(printed([&]{ placeQueens(board,0,n); })) == expected[n]);
  }
  vector<vector<char>> board (4,vector<char>(4,'-'));
  CHECK(printed([&]{ placeQueens(board,0,4); }) == "-Q--\n---Q\nQ---\n--Q-\n\n--Q-\nQ---\n---Q\n-Q--\n\n");
}

void test_getPath(){
  vector<vector<bool>> open (2,vector<bool>(2,true));
  vector<vector<bool>> explored (2,vector<bool>(2,false));
  vector<pair<int,int>> res{};
  CHECK(printed([&]{ getPath(open,0,0,explored,res); }) == "path is: \n0,0 1,0 1,1 \n");
  // (1,0) leads nowhere: down from it is blocked, and so is right
  vector<vector<bool>> deadEnd = {{true, true, true}, {true, false, true}, {false, true, true}};
  vector<vector<bool>> explored2 (3,vector<bool>(3,false));
  vector<pair<int,int>> res2{};
  CHECK(printed([&]{ getPath(deadEnd,0,0,explored2,res2); }) == "path is: \n0,0 0,1 0,2 1,2 2,2 \n");
  vector<vector<bool>> blocked = {{true, true}, {true, false}};
  vector<vector<bool>> explored3 (2,vector<bool>(2,false));
  vector<pair<int,int>> res3{};
  CHECK(printed([&]{ getPath(blocked,0,0,explored3,res3); }) == "");
}

// the old main: a[4] is 4
void test_magicFast(){
  CHECK(printed([&]{
  vector<int> magicNums{-12,-5,0,2,4,8,10};
  cout<<magicFast(magicNums, 0, magicNums.size()-1)<<endl;
  }) == "4\n");
  vector<int> first{0,2,3};
  CHECK(magicFast(first, 0, 2) == 0);
  vector<int> none{1,2,3};
  CHECK(magicFast(none, 0, 2) == -1);
}

// the old main: every subset of {0,1,2}
void test_permutation_subsets(){
  CHECK(printed([&]{
  vector<int> v5 = {0,1,2};
  int n5 = pow(2.0,v5.size());
  for(int i = 0; i < n5; ++i)
    permutation(v5,i);
  cout<<endl;
  }) == "{  }{ 0  }{ 1  }{ 0 1  }{ 2  }{ 0 2  }{ 1 2  }{ 0 1 2  }\n");
}

// the old main
void test_parenthesis(){
  CHECK(printed([&]{
  string s1{};
  vector<string> res1{};
  parenthesis(s1, 3, 3, 3,res1);
  for(auto s: res1)  cout<<s<<" ";
  cout<<endl;
  }) == "()()() ()(()) (())() (()()) ((())) \n");
}

// the old main: an 8 by 8 board turns from 0 (White) to 1 (Black)
void test_paintFill(){
  const int n = 8;
  string white, black;
  for(int i = 0; i < n; ++i){
    for(int j = 0; j < n; ++j){
      white += "0 ";
      black += "1 ";
    }
    white += "\n";
    black += "\n";
  }
  CHECK(printed([&]{
  vector<vector<Color>> board1 (n,vector<Color>(n,Color::White));
  for(auto v: board1){
    for(Color c: v)
      cout<<c<<" ";
    cout<<endl;
  }
  Color newColor = Color::Black;
  Color oldColor = Color::White;
  paintFill(board1, 0, 0, newColor, oldColor);
  for(auto v: board1){
    for(auto e: v)
      cout<<e<<" ";
    cout<<endl;
  }
  }) == white + black);
  // only the area joined to the start changes colour
  vector<vector<Color>> board2 = {{White, Black, White}, {Black, Black, White}, {White, White, White}};
  Color newColor = Color::Black;
  Color oldColor = Color::White;
  paintFill(board2, 0, 2, newColor, oldColor);
  CHECK(board2[0][0] == White && board2[2][0] == Black && board2[0][2] == Black);
}

// the old main: orderings count separately, so 1 2 and 2 1 are two ways
void test_makeChange(){
  CHECK(printed([&]{
  vector<int> coins{1, 2};
  int change = 3;
  int ways {0};
  vector<vector<int>> res2{};
  vector<int> cur_res{};
  makeChange(coins, change, res2, cur_res, ways);
  cout<<"ways to change "<<change<<" : "<<ways<<endl;
  for(auto v: res2){
    for(int e: v)
      cout<<e<<" ";
    cout<<endl;
  }
  }) == "ways to change 3 : 3\n1 1 1 \n1 2 \n2 1 \n");
}

void test_fib(){
  CHECK(printed([&]{
  cout<<"Fibonacci: "<<fib(5)<<endl;
  }) == "Fibonacci: 8\n");
  CHECK(fib(0) == 1 && fib(1) == 1 && fib(2) == 2 && fib(6) == 13);
}

// the old main
void test_permutation_string(){
  CHECK(printed([&]{
  string s5 = "ABC";
vector<string> res5{};
permutation(s5, 0, res5);
for(auto s: res5)
  cout<<s<<" ";
cout<<endl;
  }) == "ABC ACB BAC BCA CBA CAB \n");
}

void test_findAllCombinations(){
  vector<int> v17(2*3,-1);
  CHECK(printed([&]{ findAllCombinations(v17,1); }) == "3 1 2 1 3 2 \n2 3 1 2 1 3 \n");
  vector<int> two(2*2,-1);
  CHECK(printed([&]{ findAllCombinations(two,1); }) == "");
}

void test_printPermutOfStr(){
  string s10{"ABC"};
  CHECK(printed([&]{ printPermutOfStr(s10, 0); }) == "ABC\nACB\nBAC\nBCA\nCBA\nCAB\n");
}

// a 5 by 5 board has 304 tours from a corner; each uses every number 1 to 25 once
void test_knightChess(){
  const int n = 5;
  vector<vector<int>> v(n, vector<int>(n,0));
  string out = printed([&]{ knightChess(v, 0, 0, 0); });
  stringstream in(out);
  int tours = 0;
  bool allValid = true;
  while(true){
    vector<int> seen(n*n + 1, 0);
    int x, count = 0;
    for(int i = 0; i < n*n && in>>x; ++i, ++count)
      if(x >= 1 && x <= n*n)
        ++seen[x];
    if(count == 0)
      break;
    ++tours;
    for(int k = 1; k <= n*n; ++k)
      if(seen[k] != 1)
        allValid = false;
  }
  CHECK(tours == 304);
  CHECK(allValid);
  CHECK(out.compare(0, 2, "1 ") == 0);
}

void test_shortestPathMeze(){
  vector<vector<int>> ring = {{1,1,1},{1,0,1},{1,1,1}};
  vector<vector<int>> exp(3,vector<int>(3,0));
  CHECK(shortestPathMeze(ring,exp,0,0,2,2) == 4);
  CHECK(shortestPathMeze(ring,exp,0,0,0,0) == 0);
  vector<vector<int>> blocked = {{1,1},{0,0}};
  vector<vector<int>> exp2(2,vector<int>(2,0));
  CHECK(shortestPathMeze(blocked,exp2,0,0,1,1) == INT_MIN);
  // a dead end next to the start, and the target behind a detour
  vector<vector<int>> detour = {{1,0,1},{1,0,1},{1,1,1}};
  vector<vector<int>> exp3(3,vector<int>(3,0));
  CHECK(shortestPathMeze(detour,exp3,0,0,0,2) == 6);
}

int main(){
  test_placeQueens();
  test_getPath();
  test_magicFast();
  test_permutation_subsets();
  test_parenthesis();
  test_paintFill();
  test_makeChange();
  test_fib();
  test_permutation_string();
  test_findAllCombinations();
  test_printPermutOfStr();
  test_knightChess();
  test_shortestPathMeze();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
