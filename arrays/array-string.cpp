// Array and string exercises, as self-checking tests
// Unique characters, reverse, permutation, spaces to %20, compression, rotation and more.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <iomanip>
#include <ios>
#include <cmath>
#include <fstream>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <ctime>
#include <sstream>
#include <vector>
#include <cstring>
#include <climits>
#include <unordered_set>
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

// ---------- exercises ----------

namespace v1 {

bool isUnique(const string& s){
    const int n = 256;
    if(s.length() > n)
        return false;
    
    vector<bool> v(n);
    for(auto e: v)
        e = false;
    
    for(unsigned char e: s)
    {
        if(v[e])
            return false;
        v[e] = true;
    }
    return true;
}
bool isUnique2(string str){
    const int N = 256;
    if(str.length() > N)
        return false;
    
    int check = 0;
    
    for(int i = 0; i < str.length(); ++i){
        int x = static_cast<int>(str[i] - 'a');
        if(x < 0 || x > 25)
            return false;
        if(check & (1 << x))
            return false;
        check |= 1<<x;
    }
    return true;
}

void reverse(string& str){
    int size = str.size();
    for(int i = 0; i < size/2; ++i){
        char temp = str[i];
        str[i] = str[size - 1 - i];
        str[size-1-i] = temp;
    }
}

bool permutation(string& s1, string& s2){
    if(s1.length() != s2.length())
        return false;
    int n = 256;
    int* a = new int[n];
    for(int i = 0; i < n; ++i)
        a[i] = 0;
    
    for(int i = 0; i < s1.length(); ++i){
        int x = static_cast<unsigned char>(s1[i]);
        ++a[x];
    }
    for(int i = 0; i < s2.length(); ++i){
        int x = static_cast<unsigned char>(s2[i]);
        if(--a[x]<0){
            delete[] a;
            return false;
        }
    }
    delete[] a;
    return true;
}

} // v1

namespace v2 {

 void reverse(char str[]){
    const int N = strlen(str);
    char rev[N+1];
    rev[N] = '\0';
    for(int i = 0; i < N; i++)
        rev[N-1-i] = str[i];
 
    for(int i = 0; i < N; i++)
        cout<<rev[i];
    cout<<endl;
 }

void replaceSpaces(char s[], int l){
    char space = ' ';
    int count = 0;
    for(int i = 0; i < l; i++){
        if(s[i] == space)
            count ++;
    }
    int size = l +count * 2 + 1;
    char s1[size];
    s1[--size] = '\0';
    
    for(int i = l-1; i >= 0; i--){
        if(s[i] == ' '){
            s1[--size] = '0';
            s1[--size] = '2';
            s1[--size] = '%';
        } else  {
            s1[--size] = s[i];
        }
    }
    cout<<s1<<endl;
}

  
//layer by layer, as in Cracking the Coding Interview
  void rotate(int ** matrix, int n){
  for(int layer = 0; layer < n/2; ++layer){
    int first = layer;
    int last = n - 1 - layer;
    for(int i = first; i < last; ++i){
        int offset = i - first;
  
        int top = matrix[first][i];
        matrix[first][i] = matrix[last - offset][first];
        matrix[last - offset][first] = matrix[last][last - offset];
        matrix[last][last - offset] = matrix[i][last];
        matrix[i][last] = top;
    }
    }
  }
void compressStr2(string s){
    string r;
    char count = 1;
    char x = s[0];
    
    for(int i = 1; i <s.length(); ++i){
        if(x == s[i]){
            ++count;
        } else {
            r+=x;
            x = s[i];
            r+=to_string(count);
            count = 1;
        }
    }
    r+=x;
    r+=to_string(count);
    cout<<r<<endl;
}

} // v2

