// Effective C++, chapter 2: exercises
// Scott Meyers' examples on copying, assignment and virtual destructors.
// Input: none. Output: none.

#include <string>
#include <iostream>

using namespace std;

class A{
public:
  A(){}
};

class B{
public:
  B(){}
  B(const B& b){  }
  ~B(){}
  B& operator = (const B& op){
    return *this;
  }
};

template<typename T> class C{
public:
  // C(const char* name, const T& value):nameChar(name), objValue(value){  }
  C(string& name, const T& value):nameValue(name), objValue(value){  }

private:
  string& nameValue;
  char* nameChar;
  T objValue;
};

class D{//prevent from copying 
protected:
  D(){}
  ~D(){}
private:
  D(const D&);
  D& operator=(const D&);
};

class H:private D{
};

class T{
public:
  T(){}
  virtual ~T() = 0; //polymorphic class
  T* getT(){
    T* t = this;
    return t;
  }
};
T::~T(){}

class G: public T{
public:
  G();
  ~G();
};
G::G(){}
G::~G(){}

class Transaction{
public:
  explicit Transaction(const string& logInfo);
  void logTransaction(const string& logInfo) const;
};

void Transaction::logTransaction(const string& logInfo) const{
}

Transaction::Transaction(const string& logInfo){
  logTransaction(logInfo);
}

class BuyTransaction: public Transaction{
public:
  BuyTransaction(int i): Transaction(createLogString( i)){
  
  }
private:
  static string createLogString(int i){
    const string s("he");
    return s; 
  }
};

class Bitmap{

};

class W{
public:
 
  W& operator= (const W& r);
private:
  Bitmap *pb;
};
W& W::operator= (const W& r){
  Bitmap *pOrig = pb;
  pb = new Bitmap(*r.pb);
  delete pOrig;

  return *this;
}

class Customer{
public:
  Customer(const Customer& c);
  Customer& operator=(const Customer& c);
private:
  string name;
  int id;
};

Customer::Customer(const Customer& c):name(c.name), id(c.id){
  cout<<"Customer copy constractor"<<endl;
}

Customer& Customer::operator=(const Customer& c){
  cout<<"Customer copy assignment operator"<<endl;
  name = c.name;
  id = c.id;
  return *this;
}

class PriorityCustomer: public Customer{
public: 
  PriorityCustomer(const PriorityCustomer& pc);
  PriorityCustomer& operator = (const PriorityCustomer& pc);
private:
  int priority;
};

PriorityCustomer::PriorityCustomer(const PriorityCustomer& pc)
  : Customer(pc), priority(pc.priority){

  cout<<"Priority Customer copy constructor"<<endl;
}

PriorityCustomer& PriorityCustomer::operator=(const PriorityCustomer& pc){
  cout<<"Priority Customer copy assignment operator"<<endl;
  Customer::operator=(pc);
  priority = pc.priority;

  return *this;
}

int main(){
  A a1;
  A a2(a1);
  a1 = a2;
  B b1;
  B b2(b1);
  string s("hi");
  string s1("hello");
  const int i = 2;
  C<int> c1(s, i);
  // C<int> c2(c1);
  //  D d1;
  H h1;
  //  H h2(h1);
  G g;
  //  T t;
  //  T * ptr = t.getT();
  //  delete ptr;

  return 0;
}
