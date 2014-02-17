// C++ basics practice, as self-checking tests
// Small tests of C strings, pointers, stream formatting, number limits and
// selection sort. Needs no input. Prints a line for every failed check, then
// a summary; exits with 0 if all checks pass, 1 otherwise.

#include <iostream>
#include <ios>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <sstream>
#include <string>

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

int lowerCase(char &c){
  return (c >= 'a' && c <= 'z');
}

void changetoUpperCase(char &c){
  c += 'A'-'a';
}

void changetoUpperCase(char * c){
  while(*c != '\0'){
    if(lowerCase(*c))
      changetoUpperCase(*c);
    c++;
  }
}

int min_from(int array[], int position, int length){
  int min_index = position;
  for(int i = position + 1; i < length; i++)
    if(array[i] < array[min_index])
      min_index = i;

  return min_index;
}

void swap(int& a, int& b){
  int temp = a;
  a = b;
  b = temp;
}

void selection_sort(int array[], int length){
  for(int i = 0; i < length; i++)
    swap(array[i], array[min_from(array,i,length)]);
}

// ---------- tests ----------

void test_char_array(){
  char str[] = "hello";
  char str1[] = "world";
  str[0] = str1[0];
  CHECK(strcmp(str, "wello") == 0);
}

void test_upper_case(){
  char str[] = "Hello, world 123!";
  changetoUpperCase(str);
  CHECK(strcmp(str, "HELLO, WORLD 123!") == 0);
}

void test_pointers(){
  int * ptrA, *ptrB;
  int a = 5, b = 6;
  ptrA = &a;
  CHECK(*ptrA == 5);
  ptrB=ptrA;
  CHECK(*ptrA == 5 && *ptrB == 5);
  ptrB=&b;
  CHECK(*ptrA == 5 && *ptrB == 6);

  int *ptrC = new int;
  *ptrC = 4;
  int * ptrD = ptrC;
  CHECK(*ptrC == 4 && *ptrD == 4);
  ptrD = new int;
  *ptrD = 7;
  CHECK(*ptrC == 4 && *ptrD == 7);
  delete ptrC;
  delete ptrD;
}

void test_cstrings(){
  char str1[50] = "hi there", str2[50] = "abc";
  char str3[6];
  strcpy(str3, "abcde");
  CHECK(strlen(str3) == 5);
  CHECK(strcmp(str1, str2) > 0);   // only the sign of strcmp is fixed
  strcpy(str2, str1);
  CHECK(strcmp(str1, str2) == 0);
  strcat(str1,str2);
  CHECK(strcmp(str1, "hi therehi there") == 0);
  CHECK(strlen(str1) == 16);
}

void test_formatting(){
  ostringstream out;
  float f = 5.325e+2;
  out<<f;
  CHECK(out.str() == "532.5");

  out.str("");
  out.setf(ios::fixed);
  out.precision(3);
  int i1=10, i2=3;
  out<<sqrt(i1/i2)<<" "<<i1/i2;
  CHECK(out.str() == "1.732 3");   // i1/i2 is integer division: 3, not 3.333

  out.str("");
  out<<setiosflags(ios::left);
  out.width(20);
  out<<"number"<<"square root\n\n";
  for(int i = 1; i <= 3; i++){
    out.width(20);
    out<<i<<sqrt(i)<<"\n";
  }
  CHECK(out.str() ==
        "number              square root\n"
        "\n"
        "1                   1.000\n"
        "2                   1.414\n"
        "3                   1.732\n");
}

void test_limits(){
  CHECK(numeric_limits<int>::max() == 2147483647);   // int is 32 bits here
  CHECK(numeric_limits<int>::min() == -2147483647 - 1);
}

void test_atof(){
  CHECK(atof("2.5") == 2.5);
  CHECK(atof("abc") == 0);   // no number at the start: atof gives 0
}

void test_sort(){
  int numbers[10] = {3, 1, 7, 10, 6, 4, 5, 6, 7, 6};
  int sorted[10] = {1, 3, 4, 5, 6, 6, 6, 7, 7, 10};
  selection_sort(numbers, 10);
  for(int i = 0; i < 10; i++)
    CHECK(numbers[i] == sorted[i]);

  srand(999);   // fixed seed: the same numbers every run
  int *array = new int[10];
  for(int i = 0; i < 10; i++)
    array[i] = rand()%11;
  selection_sort(array, 10);
  for(int i = 1; i < 10; i++)
    CHECK(array[i-1] <= array[i]);
  delete[] array;
}

int main(){
  test_char_array();
  test_upper_case();
  test_pointers();
  test_cstrings();
  test_formatting();
  test_limits();
  test_atof();
  test_sort();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
