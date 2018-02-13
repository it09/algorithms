// Sorting and searching: quicksort, merge sort, binary search, rotated-array search, sorted-matrix search
// Cracking the Coding Interview (5th edition), chapter 11.
// No input; self-tests print "N checks, M failed".

//
//  c11.cpp
//  x
//
//  Created by Iryna on 10/03/2014.
//  Copyright (c) 2014 Iryna. All rights reserved.
//

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>
#include <utility>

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
void quick(vector<int>&a, int start, int end){
  if(start >= end) return;
  
  int pivot = a[(start + end)/2];
  int i {start}, j{end};
  
  while(i <= j){
    while(a[i] < pivot)
      ++i;
    while(a[j] > pivot)
      --j;
    if(i <= j){
      swap(a[i],a[j]);
      ++i;
      --j;
    }
  }
  quick(a,start,j);
  quick(a,i,end);
}

void merge(vector<int>& a, vector<int>& h, int start, int mid, int end){

    int i1 = start;
    int i2 = mid+1;
    int cur = start;
    memcpy(&h[start], &a[start], sizeof(int)*(end - start +1));

    while(i1 <= mid and i2 <= end){
      if(h[i1] < h[i2])
        a[cur++] = h[i1++];
      else
        a[cur++] = h[i2++];
    }
    for(int i = i1; i <= mid; ++i)
      a[cur++] = h[i];
}

void mergeSort(vector<int>& a, int start, int end){
  if(start >= end) return;
  
  vector<int> h(end+1);
  int mid = (start + end)/2;
  mergeSort(a,start, mid);
  mergeSort(a,mid+1,end);
  merge(a, h, start, mid, end);
}

int binarySearch(vector<int>& v, int x){
  int mid {};
  int start = 0, end = v.size()-1;
  
  while(start <= end){
    mid = (start + end)/2;
    if(v[mid] > x)
      end = mid-1;
    else if (v[mid] < x)
      start = mid+1;
    if(v[mid] == x)
      return mid;
  }
  return -1;
}

int search(vector<int>&a, int start, int end, int x){
  if(start > end) return -1;
  int mid = (start + end)/2;
  if(a[mid] == x)
    return mid;
  
  if(a[start] < a[mid]){
    if(a[start] <= x and x <= a[mid])
      return search(a,start,mid,x);
    else
      return search(a,mid+1,end,x);
  } else if(a[mid] < a[start]){
    if(a[mid]<=x and x <= a[end])
      return search(a,mid,end,x);
    else
      return search(a,start,mid-1,x);
  } else if(a[start] == a[mid]){
    if(a[mid] != a[end])
      return search(a,mid+1,end,x);
    int res {};
    res = search(a,start,mid-1,x);
    if(res != -1)
      return res;
    return search(a,mid+1,end,x);
  }
  return -1;
}

bool searchMatrix(vector<vector<int>>& v, int x){
  int i = 0;
  int j = v[0].size()-1;
  while(i < v.size() and j >= 0){
  cout<<v[i][j]<<endl;
    if(v[i][j] == x)
      return true;
    if(x > v[i][j])
      ++i;
    else if(x < v[i][j])
      --j;
  }
  return false;
}

void bubbleSort(vector<int>& a){
  bool bubble{true};
  int n = a.size()-1;
  while(bubble){
    bubble = false;
    for(int i = 0; i < n; ++i){
      if(a[i] > a[i+1]){
        swap(a[i],a[i+1]);
        bubble = true;
      }
    }
    --n;
  }
}
int minFrom(vector<int>& a,int ind){
  int minIndex = ind;
  for(int i = ind+1; i < a.size(); ++i)
    if(a[minIndex] > a[i])
      minIndex = i;
  return minIndex;
}
void selectionSort(vector<int>&a){
  for(int i = 0; i < a.size(); ++i)
    swap(a[i],a[minFrom(a,i)]);
}

// ---------- tests ----------

// the values of a vector, separated by spaces
string str(const vector<int>& v){
  string res;
  for(int e : v)
    res += to_string(e) + " ";
  return res;
}

