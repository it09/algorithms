// A reference-counted smart pointer, and unique_ptr and shared_ptr, as self-checking tests
// SmartPointer shares one object and deletes it with its last owner; Settings classes hold a device by unique_ptr or shared_ptr.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <memory>
#include <cstdlib>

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

// ---------- classes being tested ----------
template <class T> class SmartPointer{
    T * t;
    unsigned * refCount;
public:
    SmartPointer(T* t1){
        t = t1;
        refCount = (unsigned*)malloc(sizeof(unsigned));
        *refCount = 1;
    }
 
    SmartPointer(SmartPointer<T>& t1){
        t = t1.t;
        refCount = t1.refCount;
        (*refCount)++;
    }
    ~SmartPointer(){
        remove();
    }
    SmartPointer<T>& operator=(SmartPointer<T>& t1){
        if(this == &t1) return *this;
 
        if(*refCount>0)
            remove();
 
        t = t1.t;
        refCount = t1.refCount;
        ++(*refCount);
        return *this;
 }
protected:
    void remove(){
        --(*refCount);
        if(*refCount == 0){
            delete t;
            free(refCount);
            t = NULL;
            refCount = NULL;
        }
    }
};

namespace unique{
class Device{};

class Settings{
    std::unique_ptr<Device> device;
public:
    Settings(std::unique_ptr<Device> d){
        device = std::move(d);
    }
    Device* getDevice(){
        return device.get();
    }
};
}

namespace shared{
class Device{};

class Settings{
    std::shared_ptr<Device> devices;
public:
    Settings(std::shared_ptr<Device> const &d){
        devices = d;
    }
    std::shared_ptr<Device> getDevice(){
        return devices;
    }
};
}

// ---------- tests ----------

// counts how many are alive, to see when SmartPointer deletes one
struct Counted{
  static int alive;
  Counted(){ ++alive; }
  ~Counted(){ --alive; }
};
int Counted::alive = 0;

void test_SmartPointer(){
  {
    SmartPointer<Counted> p(new Counted);
    CHECK(Counted::alive == 1);
    {
      SmartPointer<Counted> q(p);       // a copy shares it
      CHECK(Counted::alive == 1);
    }
    CHECK(Counted::alive == 1);         // still held by p
    SmartPointer<Counted> r(new Counted);
    CHECK(Counted::alive == 2);
    r = p;                              // r's old one has no owner left
    CHECK(Counted::alive == 1);
    SmartPointer<Counted>& same = r;
    r = same;                           // assigning to itself changes nothing
    CHECK(Counted::alive == 1);
  }
  CHECK(Counted::alive == 0);           // the last owner deleted it
}

// the old main: Settings owns the device; the caller only borrows it
void test_unique_ptr(){
  using unique::Device;
  using unique::Settings;
    std::unique_ptr<Device> d(new Device());
    Settings s (std::move(d));
    Device *myDevice = s.getDevice();
  CHECK(d == nullptr);                  // moved into Settings
  CHECK(myDevice != nullptr && myDevice == s.getDevice());
}

// the old main: the device is shared, and a weak_ptr sees when it is gone
void test_shared_ptr(){
  using shared::Device;
  using shared::Settings;
  std::weak_ptr<Device> w;
  {
    std::shared_ptr<Device> dev = std::make_shared<Device>();
    Settings settings(dev);
    std::shared_ptr<Device> d = settings.getDevice();
    std::weak_ptr<Device> w_d = d;
    bool b = w_d.expired();
  CHECK(d == dev && dev.use_count() == 3);   // dev, settings and d
  CHECK(!b);
  w = w_d;
  }
  CHECK(w.expired());                   // every owner is gone
}

int main(){
  test_SmartPointer();
  test_unique_ptr();
  test_shared_ptr();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
