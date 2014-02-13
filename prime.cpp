// Prime numbers below N, as self-checking tests
// Two sieves that find the primes below N (100): Eratosthenes and Atkin.
// Needs no input. Prints a line for every failed check, then a summary;
// exits with 0 if all checks pass, 1 otherwise.

#include <iostream>
#include <cmath>

#define  N 100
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

/*
Sieve of Erathosthenes for primes
enumerate prime multiples by counting to n in increments of p, and mark them in the list
*/
bool* erathosthenes(bool* arr){
  int p;
  for(int i = 2; i < N; i++){
    if(arr[i] == true) {
      p = i;
      for(int j = p+p; j < N; j+=p){
        arr[j] = false;
      }
    }
  }
  return arr;
}

bool* atkin(bool* is_prime){

  int x2, y2;   // i*i and j*j, built up by adding odd numbers
  int n;
  int sqrLim = (int)sqrt((long double) N);
  for(int i = 0; i <= N; i++)
    is_prime[i] = false;
  is_prime[2] = true;
  is_prime[3] = true;

  x2 = 0;
  for(int i = 1; i <= sqrLim; i++){
    x2 += 2*i -1;
    y2 = 0;
    for(int j = 1; j <= sqrLim; j++){
      y2 += 2*j -1;
      n = 4 * x2 + y2;
      if((n <= N) && (n % 12 == 1 || n % 12 == 5))
        is_prime[n] = !is_prime[n];

      // n = 3 * x2 + y2;
      n -= x2;//optimisation
      if((n <= N) && (n % 12 == 7))
        is_prime[n] = !is_prime[n];

      // n = 3 * x2 - y2;
      n  -= 2* y2;//optimisation
      if((i > j) && (n <= N) && (n % 12 == 11))
        is_prime[n] = !is_prime[n];
    }
  }

  for( int i = 5; i <= sqrLim; i++){
    if(is_prime[i]){
      n = i * i;
      for(int j = n; j < N; j+= n)
        is_prime[j] = false;
    }
  }
  return is_prime;
}

// ---------- tests ----------

// The 25 primes below 100 (the tests assume N is 100).
int primes[25] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47,
                  53, 59, 61, 67, 71, 73, 79, 83, 89, 97};

// True if arr marks exactly the numbers in primes[] as prime, from 2 to N-1.
bool matches_primes(bool* arr){
  int count = 0;
  for(int i = 2; i < N; i++){
    if(arr[i] != (count < 25 && primes[count] == i))
      return false;
    if(arr[i])
      count++;
  }
  return count == 25;
}

void test_erathosthenes(){
  bool *arr = new bool[N+1];
  for(int i = 0; i < N; i++){
    arr[i] = true; //all marked as prime
  }
  arr = erathosthenes(arr);
  CHECK(matches_primes(arr));
  CHECK(!arr[25] && !arr[49] && !arr[91]);   // 5*5, 7*7, 7*13
  delete[] arr;
}

void test_atkin(){
  bool *arr = new bool[N+1];
  arr = atkin(arr);
  CHECK(matches_primes(arr));
  CHECK(!arr[25] && !arr[49] && !arr[91]);   // squares of primes are the tricky case
  delete[] arr;
}

int main(){
  test_erathosthenes();
  test_atkin();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
