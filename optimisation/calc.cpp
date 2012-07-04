// Parallel servers: start delays that minimise the spread of finish times
// Finds the median gap between first and last finish, minimised with Nelder-Mead.
// Input: none. Output: checks, tables of G, a grid search, then the best delays found.

#include <iostream>
#include <iomanip>
#include <cmath>
#include <cassert>

#define UPPER 1000.0
#define PARETO_MIN 3.5
#define NELDER_MEAD
#define FORCE_ZERO
#define SERVERS 3
//#define DEBUG

using namespace std;

#ifdef NELDER_MEAD
#include "asa047.cpp"
#endif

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

// ---------- distributions ----------

double f0(double, double);
double f1(double, double);
double f2(double, double);
double f3(double, double);
double f4(double, double);
double f5(double, double);
double f6(double, double);
double f7(double, double);
double f8(double, double);
double f9(double, double);
double f10(double, double);
double f11(double, double);
double f12(double, double);
double f13(double, double);
double f14(double, double);
double f15(double, double);
double f16(double, double);
double f17(double, double);
double f18(double, double);
double f19(double, double);
double F0(double, double);
double F1(double, double);
double F2(double, double);
double F3(double, double);
double F4(double, double);
double F5(double, double);
double F6(double, double);
double F7(double, double);
double F8(double, double);
double F9(double, double);
double F10(double, double);
double F11(double, double);
double F12(double, double);
double F13(double, double);
double F14(double, double);
double F15(double, double);
double F16(double, double);
double F17(double, double);
double F18(double, double);
double F19(double, double);
typedef double (*funarray)(double, double);
funarray pdfArray[]={f0,f1,f2,f3,f4,f5,f6,f7,f8,f9,f10,f11,f12,f13,f14,f15,f16,f17,f18,f19};
funarray cdfArray[]={F0,F1,F2,F3,F4,F5,F6,F7,F8,F9,F10,F11,F12,F13,F14,F15,F16,F17,F18,F19};

int Sign(double x) {
  return (x < 0) ? -1 : 1;
}

double ApproxDiracDelta(double a, double x, double c) {
  return exp(-(x-a)*(x-a)/(c*c))/(c*sqrt(M_PI));
}

double detPDF(double a, double x) {
  return (x < 0) ? 0 : ApproxDiracDelta(a,x,0.1);
}

double detCDF(double a, double x) {
  return (x >= a) ? 1.0 : 0.0;
}

double uniformPDF(double a, double b, double x) {
  assert(a > 0);
  assert(b > a);
  return (x < a || x > b) ? 0 : 1.0/(b-a);
}

double uniformCDF(double a, double b, double x) {
  assert(a > 0);
  assert(b > a);
  if (x < a) return 0;
  if (x > b) return 1;
  return (x-a)/(b-a);
}

double fact(int n) {
  double ans = 1.0;
  for (int k=2; k<=n; k++)
    ans *= double(k);
  return ans;
}

double erlangPDF(int k,double lambda, double x) {
  double ans = exp(double(k)*log(lambda)+double(k-1)*log(x)-lambda*x)/fact(k-1);
  
  if (ans < 1e-16)
    ans = 0;
  if (isnan(ans))
    cout << "WARNING NAN" << endl;

  return ans;
}

double paretoCDF(double alpha, double x) {
  if (x < PARETO_MIN)
    return 0;
  return 1.0-pow(PARETO_MIN/x, alpha);
}

double paretoPDF(double alpha, double x) {
  if (x < PARETO_MIN)
    return 0;
  return alpha*pow(PARETO_MIN,alpha)/pow(x,alpha+1.0);
}

double erlangCDF(int k, double lambda, double x) {
  double sum = 0.0;
  if (x < 1e-06)
    return 0;
  for (int n=0; n<k;n++)
    sum += exp(-lambda*x+n*log(lambda*x))/fact(n);
  if (isnan(sum))
    cout << "WARNING NAN" << endl;
  return 1.0 - sum;
}

double expPDF(double a, double x) {
  return (x < 0) ? 0 : a*exp(-a*x);
}

double expCDF(double a, double x) {
  return (x < 0) ? 0 : 1.0-exp(-a*x);
}