namespace v3 {

bool isUnique2(const string& s){
    if(s.size() > 26)
        return false;
    int checker = 0;
    for(auto e: s){
        if(e >= 'a' && e <='z'){
            if(checker & 1 << (e - 'a'))
                return false;
            checker |= 1 << (e - 'a');
        } else {
            return false;
        }
    }
    return true;
}
void rotateStr(char* s){
    char* end = s;
    while(*end)
        ++end;
    --end;
    while(s < end){
        char temp = *s;
        *s = *end;
        *end = temp;
        ++s;
        --end;
    }

}
void rotateStr2(char* s){
    char* e = s;
    while(*e)
        ++e;
    --e;
    while(s < e){
        *s = *s ^ *e;
        *e = *s ^ *e;
        *s = *s ^ *e;
        ++s;
        --e;
    }
}
bool permutation(const string& s1, const string& s2){
    if(s1.length() != s2.length())
        return false;
    const int n = 256;
    vector<int> v(n);
   // for(auto& e: v){
   //     e = 0;
   // }
    for(unsigned char e: s1){
        ++v[e];
    }
    for(unsigned char e: s2){
        if(--v[e] < 0)
            return false;
    }
    return true;
}
void replaceSpaces(char s[], int l){
    char space = ' ';
    int count = 0;
    for(int i = 0; i < l; i++){
        if(s[i] == space)
            count ++;
    }
    int size = l +count * 2 + 1;
    char s1[size];
    s1[--size] = '\0';
    
    for(int i = l-1; i >= 0; i--){
        if(s[i] == ' '){
            s1[--size] = '0';
            s1[--size] = '2';
            s1[--size] = '%';
        } else  {
            s1[--size] = s[i];
        }
    }
    cout<<s1<<endl;
}
void compressStr(const string& s){
    if(&s == nullptr) return;
    int count = 1;
    char x = s[0];
    string res;
    for(int i = 1; i < s.length(); ++i){
        if(x != s[i]){
            res +=x;
            res +=to_string(count);
            x = s[i];
            count = 1;
        } else {
            ++count;
        }
    }
    res+=x;
    res+=to_string(count);
    cout<<res<<endl;
}

} // v3

int min_el(vector<int> & v){
    int min = 9999;
    for(int i = 0; i < v.size(); ++i){
        if(min > v[i])
            min = v[i];
        cout<<min<<" "<<v[i]<<endl;
    }
    cout<<min<<endl;

    return min;
}

void printLast10Lines(string fileName){
    const int K = 10;
    ifstream file(fileName);
    string s[K];
    int size = 0;
    
    string line;
    while(getline(file,line)){
        s[size%K] = line;
       // cout<<size%K<<endl;
        ++size;
    }
    int start = size > K ? size-K : 0;
    for(int i = start; i < size; ++i)
      cout<<s[i%K]<<endl;
}

void printLast10Lines2(string fileName){
    const int K = 10;
    ifstream file(fileName);
    string s[100];
    int size = 0;
    
    while(size < 100 && getline(file,s[size])){
        ++size;
    }
    int start = size > K ? size-K : 0;
    int end = size;
    for(int i = start; i < end; ++i)
      cout<<s[i]<<endl;
}

namespace v4 {

void reverse (char * s){
    if(!s) return;
    char * end = s;
    while(*end)
        ++end;
    --end;
    while(s < end){
        char x = *s;
        *s = *end;
        *end = x;
        ++s;
        --end;
    }
}
void reverse2(char *s){
    if(!s) return;
    char* e = s;
    while(*e)
        ++e;
    --e;
    while(s < e){
        *s = *s ^ *e;
        *e = *s ^ *e;
        *s = *s ^ *e;
        ++s;
        --e;
    }
}

bool isPermutation(std::string& s1, std::string& s2){
    if(s1.length() != s2.length()) return false;
    std::vector<int> v(256);
    for(unsigned char s: s1)
        ++v[s];
    for(unsigned char s: s2){
        if(--v[s] < 0)
            return false;
    }
    return true;
}

void replaceSpaces(std::string &s1){
    int l = s1.length();
    int count = 0;
    for(auto s:s1)
        if(s == ' ')
            ++count;
    int l_new = l + 2*count;
    vector<char> v(l_new+1);
    v[l_new]='\0';
    for(int i = l - 1; i>=0; --i){
        if(s1[i] == ' '){
            v[--l_new]='0';
            v[--l_new]='2';
            v[--l_new]='%';
        }
        else
            v[--l_new]=s1[i];
    }
    s1 = v.data();
}

void compressString(std::string& s){
    int l = s.length();
    std::string v;
    char c = s[0];
    int count = 1;
    for(int i = 1; i < l; ++i){
        if(c == s[i])
            ++count;
        else {
            v+=(c);
            v+=to_string(count);
            count = 1;
            c = s[i];
        }
    }
    v+=(c);
    v+=to_string(count);
    for(auto x:v)
        std::cout<<x;
    std::cout<<std::endl;
}

} // v4

