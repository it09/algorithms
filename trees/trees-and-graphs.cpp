// Trees and graphs, as self-checking tests
// Cracking the Coding Interview (5th edition), chapter 4: subtree match, is it a BST, path sums, balance, lowest common ancestor, BFS and DFS.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <climits>
#include <cstdlib>
#include <algorithm>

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

// runs f and returns what it printed instead of printing it
template<class F> string printed(F f){
  stringstream out;
  streambuf* old = cout.rdbuf(out.rdbuf());
  f();
  cout.rdbuf(old);
  return out.str();
}

// ---------- functions being tested ----------
struct Node{
  Node* left{};
  Node* right{};
  int data{};
  Node(int x):data(x){}
};

class Tree{
public:
  Node* root{};
  Tree(int x):root(new Node(x)){}
  void addNode(int x, Node* n){
    if(x < n->data){
      if(n->left)
        addNode(x,n->left);
      else
        n->left = new Node(x);
    } else{
      if(n->right)
        addNode(x,n->right);
      else
        n->right = new Node(x);
    }
  }
  void addNode(int x){
    if(!root)
      root = new Node(x);
    else{
      addNode(x,root);
    }
  }
  void preOrder(Node* n){
    if(n){
      cout<<n->data<<endl;
      preOrder(n->left);
      preOrder(n->right);
    }
  }
  void inOrder(Node* n){
    if(n){
      inOrder(n->left);
      cout<<n->data<<endl;
      inOrder(n->right);
    }
  }
  void postOrder(Node* n){
    if(n){
      postOrder(n->left);
      postOrder(n->right);
      cout<<n->data<<endl;
    }
  }
};
  bool matchSubtree(Node* t1, Node* t2){
    if(!t1 and !t2)
      return true;
    if(!t1 or !t2)
      return false;
    cout<<t1->data<<" "<<t2->data<<endl;
    if(t1->data == t2->data)
      return matchSubtree(t1->left, t2->left) and matchSubtree(t1->right,t2->right);
    return false;
  }
  bool matchTree(Node* t1, Node* t2){
    if(!t1 or !t2)
      return false;
    cout<<t1->data<<" "<<t2->data<<endl;
    if(t1->data == t2->data and matchSubtree(t1->left, t2->left) and matchSubtree(t1->right,t2->right))
      return true;
    
    return matchTree(t1->left, t2) or matchTree(t1->right, t2);
  }

bool isBST(Node* n){
  if(!n->left and !n->right)
    return true;
  bool left{true}, right{true};
  if(n->left){
    if(n->left->data <= n->data)
      left = isBST(n->left);
    else
      return false;
  }
  if(n->right){
    if(n->right->data > n->data)
      right = isBST(n->right);
    else
      return false;
  }
  return left and right;
}

bool isBST(Node* n, int min, int max){
  if(!n)
    return true;
  if(n->data < min or n->data >= max)
    return false;
  
  if(!isBST(n->left, min, n->data) or !isBST(n->right, n->data, max))
    return false;
  return true;
}
void printSum(vector<int>&v,int ind){
cout<<"sum : ";
  for(int i = 0; i <= ind; ++i)
    cout<<v[i]<<" ";
  cout<<endl;
}
void printSum(Node* n, int s, vector<int>&res, int index){
  if(!n)
    return;

  res[index] = n->data;
  int sum{0};
  for(int i = 0; i <= index; ++i)
    sum+=res[i];
  if(sum == s)
    printSum(res,index);
  printSum(n->left,s,res,index+1);
  printSum(n->right,s,res,index+1);
}

int getHeight(Node* n){
  if(!n) return 0;
  int left = getHeight(n->left);
  if(left == -1)
    return -1;
  int right = getHeight(n->right);
  if(right == -1)
    return -1;
  int height = abs(left-right);
  if(height > 1)
    return -1;
  else
    return max(left,right)+1;
}

bool isBalanced(Node* n){
  if(getHeight(n) != -1)
    return true;
  return false;
}

Node* lca(Node* n, Node* x, Node* y){
  if(!n) return nullptr;
  
  Node* left = lca(n->left,x,y);
  if(left and left!= x and left!=y)
    return left;
  
  Node* right = lca(n->right,x,y);
  if(right and right != x and right != y)
    return right;
  
  if(left and right)
    return n;
  
  if(n == x or n == y)
    return n;
  
  return (left == nullptr? right : left); 
  
}

class Graph{
  vector<vector<bool>> v;
public:
  Graph(int n):v(n,vector<bool>(n,false)){}
  void addNode(int c, int r){
    v[c-1][r-1] = v[r-1][c-1] = true;
  }
  void deleteNode(int c, int r){
    v[c-1][r-1] = v[r-1][c-1] = false;
  }
  bool isConnected(int x, int y){
    return v[x-1][y-1];
  }
  
  bool bfs(int x, int y){
    vector<bool> explored(v.size(),false);
    queue<int> q;
    q.push(x);
    explored[x-1] = true;
    
    while(!q.empty()){
      int temp = q.front(); q.pop();
      if(temp == y)
        return true;
      for(int i = 1; i <= v.size(); ++i){
        if(isConnected(i,temp) and !explored[i-1]){
          explored[i-1] = true;
          q.push(i);
        }
      }
      
    }
    return false;
  }
  bool dfsUtil(int x, int y, vector<bool>& explored){
    if(x == y)
      return true;
    explored[x-1] = true;
    
    for(int i = 1; i <= v.size(); ++i){
      if(isConnected(x,i) and !explored[i-1]){
        if(dfsUtil(i,y,explored))
          return true;
      }
    }
    return false;
  }
  bool dfs(int x, int y){
    vector<bool> explored(v.size(),false);
    return dfsUtil(x,y, explored);
  }
};