double f0(double x, double d) {
  return (x < d) ? 0 : paretoPDF(3.0,x-d);//expPDF(1.5,x-d);
}

double F0(double x, double d) {
  return (x < d) ? 0 : paretoCDF(3.0,x-d);//expCDF(1.5,x-d);
}

double f1(double x, double d) {
  //  return (x < d) ? 0 : expPDF(0.5,x-d);
  return (x < d) ? 0 : erlangPDF(2,1.0,x-d);//expPDF(2.0,x-d);
}

double F1(double x, double d) {
  //  return (x < d) ? 0 : expCDF(0.5,x-d);
  return (x < d) ? 0 : erlangCDF(2,1.0,x-d);//expCDF(2.0,x-d);
}

double f2(double x, double d) {
  return (x < d) ? 0 : detPDF(5.0, x-d);//expPDF(2.5,x-d);
}

double F2(double x, double d) {
  return (x < d) ? 0 : detCDF(5.0, x-d);//expCDF(2.5,x-d);
}

double f3(double x, double d){
  return (x < d) ? 0 : expPDF(1.0,x-d);
}

double F3(double x, double d){
  return (x < d) ? 0 : expCDF(1.0,x-d);
}

double f4(double x, double d){
  return (x < d) ? 0 : erlangPDF(4,0.75,x-d);//detPDF(3,x-d);
}

double F4(double x, double d){
  return (x < d) ? 0 : erlangCDF(4,0.75,x-d);//detCDF(3,x-d);
}

double f5(double x, double d){
  return (x < d) ? 0 : uniformPDF(4.0,5.0,x-d);//detPDF(5, x-d);
}

double F5(double x, double d){
  return (x < d) ? 0 : uniformCDF(4.0,5.0,x-d);//detCDF(5, x-d);
}

double f6(double x, double d){
  return (x < d) ? 0 : expPDF(1.1, x-d);
}

double F6(double x, double d){
  return (x < d) ? 0 : expCDF(1.1, x-d);
}

double f7(double x, double d){
  return (x < d) ? 0 : detPDF(3.0, x-d);//uniformPDF(2.0, 3.0, x-d);//detPDF(3, x-d);
}

double F7(double x, double d){
  return (x < d) ? 0 : detCDF(3.0, x-d);//uniformCDF(2.0, 3.0, x-d);//detCDF(3, x-d);
}

double f8(double x, double d){
  return (x < d) ? 0 : paretoPDF(3.0,x-d);
}

double F8(double x, double d){
  return (x < d) ? 0 : paretoCDF(3.0,x-d);
}

double f9(double x, double d){
  return (x < d) ? 0 : expPDF(3.0,x-d);//detPDF(1, x-d);
}

double F9(double x, double d){
  return (x < d) ? 0 : expCDF(3.0,x-d);//detCDF(1, x-d);
}

double f10(double x, double d){
  return (x < d) ? 0 : expPDF(4.0,x-d);
}

double F10(double x, double d){
  return (x < d) ? 0 : expCDF(4.0,x-d);
}

double f11(double x, double d){
  return (x < d) ? 0 : expPDF(2.0,x-d);
}

double F11(double x, double d){
  return (x < d) ? 0 : expCDF(2.0,x-d);
}

double f12(double x, double d){
  return (x < d) ? 0 : detPDF(2.0,x-d);
}

double F12(double x, double d){
  return (x < d) ? 0 : detCDF(2.0,x-d);
}

double f13(double x, double d){
  return (x < d) ? 0 : paretoPDF(2.0,x-d);
}

double F13(double x, double d){
  return (x < d) ? 0 : paretoCDF(2.0,x-d);
}

double f14(double x, double d){
  return (x < d) ? 0 : expPDF(1.0,x-d);
}

double F14(double x, double d){
  return (x < d) ? 0 : expCDF(1.0,x-d);
}

double f15(double x, double d){
  return (x < d) ? 0 : uniformPDF(2.0, 3.0,x-d);
}

double F15(double x, double d){
  return (x < d) ? 0 : uniformCDF(2.0, 3.0,x-d);
}

double f16(double x, double d){
  return (x < d) ? 0 : erlangPDF(2,2.0,x-d);
}

