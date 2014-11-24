// Bit vectors for large inputs, as self-checking tests
// Cracking the Coding Interview (5th edition), chapter 10: a missing number, and duplicates.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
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

// runs f and returns what it printed instead of printing it
template<class F> string printed(F f){
  stringstream out;
  streambuf* old = cout.rdbuf(out.rdbuf());
  f();
  cout.rdbuf(old);
  return out.str();
}

// ---------- functions being tested ----------

void findOpenNumber(int arr[], int n){
    const int size = n;
    int *bitArr = new int[size/8 + 1]();
    for(int i = 0; i < size; ++i){
        bitArr[arr[i]/8] |= 1 <<(arr[i]%8);
    }
    
    for(int i = 0; i< size/8 + 1; ++i){
        for(int j = 0; j < 8; ++j){
            if((bitArr[i] & (1 << j))== 0){
                cout<< (i * 8 + j)<<endl;
                return;
            }
        }
    }
    return;
}

void findOpenNumber2(int * arr, int n){
    int bitSize = 1048576;//2^20
    int blockNum = 4096; // 2^12
    char* bitField = new char[bitSize/8]();
    int *blocks = new int[blockNum]();
    
    int starting = -1;
    for(int i = 0; i < n; ++i){
        ++blocks[arr[i]/bitSize];
    }
    for(int i = 0; i < blockNum; ++i){
        if(blocks[i]<bitSize){
            starting = i * bitSize;
            break;
        }
    }
    for(int i = 0; i < n; ++i){
        if(arr[i] >= starting && (arr[i] < starting + bitSize)){
            bitField[(arr[i]  - starting) / 8] |= 1 << ((arr[i]-starting)%8);
        }
    }
    for(int i = 0; i < bitSize/8; ++i){
        for(int j = 0; j < 8; ++j){
            if((bitField[i] & (1 << j))==0){
                cout<<i*8 + j + starting<<endl;
                return;
            }
        }
    }
}

class BitSet{
    int* bitset;
public:
    BitSet( int n): bitset(new int[n>>5]()){}
    bool get(int pos){
        int wordNumber = (pos >> 5);
        int bitNumber = (pos & 0x1F);
        return (bitset[wordNumber] & (1 << bitNumber))!= 0;
    }
    void set(int pos){
        int wordNumber = (pos >> 5);
        int bitNumber = (pos & 0x1F);
        bitset[wordNumber] |= (1 << bitNumber);
    }
};
void checkDuplicates(int *arr, int n){
    BitSet* bs = new BitSet(3200);
    for(int i =0; i < n; ++i){
        int num = arr[i];
        int num0 = num - 1;
        if(bs->get(num0)){
            cout<<num<<endl;
        }else{
            bs->set(num0);
        }
    }
}
// ---------- tests ----------

// prints the smallest number from 0 that is not in the array
void test_findOpenNumber(){
  int a[] = {0,1,2,4,5,6,7,8,9};
  CHECK(printed([&]{ findOpenNumber(a, 9); }) == "3\n");
  int b[] = {0,1,2,3,4,5,6,7};
  CHECK(printed([&]{ findOpenNumber(b, 8); }) == "8\n");   // none missing below 8
  int c[] = {3,1,0};
  CHECK(printed([&]{ findOpenNumber(c, 3); }) == "2\n");
}

// 0 to 99 with one number left out
void test_findOpenNumber2(){
  for(int missing : {0, 57, 99}){
    int a[99];
    int k = 0;
    for(int x = 0; x < 100; ++x)
      if(x != missing)
        a[k++] = x;
    CHECK(printed([&]{ findOpenNumber2(a, k); }) == to_string(missing) + "\n");
  }
  // block 0 (0 to 2^20 - 1) is full, so the gap is in block 1: 2^20 itself
  const int full = 1048576;
  int *big = new int[full + 9];
  for(int x = 0; x < full; ++x)
    big[x] = x;
  for(int x = 1; x <= 9; ++x)
    big[full - 1 + x] = full + x;
  CHECK(printed([&]{ findOpenNumber2(big, full + 9); }) == "1048576\n");
  delete[] big;
}

void test_BitSet(){
  BitSet bs(64);
  bs.set(5); bs.set(31); bs.set(32);
  CHECK(bs.get(5) && bs.get(31) && bs.get(32));   // both ends of a word
  CHECK(!bs.get(6) && !bs.get(30) && !bs.get(33));
}

// numbers from 1 to 3200; prints each repeat
void test_checkDuplicates(){
  int a[] = {1,5,2,5,3,1};
  CHECK(printed([&]{ checkDuplicates(a, 6); }) == "5\n1\n");
  int b[] = {3200,3200};
  CHECK(printed([&]{ checkDuplicates(b, 2); }) == "3200\n");   // the largest
  int c[] = {3,2,1};
  CHECK(printed([&]{ checkDuplicates(c, 3); }) == "");
}

int main(){
  test_findOpenNumber();
  test_findOpenNumber2();
  test_BitSet();
  test_checkDuplicates();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
