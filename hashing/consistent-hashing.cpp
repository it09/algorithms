// Consistent hashing, as self-checking tests
// Devices sit on a ring at the hash of their id; a key goes to the first device at or after its own hash, wrapping round.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <string>
#include <map>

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

class Device{
public:
    Device(int id, int files, int maxFiles): id(id), files(files), maxFiles(maxFiles){}
    double getCapacity();//0..1
    int getID();
    int getData();
    void remapFiles(double x);//remap files while capacity>x
private:
    int id;
    int files;
    int maxFiles;
};

double Device::getCapacity(){
    return (double)files / maxFiles;
}
int Device::getID(){
    return id;
}
int Device::getData(){
    return files;
}
// the files leave this device; where they go is not modelled
void Device::remapFiles(double x){
    while(getCapacity() > x)
        --files;
}

template <typename T> class ConsistentHash{
public:
    ConsistentHash(T* arr, int size){
        for(int i = 0; i < size; i++)
            ring[hash(arr[i]->getID())] = arr[i];
    }
    void remove(T& t){
        it = ring.find(hash(t->getID()));
        if(it != ring.end())
            ring.erase(it);
    }
    int hash(int x);//hash function
    void loadBalance(){
        for(it=ring.begin(); it!= ring.end(); ++it){
            if(it->second->getCapacity() > 0.95)
                it->second->remapFiles(maxCap);
        }
    }
    T get(int key){
        if(ring.empty())
            return NULL;
        int h = hash(key);
        it = ring.lower_bound(h);
        if(it == ring.end())
            it = ring.begin();
        return it->second;
    }
private:
    const double maxCap = 0.8;
    int dev_count;
    int file_count;
    map<int,T> ring; //ring where devices and files mapped
    typename map<int,T>::iterator it;
};

// spreads ids over a ring of 1000 places
template <typename T> int ConsistentHash<T>::hash(int x){
    return (unsigned)x * 2654435761u % 1000;
}

// ---------- tests ----------

// the device a key should go to, found by trying every device
Device* expectedDevice(ConsistentHash<Device*>& ring, Device* arr[], int size, int key){
  int h = ring.hash(key);
  Device* best = NULL;
  Device* lowest = NULL;
  for(int i = 0; i < size; ++i){
    int d = ring.hash(arr[i]->getID());
    if(d >= h && (best == NULL || d < ring.hash(best->getID())))
      best = arr[i];
    if(lowest == NULL || d < ring.hash(lowest->getID()))
      lowest = arr[i];
  }
  return best != NULL ? best : lowest;
}

void test_Device(){
  Device d(7, 40, 100);
  CHECK(d.getID() == 7);
  CHECK(d.getData() == 40);
  CHECK(d.getCapacity() == 0.4);
  d.remapFiles(0.25);
  CHECK(d.getData() == 25);
}

void test_get(){
  Device d1(1, 10, 100), d2(2, 10, 100), d3(3, 10, 100), d4(4, 10, 100);
  Device* arr[] = {&d1, &d2, &d3, &d4};
  ConsistentHash<Device*> ring(arr, 4);
  // the devices are at different places on the ring
  CHECK(ring.hash(1) != ring.hash(2) && ring.hash(1) != ring.hash(3) && ring.hash(1) != ring.hash(4));
  CHECK(ring.hash(2) != ring.hash(3) && ring.hash(2) != ring.hash(4) && ring.hash(3) != ring.hash(4));
  bool allMatch = true;
  for(int key = 0; key < 1000; ++key)
    if(ring.get(key) != expectedDevice(ring, arr, 4, key))
      allMatch = false;
  CHECK(allMatch);
  // a key at a device's own place goes to that device
  CHECK(ring.get(3) == &d3);
}

// removing a device moves only its own keys, to the next device round the ring
void test_remove(){
  Device d1(1, 10, 100), d2(2, 10, 100), d3(3, 10, 100), d4(4, 10, 100);
  Device* arr[] = {&d1, &d2, &d3, &d4};
  ConsistentHash<Device*> ring(arr, 4);
  Device* before[1000];
  for(int key = 0; key < 1000; ++key)
    before[key] = ring.get(key);
  Device* gone = &d2;
  ring.remove(gone);
  Device* left[] = {&d1, &d3, &d4};
  bool othersStay = true, movedRight = true;
  for(int key = 0; key < 1000; ++key){
    if(before[key] != &d2 && ring.get(key) != before[key])
      othersStay = false;
    if(ring.get(key) != expectedDevice(ring, left, 3, key))
      movedRight = false;
  }
  CHECK(othersStay);
  CHECK(movedRight);
  ring.remove(gone);   // not on the ring any more: nothing happens
  CHECK(ring.get(1) == &d1);
}

void test_empty(){
  ConsistentHash<Device*> ring(NULL, 0);
  CHECK(ring.get(1) == NULL);
}

// only a device over 95% full is brought down to 80%
void test_loadBalance(){
  Device full(1, 99, 100), busy(2, 90, 100);
  Device* arr[] = {&full, &busy};
  ConsistentHash<Device*> ring(arr, 2);
  ring.loadBalance();
  CHECK(full.getData() == 80);
  CHECK(busy.getData() == 90);
}

int main(){
  test_Device();
  test_get();
  test_remove();
  test_empty();
  test_loadBalance();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
