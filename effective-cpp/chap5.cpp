// Effective C++ (Scott Meyers), chapter 5, item 29: exception-safe code.
// Input: none. Output: the menu's state after a good and a bad image change.

#include<iostream>
#include<memory>
#include<sstream>
#include<stdexcept>
#include<string>

using namespace std;

// Stand-ins for a real mutex, as in the book; locked shows if it was released.
struct Mutex{
  bool locked;
};

void lock(Mutex* m){ m->locked = true; }
void unlock(Mutex* m){ m->locked = false; }

// Item 14: unlocks in its destructor, so also when an exception is thrown.
class Lock{
public:
  explicit Lock(Mutex* pm): mutexPtr(pm){ lock(mutexPtr); }
  ~Lock(){ unlock(mutexPtr); }
private:
  Mutex* mutexPtr;
};

class Image{
public:
  explicit Image(istream& imgSrc){
    if(!(imgSrc >> name))
      throw runtime_error("no image data");
  }
  string name;
};

struct PMImpl{
  std::shared_ptr<Image> bgImage;
  int imageChanges;
};

class PrettyMenu{
public:
  PrettyMenu(): mutex(), pImpl(new PMImpl()){}
  void changeBackgroundUnsafe(istream& imgSrc);
  void changeBackground(istream& imgSrc);
  void print(const char* label) const;

private:

  Mutex mutex;
  std::shared_ptr<PMImpl> pImpl;
};

// If new Image throws, unlock is never reached and the mutex stays locked.
void PrettyMenu::changeBackgroundUnsafe(std::istream& imgSrc){
  lock(&mutex);
  pImpl->bgImage.reset(new Image(imgSrc));
  ++pImpl->imageChanges;
  unlock(&mutex);
}

// Copy and swap: change a copy, then swap it in. If anything throws, the
// menu is unchanged and Lock's destructor still unlocks the mutex.
void PrettyMenu::changeBackground(std::istream& imgSrc){
  using std::swap;
  Lock ml(&mutex);
  std::shared_ptr<PMImpl> pNew(new PMImpl(*pImpl));
  pNew->bgImage.reset(new Image(imgSrc));
  ++pNew->imageChanges;
  swap(pImpl, pNew);
}

void PrettyMenu::print(const char* label) const{
  cout<<label<<": "<<(pImpl->bgImage ? pImpl->bgImage->name : "no image")
      <<", "<<pImpl->imageChanges<<" change(s), mutex "
      <<(mutex.locked ? "locked" : "unlocked")<<endl;
}

int main(){
  PrettyMenu menu1;
  istringstream img1("sunset");
  menu1.changeBackgroundUnsafe(img1);
  menu1.print("unsafe, good image");
  istringstream bad1("");
  try{
    menu1.changeBackgroundUnsafe(bad1);
  }catch(const runtime_error& e){
    cout<<"error: "<<e.what()<<endl;
  }
  menu1.print("unsafe, bad image");

  PrettyMenu menu2;
  istringstream img2("sunset");
  menu2.changeBackground(img2);
  menu2.print("safe, good image");
  istringstream bad2("");
  try{
    menu2.changeBackground(bad2);
  }catch(const runtime_error& e){
    cout<<"error: "<<e.what()<<endl;
  }
  menu2.print("safe, bad image");

  return 0;
}