void shiftLeft(){
    vector<int> v = {1,2,3,4,5};
    for(int i: v)
        cout<<i<<" ";
    cout<<endl;
    int shift = 1; int n = 5;
    for(int i = 0; i < n; ++i){
        int ind = (i+shift);
        if(ind >=n)
            ind -=n;
        // cout<<i<<" "<<ind<<" "<<v[ind]<<" "<<endl;
        cout<<v[ind]<<" ";
    }
    cout<<endl;
}

bool isUnique(string s){
  bool alphabet[256];
  for(bool &b: alphabet)
    b = false;
  for(unsigned char c: s){
    if(alphabet[c])
      return false;
    else
      alphabet[c] = true;
  }
  return true;
}
bool isUnique2(string s){
  int i = 0;
  for(auto c: s){
    if(c < 'a' || c > 'z')
      return false;
    if(i & (1<< (c-'a')))
      return false;
    i |= (1 << (c-'a'));
  }
  return true;
}

void reverse(string& s){
  for(int i = 0; i < s.size()/2; ++i){
    char temp = s[i];
    s[i] = s[s.size() - i - 1];
    s[s.size() - i - 1] = temp;
  }
}

bool permutation(string &s1, string &s2){
  if(s1.size() != s2.size())
    return false;
  
  int chs [256];
  for(int &e:chs)
    e = 0;
  for(unsigned char c: s1)
    ++chs[c];
  
  for(unsigned char c: s2)
    if(--chs[c] < 0)
      return false;
  
  return true;
}

void reverse(char* s){
 char *e = s;
 while(*e)
   ++e;
 --e;
 //cout<<&s<<" "<<&e<<endl;
 while(s < e){
   *s = *s ^ *e;
   *e = *s ^ *e;
   *s = *s ^ *e;
   ++s;
   --e;
 //  cout<<*s<<" "<<*e<<endl;
 }
}

void reverse2(char *s){
    if(!s) return;
    char* e = s;
    while(*e)
        ++e;
    --e;
    while(s < e){
        *s = *s ^ *e;
        *e = *s ^ *e;
        *s = *s ^ *e;
        ++s;
        --e;
    }
}

pair<int,int> twoMaxNums(vector<int> v){
  sort(v.rbegin(),v.rend());
  int x{},y{};
  for(int i = 0; i < v.size(); i+=2)
    x= x*10 + v[i];
  for(int i = 1; i < v.size(); i+=2)
    y= y*10 + v[i];
  
  return make_pair(x,y);
}

void minLengthArrayWithSum(vector<int> v, int sum){
  int sumLoc {0};
  size_t i = v.size()-1;
  
  while(sumLoc <= sum and i < v.size()){
    sumLoc += v[i];
    --i;
  }
  for(size_t j = v.size() - 1; j > i; --j){
    cout<<v[j]<<" ";
  }
  cout<<endl;
}

void minLengthArrayWithSum2(vector<int> v, int sum){
  int windowSum {0};
  int left {0};
  int start {0};
  int len {INT_MAX};
  for(int right = 0; right < v.size(); ++right){
    windowSum += v[right];
    
    if(windowSum < 0){
      windowSum = 0;
      left = right ;
    }
    while(windowSum > sum and left <= right){
      if(right - left + 1 < len){
        len = right - left + 1;
        start = left;
      }
      windowSum -= v[left];
      left++;
    }
  }
  if(len == INT_MAX)
    len = 0;
  cout<<"min size array: "<<start<<" "<<len<<endl;
  for(int i = start; i < start+len ;++ i)
    cout<<v[i]<<" ";
    cout<<endl;
}

//Subarray with zero sum
bool arrayZeroSum(vector<int> v){
  unordered_set<int> set;
  set.insert(0);
  int sum = 0;
  
  for(int e: v){
    sum += e;
    
    if(set.find(sum) != set.end())
      return true;
    else
      set.insert(sum);
  }
  return false;
}