double F16(double x, double d){
  return (x < d) ? 0 : erlangCDF(2,2.0,x-d);
}

double f17(double x, double d){
  return (x < d) ? 0 : paretoPDF(1.0,x-d);
}

double F17(double x, double d){
  return (x < d) ? 0 : paretoCDF(1.0,x-d);
}

double f18(double x, double d){
  return (x < d) ? 0 : expPDF(2.5,x-d);
}

double F18(double x, double d){
  return (x < d) ? 0 : expCDF(2.5,x-d);
}

double f19(double x, double d){
  return (x < d) ? 0 : detPDF(3.5,x-d);
}

double F19(double x, double d){
  return (x < d) ? 0 : detCDF(3.5,x-d);
}


double F2wrap(double t, double, double, double) {
  return F2(t, 0);
}


// ---------- range of finish times ----------

//memoisation: remembers F(t,d) for every t and vector d already seen
//(the table does not store which F it was, so use it for one F only)
#define TABLE_SIZE 10000
double lookUp(double F(double, double*), double t, double *d){
  const int n = 2 + SERVERS;
  static double table[TABLE_SIZE][n];
  static int tail;//number of entries in the table
  short int count = 0;
  for(int i =0; i < tail; i++){//search only belong entries
    if(table[i][0] == t){ //if t is in the table then

      for(int j = 1; j < n - 1; j++){ //check if vectod d is in the table
	if(table[i][j] == d[j-1]) count++;
	//	else count = 0;
	if(count == n-2){ //if t and vector d is in the system then return value of F_range
#ifdef DEBUG
	  cout<<tail<<endl;
	  cout<<"Found! # "<<i<<endl;
	  cout<<"d0: "<<d[0]<<" = "<<table[i][1]<<" d1: "<<d[1]<<" = "<<table[i][2]<<" F = "<<table[i][n-1]<<endl;
#endif
	  return table[i][n-1];
	}
      }
    }
    count = 0;
  }
  if(tail == TABLE_SIZE) //table full: work it out without storing it
    return F(t,d);
  //if not in the table, add a new entry
#ifdef DEBUG
  cout<<"adding new entry, # "<<tail<<" t = "<<t<<" d0 = "<<d[0]<<" d1 = "<<d[1]<<endl;
#endif
  table[tail][0] = t;
  for(int i = 1; i < n-1; i++)
    table[tail][i] = d[i-1];

  table[tail][n-1] = F(t,d);
  tail++;//increment number of entries
  return table[tail-1][n-1];
}

double Bisection(double F(double, double*), double a, double b, int max_iterations, double *d, double q) {
  double fa, fb, fc;
  fa = lookUp(F,a,d);
  if(fa >= q - 1e-06)
    return a;

#ifdef DEBUG
  cout << "(Bisection) a = " << a << " b = " << b << " q = " << q << endl;
#endif

  double c = (a+b)/2.0;
  double oldc = a;
  int k;
  for (k=0; k<max_iterations && fabs(c-oldc) > 1e-08; k++) {

    fb = lookUp(F,b,d); fc = lookUp(F,c,d);
#ifdef DEBUG
    cout << "F(a) = " << lookUp(F,a,d) << " F(c) = " << fc << endl;
    cout << "F(a) = " << Sign(lookUp(F,a,d)-q) << " F(c) = " << Sign(fc-q) << endl;
#endif
    if(Sign(fb-q) == Sign(fc-q))
      b = c;
    else
      a = c;

    oldc = c;
    c = (a+b)/2.0;
  }

#ifdef DEBUG
  cout << "k = " << k << " d0 = " << d[0] << " d1 = " << d[1] << " c = " << c << endl;
#endif
  return c;
}

// numerically integrate F[x] between a and b using trapezium rule
double NIntegrate(int i, double F(int, double, double, double*), double a, double b, int n, double *d, double t=0) {
  double h = (b-a)/double(n);

#ifdef DEBUG
  cout << "a = " << a << endl;
  cout << "b = " << b << endl;
#endif

  if (fabs(a-b)<1e-08) {
    cout << "warning: early abort" << endl;
    return 0.0;
  }

  double x = a;
  double sum = F(i,a,t,d);
  for (int k=1; k<n; k++) {
    x += h;
    sum += 2.0*F(i,x,t,d);
  }
  sum += F(i,b,t,d);

  return sum*h*0.5;
}

