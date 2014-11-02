// Bit practice
// Rounds a float down without floor(), prints a number in binary and counts its 1 bits 2 ways.
// Input: none. Output: 11 in binary, then its 1-bit count from both functions.
#include <iostream>

using namespace std;



int ifloor(float x){
    if(x >= 0)
        return x;
    else{
        int y = (int)x;
        return (float)y == x? y : y-1;
    }
}

int countBit(unsigned int n){
  int count = 0;
  while(n){
    count += n & 1;
    n>>= 1;
  } 
  return count;
}

int countBitFast(unsigned int n){
  int count = 0; 
  while(n){
    n &= (n-1);
    count++;
  }
  return count;
}

void binary(unsigned int n){
  if(n > 1)
    binary(n >> 1);
  cout<<(n & 1);
}

int main(){
  int j = 11;
  binary(j);
  cout<<"\n";
  cout<<countBit(j)<<" "<<countBitFast(j)<<"\n";
  return 0;
}
