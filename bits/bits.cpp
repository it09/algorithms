// Bit manipulation, as self-checking tests
// Mostly exercises from Cracking the Coding Interview, chapter 5: get, set and clear bits, and more.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <string>
#include <cmath>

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

// the last line f printed
template<class F> string lastLine(F f){
  string out = printed(f);
  out.pop_back();
  return out.substr(out.rfind('\n') + 1);
}

// ---------- functions being tested ----------

void toDec(string str){
	string res;
	int r = 0;
	int size = str.length() - 1;
	for (int i = 0; i <= size; ++i){
		if (str[i] == '0' || str[i] == '1'){
			int x = static_cast<int>(str[i] - '0');
			r += x * pow(2, size - i);
			cout << x << " " << x *pow(2, i) << " " << r << endl;
		}
		else
			cout << "error" << endl;
	}
	cout << r << endl;
}

void toBinary(unsigned int x){
	string res;
	while (x){
		if (x & 1)
			res.insert(0, "1");
		else
			res.insert(0, "0");
		x = x >> 1;
	}
	cout << res << endl;
}

bool getBit(int num, int i){
    return (num & (1<<i)) != 0;
}

int setBit(int num, int i){
    return num | (1<<i);
}

int clearBit(int num, int i){
    return num & ~(1<<i);
}

//clear from most significant bits to i inclusive
int clearBitsHead(int num, int i){
    return num & ((1<<i) -1);
}

//clear bits from i to 0 positions
int clearBitsTail(int num, int i){
    return num & (~0u << (i+1));
}

int updateBit(int num, int i, int j){
    int mask = ~(1<<i);
    return (num & mask) | (j << i);
}
//1
int updateBits(int n, int m, int i, int j){
    // i = 2, j = 5
    int r = ~0u << (j+1);
    int l = (1<<i) -1;
    int mask = r | l;
    
    m <<= i;
    n &= mask;
    return n | m;
}

//2 binary 0<n<1 ??
string printBinary(double n){
    if(n > 1 || n <= 0)
        return "ERROR";
    
    string s = ".";
    
    while(n > 0){
        if(s.length() >= 32)
            return "ERROR";
        double temp = n*2;
        cout<<temp<<" "<<n<<endl;
        if(temp >= 1){
            s += "1";
            n = temp - 1;
        } else {
            s += "0";
            n = temp;
        }
    }
    
    return s;
}
//5
int bitSwap(int a, int b){
    int count = 0;
    for(unsigned int i = a^b; i != 0; i = i & (i-1))
        count++;
    return count;
}

//6
int swapOddEvenBits(int a){
    return ((a & 0xaaaaaaaa) >> 1) | ((a & 0x55555555)<<1);
}

void printSet1(int num, int arr[], int size){
	for (int i = 0; i < size; ++i){
		if (num & 1)
			cout << arr[i] << " ";
		num = num >> 1;
	}
	cout << endl;
}
void printSet(int num, int* arr, int size){
    cout<<"\t{";
    for(int i = 0; i < size; i++){
        if(num & 1){
            if(num>>1 == 0){
                cout<<arr[i];
                break;
            }  else
                cout<<arr[i]<<", ";
            
        }
        num = num>>1;
    }
    cout<<"}"<<endl;
}

// Prints every subset of {1, 2, 3, 5}. Bit k of i says whether the k-th
// number is in subset i, so i = 0 to 2^4 - 1 gives each subset once.
void powerSet(){
  int arr[] = {1, 2, 3, 5};
  const int size = sizeof(arr)/sizeof(arr[0]);
  cout << "The power set of {";
  for(int k = 0; k < size; k++)
    cout << arr[k] << (k < size - 1 ? ", " : "");
  cout << "} is:\n{\n";
  for(int i = 0; i < (1 << size); i++)
    printSet(i, arr, size);
  cout << "}\n";
}

// ---------- tests ----------

void test_toDec(){
  CHECK(lastLine([]{ toDec("101"); }) == "5");
  CHECK(lastLine([]{ toDec("1101"); }) == "13");
  CHECK(lastLine([]{ toDec("1"); }) == "1");
}

void test_toBinary(){
  CHECK(printed([]{ toBinary(5); }) == "101\n");
  CHECK(printed([]{ toBinary(1); }) == "1\n");
  CHECK(printed([]{ toBinary(-1); }) == string(32, '1') + "\n");
}

void test_single_bits(){
  CHECK(getBit(2, 1));
  CHECK(!getBit(2, 0));
  CHECK(getBit(1, 0));
  CHECK(setBit(0, 3) == 8);
  CHECK(clearBit(15, 0) == 14);
  CHECK(updateBit(0, 2, 1) == 4);
  CHECK(updateBit(7, 1, 0) == 5);
}

void test_clearBits(){
  CHECK(clearBitsHead(0xFF, 4) == 0x0F);   // bits 4 and up cleared
  CHECK(clearBitsTail(0xFF, 3) == 0xF0);   // bits 3 to 0 cleared
  CHECK(clearBitsTail(-1, 0) == -2);
}

// put m into n at bits i to j
void test_updateBits(){
  CHECK(updateBits(0b10000000000, 0b10011, 2, 6) == 0b10001001100);
}

void test_printBinary(){
  string s;
  printed([&]{ s = printBinary(0.5); });
  CHECK(s == ".1");
  printed([&]{ s = printBinary(0.25); });
  CHECK(s == ".01");
  printed([&]{ s = printBinary(0.625); });
  CHECK(s == ".101");
  printed([&]{ s = printBinary(0.1); });   // needs more than 32 characters
  CHECK(s == "ERROR");
  printed([&]{ s = printBinary(1.0); });
  CHECK(s == "ERROR");
  printed([&]{ s = printBinary(0.0); });
  CHECK(s == "ERROR");
}

// how many bits to flip to turn a into b
void test_bitSwap(){
  CHECK(bitSwap(29, 15) == 2);
  CHECK(bitSwap(5, 5) == 0);
  CHECK(bitSwap(-1, 0) == 32);
}

void test_swapOddEvenBits(){
  CHECK(swapOddEvenBits(0b1010) == 0b0101);
  CHECK(swapOddEvenBits(1) == 2);
  CHECK(swapOddEvenBits(0x55555555) == (int)0xAAAAAAAA);
}

void test_printSet(){
  int arr[] = {1, 2, 3, 5};
  CHECK(printed([&]{ printSet1(0b1011, arr, 4); }) == "1 2 5 \n");
  CHECK(printed([&]{ printSet(0b1011, arr, 4); }) == "\t{1, 2, 5}\n");
  CHECK(printed([&]{ printSet(0, arr, 4); }) == "\t{}\n");
}

void test_powerSet(){
  CHECK(printed([]{ powerSet(); }) ==
        "The power set of {1, 2, 3, 5} is:\n{\n"
        "\t{}\n\t{1}\n\t{2}\n\t{1, 2}\n\t{3}\n\t{1, 3}\n\t{2, 3}\n\t{1, 2, 3}\n"
        "\t{5}\n\t{1, 5}\n\t{2, 5}\n\t{1, 2, 5}\n\t{3, 5}\n\t{1, 3, 5}\n\t{2, 3, 5}\n\t{1, 2, 3, 5}\n"
        "}\n");
}

int main(){
  test_toDec();
  test_toBinary();
  test_single_bits();
  test_clearBits();
  test_updateBits();
  test_printBinary();
  test_bitSwap();
  test_swapOddEvenBits();
  test_printSet();
  test_powerSet();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