// the same with n steps of (b-a)/n, for functions of x and d only
double NIntegrate1(double F(double, double *), double a, double b, int n, double *d) {

  double sum = 0.0;
  double step = (b-a)/double(n);
  for(int k = 1; k < n; k++)
    sum += F(a + k*step,d);
  return (sum + (F(a,d) + F(b,d))/2.0)*step;
}

// the 3-server version written out: server 1 finishes first, at x
double GPart1(double x, double t, double *d) {
#ifdef DEBUG
  cout << "f1("<< x << "," << d[0] << ") = " << f1(x,d[0]) << endl;
  cout << "F2(" << x << "," << d[1] << ") = " << F2(x,d[1]) << endl;
#endif
  return f1(x,d[0])*(F3(x+t,d[2])-F3(x,d[2]))*(F2(x+t,d[1])-F2(x,d[1]));
}

double GPart2(double x, double t, double *d) {
  return f2(x,d[1])*(F1(x+t,d[0])-F1(x,d[0]))*(F3(x+t,d[2])-F3(x,d[2]));
}

double GPart3(double x, double t, double *d) {
  return f3(x,d[2])*(F1(x+t,d[0])-F1(x,d[0]))*(F2(x+t,d[1])-F2(x,d[1]));
}

//distribution of the range
double GPart(int n, double x, double t, double *d){
  double product = 1.0;
  for(int j = 0; j < SERVERS; j++){
    if(j!=n){
      product *= cdfArray[j](x+t,d[j]) - cdfArray[j](x,d[j]);
    }
  }
  return pdfArray[n](x,d[n])*product;
}

double G(double t, double *d) {
  double sum = 0;

  for(int i = 0; i < SERVERS; i++){
    double part = NIntegrate(i, GPart, d[i], UPPER, 10000, d, t);
#ifdef DEBUG
    cout << "part" << i+1 << " = " << part << endl;
#endif
    sum += part;
  }

  if (sum > 1.1)
    cout << "# WARNING: sum = " << sum << endl;
  if (sum > 1.0)
    sum = 1.0;
#ifdef DEBUG
  cout << "sum = " << sum << endl;
#endif
  return sum;
}

// 1 - P(every server has finished by x); its integral is the mean finish
// time of the last server
double F(double x, double *d){
   double prod = 1.0;
     for(int i = 0; i < SERVERS; i++)
       prod *= cdfArray[i](x,d[i]);

           return 1.0 - prod; //E(X)
 }

double FVar(double x, double *d){
     return F(x,d)*x; //Var
 }

double var(double *d){
  double mu = NIntegrate1(F, 0.0, UPPER, 1000000, d);
  mu *=mu; //E[x]^2;

  return 2.0*NIntegrate1(FVar, 0.0, UPPER, 1000000, d) - mu;
}

// ---------- delays to try ----------

double d0[SERVERS] = {0.0};
#if SERVERS == 3
double d50[SERVERS] = {0.79335, 3.47083, 0.0};//50% 3 servers
double d90[SERVERS] = {0.0, 2.68176, 1.45705};//90% 3 servers
double dOther[SERVERS] = {0.300393, 3.19377, 0.0};
#elif SERVERS == 10
double d90[SERVERS] = {0.135733, 2.75803, 0.0763315, 3.54773, 0, 0.288683, 3.66078, 1.26879, 0.185146, 4.1322};//90 % 10 servers
double d50[SERVERS] = {0.481103, 2.91002, 0.157686, 4.93304, 0, 1.86297, 4.01549, 1.16538, 0.733763, 4.06137};//50 % 10 servers
double dOther[SERVERS] = {0.0};
#else
double d50[SERVERS] = {0.0}, d90[SERVERS] = {0.0}, dOther[SERVERS] = {0.0};
#endif

#ifdef NELDER_MEAD

