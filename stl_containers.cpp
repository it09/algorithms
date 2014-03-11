// STL containers practice, as self-checking tests
// Small tests of list, array, map, queue and vector (median of a vector).
// Needs no input. Prints a line for every failed check, then a summary;
// exits with 0 if all checks pass, 1 otherwise.

#include <iostream>
#include <array>
#include <list>
#include <map>
#include <queue>
#include <string>
#include <vector>
#include <algorithm>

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

// ---------- functions being tested ----------

// Median of the numbers in v (v must not be empty). v is a copy, so
// sorting it does not change the caller's vector.
double median(vector<double> v){
  sort(v.begin(), v.end());
  vector<double>::size_type s = v.size();
  int mid = s/2;
  return s % 2 == 0 ? (v[mid-1]+v[mid])/2 : v[mid];
}

// ---------- tests ----------

void test_list(){
  list<int> first;
  list<int> second(4, 1000);
  list<int> third(second.begin(), second.end());
  list<int> fourth(third);

  CHECK(first.empty());
  CHECK(second.size() == 4 && second.front() == 1000 && second.back() == 1000);
  CHECK(third == second);
  CHECK(fourth == third);

  int myints[] = {4,3,5,6};
  CHECK(sizeof(myints)/sizeof(int) == 4);   // sizeof counts bytes, not elements

  list<int> fifth(myints, myints + sizeof(myints)/sizeof(int));
  CHECK(fifth.size() == 4);
  int i = 0;
  list<int>::iterator it;
  for(it = fifth.begin(); it != fifth.end(); it++)
    CHECK(*it == myints[i++]);
}

void test_array(){
  array<int, 5> arr = {1,2,3,4,5};
  array<int, 5>::iterator it;

  int sum = 0;
  for(it = arr.begin(); it != arr.end(); it++)
    sum += *it;
  CHECK(arr.size() == 5);
  CHECK(sum == 15);
}

/*
*A map stores key-value pairs sorted by key, and each key appears only once
*operator[] finds a key, adding it with a default value if it is missing
*Implementations usually use a balanced binary search tree
*/
void test_map(){
  map<char, int> mymap;
  map<char, int> mymap1;
  map<char, int>::iterator it;

  mymap['a'] = 10;
  mymap['b'] = 20;
  mymap['c'] = 30;

  mymap1['z'] = 100;
  mymap1['x'] = 200;
  mymap1['c'] = 300;

  CHECK(mymap.size() == 3);

  it = mymap.find('b');
  mymap.erase(it);
  mymap.erase(mymap.find('c'));
  CHECK(mymap.size() == 1 && mymap.begin()->first == 'a');

  mymap.swap(mymap1);
  CHECK(mymap.size() == 3 && mymap1.size() == 1);

  string order;
  while(!mymap.empty()){
    order += mymap.begin()->first;
    mymap.erase(mymap.begin());
  }
  CHECK(order == "cxz");   // added as z, x, c but kept sorted by key
  CHECK(mymap.count('c') == 0);

  it = mymap1.begin();
  CHECK(it->first == 'a' && it->second == 10);
  mymap1.clear();
  CHECK(mymap1.empty());
}

void test_queue(){
  queue<int> q;
  int sum = 0;
  for(int i = 0; i < 10; i++)
    q.push(i);
  CHECK(q.size() == 10);
  CHECK(q.front() == 0 && q.back() == 9);   // first in, first out
  while(!q.empty()){
    sum += q.front();
    q.pop();
  }
  CHECK(sum == 45);
}

void test_median(){
  double x=9;
  vector<double> v;
  CHECK(v.size() == 0);

  v.push_back(x);
  x = 0;
  v.push_back(x);
  x = 4;
  v.push_back(x);
  CHECK(v.size() == 3);
  CHECK(median(v) == 4);     // 0 4 9: the middle one

  v.push_back(10);
  CHECK(median(v) == 6.5);   // 0 4 9 10: halfway between 4 and 9
}

int main(){
  test_list();
  test_array();
  test_map();
  test_queue();
  test_median();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