// ---------- tests ----------

// the last line printed
string lastLine(const string& text){
  size_t end = text.size() - 1;
  size_t start = text.rfind('\n', end - 1);
  return text.substr(start == string::npos ? 0 : start + 1);
}

// the old main. t1 is 5, with 3 (2 (1), 4) on the left and 9 (7 (6, 8), 10) on the right.
// matchTree prints each pair it compares; the last three lines are the answers.
void test_main(){
  string out = printed([&]{
  Tree *t1 = new Tree(5);
  t1->addNode(3);
  t1->addNode(9);
  t1->addNode(4);
  t1->addNode(2);

  t1->addNode(1);
  t1->addNode(10);
  t1->addNode(7);
  t1->addNode(8);
  t1->addNode(6);

  Tree *t2 = new Tree(3);
  t2->addNode(4);
  t2->addNode(2);
  cout<<matchTree(t1->root,t2->root)<<endl;
  cout<<isBST(t2->root)<<endl;
  cout<<isBST(t2->root,INT_MIN,INT_MAX)<<endl;
  vector<int>v3(10,0);
  printSum(t1->root,8,v3,0);
  });
  // t2 is 3 (2, 4), but t1 has a 1 under its 2: not a match
  CHECK(out.find("\n0\n1\n1\nsum : 5 3 \n") != string::npos);
  CHECK(out.compare(out.size() - 11, 11, "sum : 5 3 \n") == 0);
}

void test_matchTree(){
  Tree *t1 = new Tree(5);
  for(int x : {3, 9, 4, 2, 1, 10, 7, 8, 6})
    t1->addNode(x);
  // exactly t1's left subtree
  Tree *t2 = new Tree(3);
  for(int x : {4, 2, 1})
    t2->addNode(x);
  bool found = false;
  printed([&]{ found = matchTree(t1->root, t2->root); });
  CHECK(found);
  // 7 (6, 8) is in t1; 7 (6) is not
  Tree *t3 = new Tree(7);
  t3->addNode(6);
  t3->addNode(8);
  printed([&]{ found = matchTree(t1->root, t3->root); });
  CHECK(found);
  Tree *t4 = new Tree(7);
  t4->addNode(6);
  printed([&]{ found = matchTree(t1->root, t4->root); });
  CHECK(!found);
  // the root has the same value as t5 but does not match it; its right child does
  Tree *t6 = new Tree(3);
  t6->addNode(3);
  t6->addNode(4);
  t6->addNode(2);
  Tree *t5 = new Tree(3);
  t5->addNode(4);
  printed([&]{ found = matchTree(t6->root, t5->root); });
  CHECK(found);
}

void test_isBST(){
  Node* r = new Node(5);
  r->left = new Node(3);
  r->left->right = new Node(6);   // 6 is on 5's left side
  CHECK(!isBST(r, INT_MIN, INT_MAX));
  CHECK(isBST(r));                // this version only compares each node with its children
  Tree *t = new Tree(5);
  for(int x : {3, 9, 4, 2, 5})
    t->addNode(x);
  CHECK(isBST(t->root, INT_MIN, INT_MAX));
}

// sums along paths from the root
void test_printSum(){
  Tree *t1 = new Tree(5);
  for(int x : {3, 9, 4, 2, 1, 10, 7, 8, 6})
    t1->addNode(x);
  vector<int> v(10, 0);
  CHECK(printed([&]{ printSum(t1->root, 14, v, 0); }) == "sum : 5 9 \n");
  CHECK(printed([&]{ printSum(t1->root, 27, v, 0); }) == "sum : 5 9 7 6 \n");
  CHECK(printed([&]{ printSum(t1->root, 100, v, 0); }) == "");
}

void test_isBalanced_lca(){
  Tree *t1 = new Tree(5);
  for(int x : {3, 9, 4, 2, 1, 10, 7, 8, 6})
    t1->addNode(x);
  CHECK(isBalanced(t1->root));
  Tree *chain = new Tree(1);
  chain->addNode(2);
  chain->addNode(3);
  CHECK(!isBalanced(chain->root));
  Node* n3 = t1->root->left;
  Node* n1 = n3->left->left;
  Node* n4 = n3->right;
  Node* n9 = t1->root->right;
  Node* n6 = n9->left->left;
  Node* n10 = n9->right;
  CHECK(lca(t1->root, n1, n4) == n3);
  CHECK(lca(t1->root, n6, n10) == n9);
  CHECK(lca(t1->root, n1, n10) == t1->root);
  CHECK(lca(t1->root, n3, n1) == n3);
}

// vertices 1 to 4: 1-2-3, and 4 on its own
void test_Graph(){
  Graph g(4);
  g.addNode(1, 2);
  g.addNode(2, 3);
  CHECK(g.bfs(1, 3));
  CHECK(!g.bfs(1, 4));
  CHECK(g.dfs(1, 3));
  CHECK(!g.dfs(1, 4));
  CHECK(g.dfs(3, 1) && g.bfs(3, 1));
  g.deleteNode(2, 3);
  CHECK(!g.bfs(1, 3) && !g.dfs(1, 3));
}

int main(){
  test_main();
  test_matchTree();
  test_isBST();
  test_printSum();
  test_isBalanced_lca();
  test_Graph();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