double func(double *x) {
  double d[SERVERS];
  for(int i = 0; i < SERVERS; i++)
    d[i] = x[i];
  for(int i = 0; i < SERVERS; i++){
    if(d[i] < 0)
      return 100.0;
  }

  int min_index = 0;
#ifdef FORCE_ZERO
  for (int n=1; n<SERVERS; n++)
    if (d[n] < d[min_index])
      min_index = n;
  for (int n=0; n<SERVERS; n++)
    if (n != min_index)
      d[n] -= d[min_index];
  d[min_index] = 0;
#endif

   double answer = Bisection(G, 0, 50, 100, d, 0.5);
  cout<<"evaluating ";
  for(int i = 0; i < SERVERS; i++)
    cout<<" d["<<i<<"]="<<d[i];
  cout<<" c="<<answer<<endl;
  return answer;
}

void nelder_mead() {
  int i;
  int icount;
  int ifault;
  int kcount;
  int konvge;
  int n;
  int numres;
  double reqmin;
  double *start;
  double *step;
  double *xmin;
  double ynewlo;

  n = SERVERS;

  start = new double[n];
  step = new double[n];
  xmin = new double[n];

  cout << "\n";
  cout << "NELDER_MEAD\n";
  cout << "  Apply NELMIN to BISECTION function.\n";

  for (int i=0;i<n;i++)
    start[i] = 0;

  reqmin = 1.0E-08;

  for (int i=0;i<n;i++)
    step[i] = 1.0;

  konvge = 10;
  kcount = 500;

  cout << "\n";
  cout << "  Starting point X:\n";
  cout << "\n";
  for ( i = 0; i < n; i++ )
  {
    cout << "  " << setw(14) << start[i] << "\n";
  }

  ynewlo = func ( start );

  cout << "\n";
  cout << "  F(X) = " << ynewlo << "\n";

  nelmin ( func, n, start, xmin, &ynewlo, reqmin, step,
    konvge, kcount, &icount, &numres, &ifault );

  cout << "\n";
  cout << "  Return code IFAULT = " << ifault << "\n";
  cout << "\n";
  cout << "  Estimate of minimizing value X*:\n";
  cout << "\n";
  for ( i = 0; i < n; i++ )
  {
    cout << "  " << setw(14) << xmin[i] << "\n";
  }

  cout << "\n";
  cout << "  F(X*) = " << ynewlo << "\n";

  cout << "\n";
  cout << "  Number of iterations = " << icount << "\n";
  cout << "  Number of restarts =   " << numres << "\n";

  delete [] start;
  delete [] step;
  delete [] xmin;

  return;
 }
#endif

// ---------- tests ----------

double pdfPart(int i, double x, double, double *d){
  return pdfArray[i](x,d[i]);
}

// every density integrates to about 1 (f17's heavy tail loses 0.35% past UPPER)
void test_pdfs(){
  double d[20] = {0.0};
  for(int i = 0; i < 20; i++)
    CHECK(fabs(NIntegrate(i, pdfPart, 0.0, UPPER, 1000000, d) - 1.0) < 0.005);
}

void test_values(){
  CHECK(erlangCDF(8,4,0) == 0);
  CHECK(F2(2,0) == 0 && F2(6,0) == 1);   // always takes 5
  CHECK(fabs(F1(6.46,0) - (1 - exp(-6.46)*(1 + 6.46))) < 1e-12);
}

// GPart matches the written-out GPart1-3, which use f1, f2 and f3
void test_gpart(){
#if SERVERS == 3
  double d[SERVERS] = {0.3, 1.2, 0.0};
  bool same = true;
  pdfArray[0] = f1; pdfArray[1] = f2; pdfArray[2] = f3;
  cdfArray[0] = F1; cdfArray[1] = F2; cdfArray[2] = F3;
  for(double x = 0; x < 10; x += 0.25)
    for(double t = 0; t < 5; t += 0.5)
      if(fabs(GPart(0,x,t,d) - GPart1(x,t,d)) > 1e-12 ||
         fabs(GPart(1,x,t,d) - GPart2(x,t,d)) > 1e-12 ||
         fabs(GPart(2,x,t,d) - GPart3(x,t,d)) > 1e-12)
        same = false;
  pdfArray[0] = f0; pdfArray[1] = f1; pdfArray[2] = f2;
  cdfArray[0] = F0; cdfArray[1] = F1; cdfArray[2] = F2;
  CHECK(same);
#endif
}

