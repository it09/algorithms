// C++11 features, as self-checking tests
// Enums, aggregate assignment, static_assert, lambdas, begin and end, range for, maps of vectors.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iterator>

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

// ---------- C++11 features ----------

enum ParseResult{
    ERROR_OPENING = -1,
    ERROR_WRITING = -2,
    ERROR_CLOSING = -3
};
struct Employee{
    int age;
    int id;
    double wage;
};

//c++11
template<typename T, size_t Size> class Vector{
public:
	Vector(){
		static_assert(Size < 3, "Size is too big");
		T arr[Size];
	}

};
template<typename Iterator> void bar(Iterator begin, Iterator end){
	for_each(begin, end, [](int n){cout << n << endl; });
	auto isOdd = [](int n){return n % 2 == 1; };
	auto pos = find_if(begin, end, isOdd);
	if (pos != end)
		cout << *pos << endl;
}

template <typename C> void foo(C c){
	cout << "from C template" << endl;
	bar(begin(c), end(c));
}

template<typename T, size_t N> void foo(T(&arr)[N]){
	cout << "from T, size_t template" << endl;
	bar(begin(arr), end(arr));
}

// ---------- tests ----------

// an enum's value can be named through the enum, and converts to int
void test_enum(){
	int x4 = ParseResult::ERROR_CLOSING;
	CHECK(x4 == -3);
}

// a struct can be assigned from a braced list
void test_struct(){
	Employee e1;
	e1 = {1,2,4.5};
	CHECK(e1.id == 2);
	CHECK(e1.age == 1 && e1.wage == 4.5);
}

// static_assert is checked when the program is compiled
void test_static_assert(){
	Vector<int, 2> v;   // making a Vector<int, 3> would not compile
	(void)v;
}

// the assignment belongs to the last part only: (x < 3) ? x : (y = 4)
void test_conditional(){
	int x = 1, y = 0;
	(x < 3) ? x : y = 4;
	CHECK(x == 1 && y == 0);
	x = 5;
	(x < 3) ? x : y = 4;
	CHECK(x == 5 && y == 4);

	// with brackets, 4 goes to whichever one the condition picks
	int a = 1, b = 0;
	((a < 3) ? a : b) = 4;
	CHECK(a == 4 && b == 0);
}

void test_range_for_and_map(){
	vector<int> v;
	for (int i = 0; i < 4; ++i)
		v.push_back(i);

	CHECK(printed([&]{
		for (auto x : v)
			cout << x << endl;
	}) == "0\n1\n2\n3\n");

	map<string, vector<int>> m;
	m["one"] = v;
	CHECK(printed([&]{
		for (auto x : m){
			string str = x.first;
			cout << str << endl;

			for (auto y : x.second){
				cout << y << endl;
			}
		}
	}) == "one\n0\n1\n2\n3\n");
}

// foo prints which version was chosen, then bar prints the numbers
// and the first odd one, if there is one
void test_foo(){
	int arr[] = { 20, 40, 60 };
	CHECK(printed([&]{ foo(arr); }) == "from T, size_t template\n20\n40\n60\n");

	vector<int> v1;
	v1.push_back(100);
	v1.push_back(200);
	v1.push_back(300);
	CHECK(printed([&]{ foo(v1); }) == "from C template\n100\n200\n300\n");

	vector<int> v2 = {2, 4, 5, 7};
	CHECK(printed([&]{ bar(v2.begin(), v2.end()); }) == "2\n4\n5\n7\n5\n");
}

int main(){
	test_enum();
	test_struct();
	test_static_assert();
	test_conditional();
	test_range_for_and_map();
	test_foo();

	cout << checks << " checks, " << failures << " failed" << endl;
	return failures == 0 ? 0 : 1;
}
