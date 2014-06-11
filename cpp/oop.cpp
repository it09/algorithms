// Object-oriented C++: named constructors, operator overloading and design notes, as self-checking tests
// Month and Day; Cents with +, <<, >>, ++ and --; notes on a deck of cards and a call centre (Cracking the Coding Interview (5th edition), chapter 8).
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <string>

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
struct Day{
    explicit Day(int d):val(d){};
    int val;
};
class Month{
    int val;
    explicit Month(int x):val(x){}
public:
    static Month Jan(){ return Month(1);}
    static Month Feb(){ return Month(2);}
    static Month Mar(){ return Month(3);}
};
class Cents{
    int m;
public:
    Cents():m(0){}
    Cents(Cents& c):m(c.m){}
    Cents(int x):m(x){}
    
    friend Cents operator+(Cents const & c1, int x);
    friend Cents operator+(int x, Cents const & c1);
    friend ostream& operator<<(ostream& out, Cents &c);
    friend istream& operator>>(istream& in, Cents &c);
/*    bool operator==(Cents &c1, Cents& c2){
        return c1.m == c2.m;
    }
    friend Cents operator-(Cents const & c){
        return Cents(-c.m);
    }
    friend Cents operator!(Cents const &c1, const Cents & c2){
        return c1.m == c2.m;//&& c1.n == c2.n...
    }
 */ 
 Cents& operator++(){
        ++m;
        return *this;
    }
    Cents& operator--(){
        --m;
        return *this;
    }
    Cents operator--(int){
        Cents c(m);
        --(*this);
        return c;
    }
};

class Hello{
public:
    void doit(char*, int);
    int doit(char*);
    float doit(float,float);
    int doit(int);
};

//  Month m = Month::Jan();
Cents operator+(Cents const & c1, int x){
    return Cents(c1.m + x);
}

Cents operator+ (int x, Cents const & c1){
    return Cents(static_cast<int>(x + c1.m));
}

ostream& operator<<(ostream &out, Cents &c){
    out<<"cents: "<<c.m;
    return out;
}
istream& operator>>(istream& in, Cents &c){
    in>>c.m;
    return in;
}
/*
enum Suit{
    Club = 0,
    Diamond = 1,
    Heart = 2,
    Spides = 3,
    value
    int Suit(int v):value(v){}
    int getValue{return value;}
    Suit getSuitFromValue(value){ return Club;}
};

class Card{
    bool available = true;
    int faceValue;
    Suit suit;
    
public:
    Card(int c, Suit s):faceValue(c),suit(s){}
    virtual int value();
    Suit getSuit(){ return suit;}
    bool isAvailable { return available; }
    void markAvailable { available = true; }
    void markUnavailable {available = false; }
};

class Deck: public Card{
    Card * deck = new Card[52];
    int dealIndex = 0;
    void setDeckOfCards(Card * deckOfCards){}
    void shuffle(){}
    int remainingCards(){return deck.size() - dealIndex;}
    Card * dealHand (int num){ }
    Card dealCard(){}
};

class Hand: public Card{
    Card* cards;
public:
    int score(){
        int score = 0;
        for(int i = 0; i < cards.size(); ++i)
            score += card.getValue;
        
        return score;
    }
    void addCard(Card& c){
        cards.add(c);
    }
};

class Employee{
    Call currentCall = NULL;
    Rank = rank;
public:
    void receiveCall(Call call){}
    void callCompleted(){}
    void escalateAndReassign(){}
    bool assignNewCall(){}
    bool isFree(){}
    Rank getRank(){}
};
                       
class Call{
    Rank rank;
    Caller caller;
    Employee handler;
public:
    Call(Caller c){
        rank = Rank::respondent;
        caller = c;
    }
    void setHandler(Employee e){
        handler = e;
    }
    void reply(string s){}
    Rank getRank(){return rank;}
    void setRank(Rank r){rank = r;}
    Rank incrementRank(){}
    void disconnect(){}
};
                       
class CallHandler{
    static CallHandler instance;
    const int levels = 3;
    const int numRespond = 10;
    const int numManager = 4;
    const int numDirector= 2;
 
    //  employeeLevel[0] = respondent;
    //  employeeLevel[1] = manager;
    //  employeeLevel[2] = director;
 
    Employee** employeeLevel = new int*[10];
    for(int i = 0; i < 10; i++)
        employee[i] = new Employee();
        
    queue<Call> callQueue[3];
    
protected:
    CallHandler(){}
public:
    CallHandler getInstance(){
        if(!instance)
            instance = new CallHandler();
        return instance;
    }
    
    Employee getHandlerForCall(Call call){}
    void dispatchCall(Caller caller){
        dispatchCall(new Caller(caller));
    }
    
    void dispatchCall(Call call){
        Employee emp = getHandlerForCall(call);
        if (emp){
            emp.receiveCall(call);
            call.setHandler(emp);
        } else {
            call.reply("plese wait");
            callQueues.get(call.getRank(), getValue()).add(call);
        }
    }
    bool assignCall(Employee emp){}
};

*/

// ---------- tests ----------

// what operator<< prints for c
string text(Cents& c){
  stringstream out;
  out<<c;
  return out.str();
}

// Month(1) would not compile: the constructor is private
void test_Month_Day(){
  Month m = Month::Jan();
  (void)m;
  Day d(5);
  CHECK(d.val == 5);
}

void test_Cents(){
  Cents c(5);
  CHECK(text(c) == "cents: 5");
  Cents a = c + 3;
  CHECK(text(a) == "cents: 8");
  Cents b = 2 + c;
  CHECK(text(b) == "cents: 7");
  stringstream in("42");
  Cents r;
  in>>r;
  CHECK(text(r) == "cents: 42");
  ++c;
  CHECK(text(c) == "cents: 6");
  Cents old = c--;
  CHECK(text(old) == "cents: 6" && text(c) == "cents: 5");
  --c;
  CHECK(text(c) == "cents: 4");
}

int main(){
  test_Month_Day();
  test_Cents();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
