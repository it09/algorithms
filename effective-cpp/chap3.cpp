// Effective C++ (Scott Meyers), chapter 3: resource management exercises.
// Input: none. Output: a few printed values.

#include<iostream>
#include<memory>

using namespace std;

class Investment{
public:
  Investment* createInvestment();
  void f();
  int daysHeld(const Investment *pi);
  void f1();
  bool isTaxFree() const;
  void processInvestment(std::shared_ptr<Investment>, int);
};

Investment* Investment::createInvestment(){
  Investment * iptr = new Investment();
  return iptr;
}

int Investment::daysHeld(const Investment *){
  return 0;
}

bool Investment::isTaxFree() const{
  return false;
}

void Investment::processInvestment(std::shared_ptr<Investment>, int){
}

void Investment::f1(){
  std::shared_ptr<Investment> pInv(createInvestment());
  int days = daysHeld(pInv.get());
  std::shared_ptr<Investment> pi1(createInvestment());
  bool taxable1 = !(pi1->isTaxFree());
  unique_ptr<Investment> pi2(createInvestment());
  bool taxable2 = !((*pi2).isTaxFree());
  cout<<days<<" "<<taxable1<<" "<<taxable2<<endl;
}

void Investment::f(){
  Investment *pInv = createInvestment();
  delete pInv;
  unique_ptr<Investment> pInv1(createInvestment());
  if(pInv1.get()==NULL)
    cout<<2<<endl;
  unique_ptr<Investment> pInv2(std::move(pInv1));
  if(pInv1.get()==NULL)
    cout<<2<<endl;
  unique_ptr<int> ptr1(new int(5));
  unique_ptr<int> ptr2(new int(10));
  ptr2=std::move(ptr1);
  ptr1.reset(new int(2));
  std::shared_ptr<Investment> p(createInvestment());

  *ptr1=5;
  cout<<*ptr1<<endl;
  cout<<*ptr2<<endl;
}

class FontHandle{
};

FontHandle getFont(){FontHandle f; return f;}
void releaseFont(FontHandle){cout<<"font released"<<endl;}

class Font{
public:
  explicit Font(FontHandle fh): f(fh){}
  ~Font(){releaseFont(f);}
  FontHandle get() const {return f;}
  void changeFontSize(FontHandle, int newSize){
    cout<<"font size "<<newSize<<endl;
  }
private:
  FontHandle f;
};

int main(){
  Investment i;
  i.f();
  i.f1();
  string * sPtr1 = new string;
  string * sPtr2 = new string[100];
  string** sPtr3 = new string*[75];
  for(int i = 0; i < 75; i++)
    sPtr3[i] = new string[50];
  typedef string AddressLines[4];
  string * pa = new AddressLines;

  delete []pa;
  delete  sPtr1;
  delete [] sPtr2;

  for(int i = 0; i < 75; i++)
    delete[] sPtr3[i];
  delete[] sPtr3;
  std::shared_ptr<Investment> pInv3(new Investment());
  int priority = 4;
  i.processInvestment(pInv3, priority);

  Font f(getFont());
  int newFontSize = 12;
  f.changeFontSize(f.get(), newFontSize);
  return 0;
}