// your old main, run as it was and its output checked
void test_main(){
  CHECK(printed([&]{
  const int n = 8;
  vector<vector<int>> vv (n,vector<int>(n,0));
  int i = 0;
  for(vector<int>& v:vv)
    for(int &e: v)
      e = ++i;
  for(auto e: vv){
    for(int i: e)
      cout<<i<<" ";
    cout<<endl;
  }
  cout<<"search matrix: "<<searchMatrix(vv,30)<<endl;
  vector<int> v1{9,4,5,9,3,1};
//  quick(v1,0,v1.size()-1);
//  mergeSort(v1,0,v1.size()-1);
//  bubbleSort(v1);
  selectionSort(v1);
  for(int i:v1)
    cout<<i<<" ";
  cout<<endl;
  cout<<"binarySearch: "<<binarySearch(v1,5)<<endl;
  }) == "1 2 3 4 5 6 7 8 \n"
        "9 10 11 12 13 14 15 16 \n"
        "17 18 19 20 21 22 23 24 \n"
        "25 26 27 28 29 30 31 32 \n"
        "33 34 35 36 37 38 39 40 \n"
        "41 42 43 44 45 46 47 48 \n"
        "49 50 51 52 53 54 55 56 \n"
        "57 58 59 60 61 62 63 64 \n"
        "search matrix: 8\n16\n24\n32\n31\n30\n1\n"
        "1 3 4 5 9 9 \n"
        "binarySearch: 3\n");
}

void test_sorts(){
  vector<int> v1{9,4,5,9,3,1};
  quick(v1,0,v1.size()-1);
  CHECK(str(v1) == "1 3 4 5 9 9 ");
  v1 = {9,4,5,9,3,1};
  mergeSort(v1,0,v1.size()-1);
  CHECK(str(v1) == "1 3 4 5 9 9 ");
  v1 = {9,4,5,9,3,1};
  bubbleSort(v1);
  CHECK(str(v1) == "1 3 4 5 9 9 ");

  vector<int> a{3,1,2}, b{2,1};
  quick(a,0,2);
  quick(b,0,1);
  CHECK(str(a) == "1 2 3 " && str(b) == "1 2 ");
  vector<int> m{2,1,3,0};
  mergeSort(m,0,3);
  CHECK(str(m) == "0 1 2 3 ");

  // empty and one-element vectors
  for(int n = 0; n <= 1; ++n){
    vector<int> q(n,7), s(n,7), u(n,7), l(n,7);
    quick(q,0,q.size()-1);
    mergeSort(s,0,s.size()-1);
    bubbleSort(u);
    selectionSort(l);
    CHECK(str(q) == str(s) && str(u) == str(l) && str(q) == (n ? "7 " : ""));
  }
}

void test_binarySearch(){
  vector<int> v{1,3,4,5,9,9};
  CHECK(binarySearch(v,1) == 0);
  CHECK(binarySearch(v,4) == 2);
  CHECK(binarySearch(v,9) == 4 || binarySearch(v,9) == 5);
  CHECK(binarySearch(v,10) == -1);
  CHECK(binarySearch(v,0) == -1 && binarySearch(v,2) == -1);
  vector<int> w{1,2,3,4,5,6,7,8};
  bool all = true;
  for(int x = 1; x <= 8; ++x)
    all = all && binarySearch(w,x) == x-1;
  CHECK(all);
}

void test_search(){
  vector<int> a{15,16,19,20,25,1,3,4,5,7,10,14};
  CHECK(search(a,0,11,5) == 8);
  CHECK(search(a,0,11,25) == 4);
  CHECK(search(a,0,11,2) == -1);
  vector<int> b{4,5,6,1,2,3};
  CHECK(search(b,0,5,1) == 3);
  vector<int> c{2,1}, d{1,2,3,4};
  CHECK(search(c,0,1,1) == 1);
  CHECK(search(d,0,3,4) == 3);
  // duplicates
  vector<int> e{2,2,2,3,4,2}, f{3,4,1,1,1,1,1};
  CHECK(search(e,0,5,3) == 3);
  CHECK(search(f,0,6,4) == 1);
}

void test_searchMatrix(){
  vector<vector<int>> m{{1,2,3},{4,5,6}};
  vector<vector<int>> t{{1,2},{3,4},{5,6}};
  vector<vector<int>> s{{1,2},{3,4}};
  bool found3 = false, found6 = false, found100 = true, found0 = true;
  // searchMatrix prints each value it visits
  printed([&]{
    found3 = searchMatrix(m,3);
    found6 = searchMatrix(t,6);
    found100 = searchMatrix(s,100);
    found0 = searchMatrix(s,0);
  });
  CHECK(found3);
  CHECK(found6);
  CHECK(!found100);
  CHECK(!found0);
}

int main(){
  test_main();
  test_sorts();
  test_binarySearch();
  test_search();
  test_searchMatrix();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
