// Effective C++, chapter 1: exercises
// Practice of the chapter's examples (Scott Meyers, Effective C++): #define
// versus const and inline templates, the enum hack, const pointers and
// iterators, const and non-const operator[], and mutable members.
// Input: none. Output: printed results of each example.

#include<iostream>
#include<vector>
#include<string>

#define PI 3.14159
#define MAX(a,b) (a > b ? a : b)
using namespace std;

class Investment{
public:
  const char* s;

  Investment ();
  Investment(string s){
    text = s;
  }

  Investment& fs(){
    static Investment s;
    return s;
  }

  int d2(){
    return 0;
  }
  
  const  char& operator[] (size_t pos) const{//??
    return text[pos];
  }

  char& operator[](size_t pos){
    return const_cast<char&>(static_cast<const Investment&>(*this)[pos]);
  }

  //  const Investment operator * (const Investment& l, const Investment& r){
  //  const Investment i = l * r; return i;}
private:

  static const int y = 4;
  enum{ num = 3};
  int array[num];
  string text;
};

Investment::Investment(): s("hi"), text("hello"){}
template <typename T> inline const T& fmax(const T& a, const T& b){
  return (a > b ? a : b);}

class Book{
public:
  Book(char* c){
    pText = c;
    lengthIsValid = false;
  }

  //  Book(int);

  char& operator[](size_t pos) const{
    return pText[pos];
  }
  int num();
  size_t length() const;
private:
  char* pText;
  mutable size_t textLength;
  mutable bool lengthIsValid;
};

int Book::num(){
  // int i = fs().d2();
  return 0;
}
//Book::Book(int i){
//  Investment k;
  //  i  = k.fs().d2();}

size_t Book::length() const{
  if(!lengthIsValid){
    textLength = char_traits<char>::length(pText);//new version of strlen
    lengthIsValid = true;
  }
  return textLength;
}

int main(){
  int a = 5, b = 0;
  cout<<MAX(++a,b+1)<<endl;
  cout<<a<<" "<<b<<endl;
  int c = (int) fmax(a,b);
  cout<<fmax(++a,b+10)<<endl;
  cout<<a<<" "<<b<<endl;
  const double Pi = 3.14159;
  cout<<Pi<<" "<<PI<<endl;

  char g[] = "Hello";
  char* p1 = g;
  const char* p2 = g; // const data
  char const * p22 = g; //const data
  char* const p3 = g; //const ptr
  const char* const p4 = g; //const data const ptr
  static const double x = 9.0;
  const string p5("hi");  
  cout<<p4<<" "<<p5<<endl;

  vector<int> v1;
  vector<int> v2;
  v1.push_back(3);
  vector<int>::iterator i1 = v1.begin(); //~ T* const ptr = const ptr
  vector<int>::const_iterator i2 = v1.begin(); //~ const T * ptr = const 
  *i1 = 10;
  cout<<*i1<<endl;
  ++i2;
  Investment k ("hello");
  cout<<k[0]<<endl;
  const Investment k1("jeje");
  cout<<k1[0]<<endl;
  k[0] = 'k'; 
  //  k1[0] = 'k'; //cant change


  const Book b1(p1);
  char * p = &b1[0];
  *p = 'j';
  return 0;
}
