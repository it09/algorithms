// Maths with only addition, as self-checking tests
// Exercises from Cracking the Coding Interview (5th edition), chapter 7: primes, lines, minus, multiply, divide.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <cmath>
#include <vector>

// CHECK(cond) passes check() the result, the condition as text and its line.
#define CHECK(cond) check((cond), #cond, __LINE__)

int checks = 0, failures = 0;

void check(bool ok, const char* expr, int line){
  checks++;
  if(!ok){
    failures++;
    std::cout<<"FAIL line "<<line<<": "<<expr<<std::endl;
  }
}

// ---------- functions being tested ----------

std::vector<bool> seiveEratosphenes(int n){
    std::vector<bool> explored(n);
    for(int i = 0; i<n; ++i)
        explored[i] = i > 1;
    int prime = 2;
    
    while(prime<= sqrt(n)){
        for(int i = prime*2; i < n; i+=prime)
            explored[i] = false;
        
        ++prime;
        while(prime<=sqrt(n) && !explored[prime])
            ++prime;
    }
    return explored;
}
class Line{
public:
    double eps = 0.0001;
    double slope;
    double yintercept;
    Line(double s, double y){
        slope = s;
        yintercept = y;
    }
    bool isIntercept(Line *l){
        return fabs(this->slope - l->slope) > eps || fabs(this->yintercept - l->yintercept) < eps;
    }
};

int neg(int x){
    int d = x < 0? 1 : -1;
    int res = 0;
    while(x != 0){
        res += d;
        x+= d;
    }
    return res;
}
int minus(int a, int b){
    return a + neg(b);
}
int multiply(int a, int b){
    if(a<b) return multiply(b,a);
    int sum = 0;
    for(int i = abs(b); i > 0; --i){
        sum += a;
    }
    if(b<0)
        return neg(sum);
    return sum;
}
int abs(int a){
    if(a<0)
        return neg(a);
    return a;
}
int divide(int a, int b){
    // a / b = c; b * c = a;
    if(b == 0) return -1;
    int res = abs(a);
    int count = 0;
    while(res >= abs(b)){
        res -= abs(b);
        ++count;
    }
    if((a<0 && b < 0) || (a>0 && b>0) )
        return count;
    return neg(count);
}

// ---------- tests ----------

// the numbers below n that the sieve leaves marked
std::vector<int> primes(int n){
    std::vector<bool> isPrime = seiveEratosphenes(n);
    std::vector<int> res;
    for(int i = 0; i < n; ++i)
        if(isPrime[i])
            res.push_back(i);
    return res;
}

void test_seive(){
    CHECK(primes(20) == std::vector<int>({2, 3, 5, 7, 11, 13, 17, 19}));
    CHECK(primes(26).back() == 23);   // 25 is crossed out by 5
    CHECK(primes(3) == std::vector<int>({2}));
    CHECK(primes(2).empty());
}

void test_lines(){
    Line a(0.5, 1), b(1, 3), c(1, 3), d(1, 4);
    CHECK(a.isIntercept(&b));    // different slopes
    CHECK(b.isIntercept(&c));    // the same line
    CHECK(!b.isIntercept(&d));   // parallel
}

void test_neg_minus_abs(){
    CHECK(neg(5) == -5);
    CHECK(neg(-5) == 5);
    CHECK(neg(0) == 0);
    CHECK(minus(5, 8) == -3);
    CHECK(minus(-2, -7) == 5);
    CHECK(abs(-4) == 4 && abs(4) == 4);
}

void test_multiply(){
    CHECK(multiply(3, 4) == 12);
    CHECK(multiply(-3, 4) == -12);
    CHECK(multiply(3, -4) == -12);
    CHECK(multiply(-3, -4) == 12);
    CHECK(multiply(0, 5) == 0);
}

// rounds towards 0, like / does
void test_divide(){
    CHECK(divide(6, 3) == 2);
    CHECK(divide(7, 2) == 3);
    CHECK(divide(7, -2) == -3);
    CHECK(divide(-7, 2) == -3);
    CHECK(divide(-6, -3) == 2);
    CHECK(divide(1, 2) == 0);
    CHECK(divide(0, 5) == 0);
    CHECK(divide(5, 0) == -1);   // its error value
}

int main(){
    test_seive();
    test_lines();
    test_neg_minus_abs();
    test_multiply();
    test_divide();

    std::cout<<checks<<" checks, "<<failures<<" failed"<<std::endl;
    return failures == 0 ? 0 : 1;
}