// G is a distribution: 0 at t = 0, never going down, 1 for large t
void test_G(){
  bool up = true;
  double prev = 0;
  for(double t = 0; t <= 20; t += 0.5){
    if(G(t,d0) < prev)
      up = false;
    prev = G(t,d0);
  }
  CHECK(G(0,d0) == 0);
  CHECK(up);
  CHECK(G(60,d0) > 0.999);
}

void test_lookUp(){
  CHECK(lookUp(G,1.0,d0) == G(1.0,d0));
  CHECK(lookUp(G,1.0,d0) == G(1.0,d0));   // second time from the table
}

void test_bisection(){
  double c = Bisection(G, 0, 50, 100, d0, 0.5);
  CHECK(G(c-0.001,d0) < 0.5 && G(c+0.001,d0) >= 0.5);
}

// ---------- experiments ----------

void table_G(){
  cout << "# t, G(t,0,0,0), G(t,d50) (50th percentile, found earlier), G(t,d90) (90th percentile, found earlier)" << endl;
  for (double t=0;t<10+1e-06; t+=0.5)
    cout << t << " " << G(t,d0) << " " << G(t,d50) << " " << G(t,d90) << endl;
}

void percentiles(){
  double *ds[] = {d0, d50, d90, dOther};
  const char *names[] = {"d0", "d50", "d90", "dOther"};
  for(int i = 0; i < 4; i++)
    cout << names[i] << ": median " << Bisection(G, 0, 20, 100, ds[i], 0.5)
         << ", 90th percentile " << Bisection(G, 0, 20, 100, ds[i], 0.9) << endl;

  double d[SERVERS] = {0.0};
  d[1] = 1;
  double b = Bisection(G, 0, 20, 100, d, 0.9);
  cout << "b = " << b << " G(b) = " << G(b,d) << endl;
  cout << "G(2,0,0,0) = " << G(2,d0) << endl;
  cout << "G(3.5,0,1,0) = " << G(3.5,d) << endl;
}

void mean_and_var(){
  cout << " Fmax " << NIntegrate1(F, 0.0, UPPER, 1000000, d0) << endl;
  cout << " var " << var(d0) << endl;
}

// # (0, 2.7, 1.5) -> 3.83866
// # (0.1, 2.7, 0) -> 3.87937

//# (0.1, 2.2, 0) -> 3.6579
//# (0, 2.2, 0.8) -> 3.6623
void grid_search(){
#if SERVERS == 3
  double d[SERVERS] = {0.0};
  double d1 = 0,d2 = 0,d3 = 0;

  double minCost = Bisection(G, 0, 20, 100, d, 0.5);
  double mind1 = 0;
  double mind2 = 0;
  double mind3 = 0;

  double step1 = 0.5, step2 = 0.5;

  for (d1= 0; d1<=5.0+1e-06; d1+=step1) {
    for (d2= 0; d2<=5.0+1e-06; d2+=step2) {
      d[0] = d1; d[1] = d2; d[2] = d3;
      double cost = Bisection(G, 0, 20, 100, d, 0.5);
      if (cost < minCost) {
	mind1 = d1;
	mind2 = d2;
	mind3 = d3;
	minCost = cost;
      }
      cout << d1 << " " << d2 << " " << d3 << " " << cost << endl;
      /*      if (d2 >= 2.49999 && d2 < 3.4001)
	step2 = 0.1;
      else
      step2 = 0.5;*/
    }
    /*    if (d1 >= 3.8999 && d1 < 4.0901)
      step1 = 0.01;
    else
    step1 = 0.1;*/
  }
  cout  << "# (" << mind1 << ", " << mind2 << ", " << mind3 << ") -> " << minCost << endl;
#endif
}

int main() {
  test_pdfs();
  test_values();
  test_gpart();
  test_G();
  test_lookUp();
  test_bisection();
  cout<<checks<<" checks, "<<failures<<" failed"<<endl;

  table_G();
  percentiles();
  mean_and_var();
  grid_search();
#ifdef NELDER_MEAD
  nelder_mead();
#endif
  return failures == 0 ? 0 : 1;
}