void rowNotify(vector<vector<int>>& v, const int n, int i){
  for(int j = 0; j < n; ++ j)
    v[i][j] = 0;
}
void colNotify(vector<vector<int>>& v, const int n, int j){
  for(int i = 0; i < n; ++ i)
    v[i][j] = 0;
}
void zeroNotify(vector<vector<int>>& v, const int n){
  vector<bool> rows(n,false);
  vector<bool> cols(n,false);
  for(int i = 0; i < n; ++i)
    for(int j = 0; j < n; ++j)
      if(v[i][j] == 0)
        rows[i] = true, cols[j] = true;
  
  for(int i = 0; i < n; ++ i)
    if(rows[i])
      rowNotify(v,n,i);
  for(int j = 0; j < n; ++ j)
    if(cols[j])
      colNotify(v,n,j);
}
class ShiftedList{
  int size{0}, shift{0};
  vector<int> a{};
public:
  ShiftedList(int size, int shift):size(size), shift(shift){
    a.resize(size);
    for(int i = 0; i < size; ++i)
      a[i] = i+1;
  }
  ShiftedList(){}
  void changeShift(int n){
    shift = (shift + n)%size;
  }
  int index(int i){
    int ind = (i-shift)%size;
    while(ind < 0)
      ind +=size;
    return ind;
  }
  void print(){
  cout<<"Shifted list\n";
    for(int i = 0; i < a.size(); ++i)
      cout<<a[index(i)]<<" ";
    cout<<endl;
  }
};

// ---------- tests ----------

string utf8 = "\xc3\xa9";   // e-acute in UTF-8: bytes above 127 are negative chars

void test_v1(){
  CHECK(v1::isUnique("abc"));
  CHECK(!v1::isUnique("hello"));
  CHECK(v1::isUnique(utf8));
  CHECK(v1::isUnique2("abc"));
  CHECK(!v1::isUnique2("abca"));
  CHECK(!v1::isUnique2("AA"));
  string s = "hello";
  v1::reverse(s);
  CHECK(s == "olleh");
  string a = "abc", b = "cab", c = "abd", d = "ab";
  CHECK(v1::permutation(a, b));
  CHECK(!v1::permutation(a, c));
  CHECK(!v1::permutation(d, a));
  CHECK(v1::permutation(utf8, utf8));
}

void test_v2(){
  char s[] = "hello";
  CHECK(printed([&]{ v2::reverse(s); }) == "olleh\n");
  char s1[] = "a b";
  CHECK(printed([&]{ v2::replaceSpaces(s1, strlen(s1)); }) == "a%20b\n");
  char s2[] = "hi hi hi ";   // as in the old main: the length counts the '\0'
  CHECK(printed([&]{ v2::replaceSpaces(s2, sizeof(s2)); }) == "hi%20hi%20hi%20\n");
  const int n = 3;
  int ** matrix = new int* [n];
  for(int i = 0; i < n; i++){
    matrix[i] = new int[n];
    for(int j = 0; j < n; j++)
      matrix[i][j] = i*n + j + 1;
  }
  v2::rotate(matrix, n);   // a quarter turn clockwise
  CHECK(matrix[0][0] == 7 && matrix[0][1] == 4 && matrix[0][2] == 1);
  CHECK(matrix[1][0] == 8 && matrix[1][1] == 5 && matrix[1][2] == 2);
  CHECK(matrix[2][0] == 9 && matrix[2][1] == 6 && matrix[2][2] == 3);
  for(int i = 0; i < n; i++)
    delete[] matrix[i];
  delete[] matrix;
  CHECK(printed([&]{ v2::compressStr2("aaabcc"); }) == "a3b1c2\n");
}

void test_v3(){
  CHECK(v3::isUnique2("abc"));
  CHECK(!v3::isUnique2("abca"));
  CHECK(!v3::isUnique2("Ab"));
  char s[] = "hello";
  v3::rotateStr(s);
  CHECK(strcmp(s, "olleh") == 0);
  v3::rotateStr2(s);
  CHECK(strcmp(s, "hello") == 0);
  CHECK(v3::permutation("abc", "cab"));
  CHECK(!v3::permutation("abc", "abd"));
  CHECK(v3::permutation(utf8, utf8));
  char s1[] = "a b";
  CHECK(printed([&]{ v3::replaceSpaces(s1, strlen(s1)); }) == "a%20b\n");
  CHECK(printed([&]{ v3::compressStr("aaabcc"); }) == "a3b1c2\n");
}

void test_min_el(){
  vector<int> v = {3, 1, 2};
  int m = 0;
  printed([&]{ m = min_el(v); });
  CHECK(m == 1);
}

// writes lines 1..n to a file, one per line
void writeLines(const string& fileName, int n){
  ofstream file(fileName);
  for(int i = 1; i <= n; ++i)
    file<<i<<"\n";
}

