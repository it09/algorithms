// Brent's method: root finding, as self-checking tests
// Finds t between a and b where f(t) = alpha, faster than plain bisection.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <cmath>

#ifndef SERVERS
#define SERVERS 3
#endif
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

// ---------- function being tested ----------

// true if x lies strictly between p and q (in either order)
bool between(double x, double p, double q){
  return (p < x && x < q) || (q < x && x < p);
}

// Finds t between a and b with f(t,d) = alpha, to within tol.
// f(a,d) - alpha and f(b,d) - alpha must have opposite signs.
// Each step makes a fast guess: a parabola through the last three points,
// or a straight line through the last two. If the guess lands outside the
// interval, or is not shrinking it fast enough, it halves the interval instead.
double brent(double f(double, double*), double a, double b, double tol, double *d, double alpha){
  double fa = f(a,d) - alpha;
  double fb = f(b,d) - alpha;
  if(fa * fb > 0){
    cout<<"brent: no root between "<<a<<" and "<<b<<endl;
    return NAN;
  }
  if(fabs(fa) < fabs(fb)){   // keep b as the best guess so far
    swap(a, b);
    swap(fa, fb);
  }
  double last = a, flast = fa;   // the previous best guess
  double beforeLast = a;         // the one before that
  bool halved = true;            // was the last step a halving?

  for(int iter = 0; iter < 100; iter++){
    if(fb == 0 || fabs(b - a) < tol)
      return b;

    double s;
    if(fa != flast && fb != flast)   // parabola through the three points
      s = a*fb*flast/((fa-fb)*(fa-flast))
        + b*fa*flast/((fb-fa)*(fb-flast))
        + last*fa*fb/((flast-fa)*(flast-fb));
    else                             // straight line through a and b
      s = b - fb*(b - a)/(fb - fa);

    double gap = halved ? fabs(b - last) : fabs(last - beforeLast);
    if(!between(s, (3*a + b)/4, b) || fabs(s - b) >= gap/2 || gap < tol){
      s = (a + b)/2;
      halved = true;
    }
    else
      halved = false;

    double fs = f(s,d) - alpha;
    beforeLast = last;
    last = b;
    flast = fb;
    if(fa * fs < 0){   // the root is between a and s
      b = s;
      fb = fs;
    }
    else{              // the root is between s and b
      a = s;
      fa = fs;
    }
    if(fabs(fa) < fabs(fb)){
      swap(a, b);
      swap(fa, fb);
    }
  }
  cout<<"brent: no convergence after 100 steps"<<endl;
  return b;
}

// ---------- tests ----------

int calls = 0;   // how many times a test function was evaluated

double G(double x, double *){ calls++; return 1 - exp(-3.0*x); }
double cube(double x, double *){ calls++; return x*x*x; }
double falling(double x, double *){ calls++; return exp(-x); }
double line(double x, double *){ calls++; return x; }

void test_exp(){
  double d[SERVERS] = {0.0};
  calls = 0;
  double t = brent(G, 0.0, 30.0, 0.000001, d, 0.9);
  CHECK(fabs(t - log(10.0)/3) < 1e-6);   // 1 - e^(-3t) = 0.9
  CHECK(calls < 25);   // halving alone would need 25 steps to get from 30 to 1e-6
}

void test_cube(){
  double d[SERVERS] = {0.0};
  CHECK(fabs(brent(cube, 0.0, 2.0, 1e-9, d, 2.0) - cbrt(2.0)) < 1e-8);
}

void test_decreasing(){
  double d[SERVERS] = {0.0};
  CHECK(fabs(brent(falling, 0.0, 5.0, 1e-9, d, 0.5) - log(2.0)) < 1e-8);
}

void test_root_at_end(){
  double d[SERVERS] = {0.0};
  CHECK(brent(line, 0.0, 1.0, 1e-9, d, 0.0) == 0.0);
  CHECK(brent(line, 0.0, 1.0, 1e-9, d, 1.0) == 1.0);
}

void test_no_root(){
  double d[SERVERS] = {0.0};
  CHECK(std::isnan(brent(G, 0.0, 0.5, 0.000001, d, 0.9)));   // G only reaches 0.78 by 0.5
}

int main(){
  test_exp();
  test_cube();
  test_decreasing();
  test_root_at_end();
  test_no_root();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
