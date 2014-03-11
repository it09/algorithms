#include <iostream>
#include <cmath>
#include <cstdio>

using namespace std;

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

int main()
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