void test_printLast10Lines(){
  const string fileName = "printLast10Lines.tmp";
  writeLines(fileName, 12);
  CHECK(printed([&]{ printLast10Lines(fileName); }) == "3\n4\n5\n6\n7\n8\n9\n10\n11\n12\n");
  CHECK(printed([&]{ printLast10Lines2(fileName); }) == "3\n4\n5\n6\n7\n8\n9\n10\n11\n12\n");
  writeLines(fileName, 3);
  CHECK(printed([&]{ printLast10Lines(fileName); }) == "1\n2\n3\n");
  CHECK(printed([&]{ printLast10Lines2(fileName); }) == "1\n2\n3\n");
  remove(fileName.c_str());
}

void test_v4(){
  char s[] = "hello";
  v4::reverse(s);
  CHECK(strcmp(s, "olleh") == 0);
  v4::reverse2(s);
  CHECK(strcmp(s, "hello") == 0);
  string a = "abc", b = "cab", c = "abd";
  CHECK(v4::isPermutation(a, b));
  CHECK(!v4::isPermutation(a, c));
  string s1 = "a b c";
  v4::replaceSpaces(s1);
  CHECK(s1 == "a%20b%20c");
  string s2 = "aaabcc";
  CHECK(printed([&]{ v4::compressString(s2); }) == "a3b1c2\n");
}

void test_shiftLeft(){
  CHECK(printed([&]{ shiftLeft(); }) == "1 2 3 4 5 \n2 3 4 5 1 \n");
}

void test_unique_reverse_permutation(){
  string s2 = "helol";
  string s1 = "helo";
  CHECK(isUnique(s1));
  CHECK(!isUnique(s2));
  CHECK(isUnique(utf8));
  CHECK(isUnique2(s1));
  CHECK(!isUnique2(s2));
  CHECK(!isUnique2("AA"));
  reverse(s2);
  CHECK(s2 == "loleh");
  CHECK(!permutation(s2,s1));
  string s3 = "oleh";
  CHECK(permutation(s1,s3));
  CHECK(permutation(utf8,utf8));
  char s[] = "helo";
  reverse(s);
  CHECK(strcmp(s, "oleh") == 0);
  reverse2(s);
  CHECK(strcmp(s, "helo") == 0);
}

void test_twoMaxNums(){
  vector<int> v1 = {4,6,2,7,9,8};
  pair<int,int> res = twoMaxNums(v1);
  CHECK(res.first == 974 && res.second == 862);
}

// the fewest numbers with a sum greater than 21: 5 6 7 8 (from the end)
// or 4 5 6 7 (anywhere)
void test_minLengthArrayWithSum(){
  vector<int> v2 = {1,2,3,4,5,6,7,8};
  CHECK(printed([&]{ minLengthArrayWithSum(v2,21); }) == "8 7 6 5 \n");
  CHECK(printed([&]{ minLengthArrayWithSum(v2,100); }) == "\n");
  CHECK(printed([&]{ minLengthArrayWithSum2(v2,21); }) == "min size array: 3 4\n4 5 6 7 \n");
  CHECK(printed([&]{ minLengthArrayWithSum2({5,1,1,1,9},9); }) == "min size array: 3 2\n1 9 \n");
  CHECK(printed([&]{ minLengthArrayWithSum2({1,2,3},100); }) == "min size array: 0 0\n\n");
}

void test_arrayZeroSum(){
  vector<int> v3 = {4, 1, 0, -2, -3, 2};
  CHECK(arrayZeroSum(v3));
  CHECK(arrayZeroSum({3, 4, -7, 1}));
  CHECK(!arrayZeroSum({1, 2, 3}));
}

void test_zeroNotify(){
  vector<vector<int>> v = {{1, 2, 3},
                           {4, 0, 6},
                           {7, 8, 9}};
  zeroNotify(v, 3);
  CHECK(v == vector<vector<int>>({{1, 0, 3},
                                  {0, 0, 0},
                                  {7, 0, 9}}));
}

void test_ShiftedList(){
  ShiftedList l(6,2);
  CHECK(printed([&]{ l.print(); }) == "Shifted list\n5 6 1 2 3 4 \n");
  l.changeShift(1);
  CHECK(printed([&]{ l.print(); }) == "Shifted list\n4 5 6 1 2 3 \n");
}

int main(){
  test_v1();
  test_v2();
  test_v3();
  test_min_el();
  test_printLast10Lines();
  test_v4();
  test_shiftLeft();
  test_unique_reverse_permutation();
  test_twoMaxNums();
  test_minLengthArrayWithSum();
  test_arrayZeroSum();
  test_zeroNotify();
  test_ShiftedList();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
