// Random numbers with given probabilities, as self-checking tests
// Returns -1, 0, 1, 2 or 3 with probabilities 0.01, 0.3, 0.58, 0.1, 0.01.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <random>
#include <map>
#include <vector>
#include <cmath>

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

// ---------- class being tested ----------

class RandomGen{
public:
    vector<int> _random_nums {-1,0,1,2,3};
    vector<double> _probabilities {0.01, 0.3, 0.58, 0.1, 0.01};
    vector<double> _densities;   // running totals of _probabilities

    // the same seed always gives the same numbers
    RandomGen(unsigned int seed = random_device()()): gen(seed), dis(0,1){
        double prev = 0.0;
        for(int i = 0; i < _random_nums.size(); ++i){
            _densities.push_back(prev + _probabilities[i]);
            prev = _densities[i];
        }
    }

    int search(double x){
        int i = 0;
        while(i < _densities.size() - 1 && x > _densities[i])
        ++i;
        return i;
    }
    int next_num(){
        int index = search(dis(gen));
        return  _random_nums[index];
    }

private:
    std::mt19937 gen;
    std::uniform_real_distribution<> dis;
};

// ---------- tests ----------

void test_densities(){
    RandomGen r;
    CHECK(r._densities.size() == 5);
    CHECK(fabs(r._densities[1] - 0.31) < 1e-12);
    CHECK(fabs(r._densities.back() - 1.0) < 1e-12);   // not exactly 1: rounding
}

// running totals are 0.01, 0.31, 0.89, 0.99, 1
void test_search(){
    RandomGen r;
    CHECK(r.search(0.0) == 0);
    CHECK(r.search(0.01) == 0);     // on a boundary: the lower one
    CHECK(r.search(0.0101) == 1);
    CHECK(r.search(0.5) == 2);
    CHECK(r.search(0.9) == 3);
    CHECK(r.search(0.995) == 4);
    CHECK(r.search(1.0) == 4);      // past the last total: still the last one
}

void test_same_seed(){
    RandomGen r1(42), r2(42), r3(7);
    bool same = true, differ = false;
    for(int i = 0; i < 20; ++i){
        int x = r1.next_num();
        if(x != r2.next_num())
            same = false;
        if(x != r3.next_num())
            differ = true;
    }
    CHECK(same);
    CHECK(differ);
}

void test_frequencies(){
    RandomGen r(2017);
    int n = 100000;
    std::map<int,int> map;
    for(int i = 0; i < r._random_nums.size(); ++i)
    map[r._random_nums[i]] = 0;
    for(int i = 0; i < n; ++i){
        int x =r.next_num();
        ++map[x];
    }
    CHECK(map.size() == 5);   // nothing outside -1..3
    for(int i = 0; i < r._random_nums.size(); ++i)
        CHECK(fabs(double(map[r._random_nums[i]])/n - r._probabilities[i]) < 0.005);
}

int main(){
    test_densities();
    test_search();
    test_same_seed();
    test_frequencies();

    cout<<checks<<" checks, "<<failures<<" failed"<<endl;
    return failures == 0 ? 0 : 1;
}
