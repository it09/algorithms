// Binary search tree and lowest common ancestor, as self-checking tests
// A Tree class that adds keys and prints them in, pre and post order; lca finds the lowest common ancestor of two nodes of a BST. BST class based on an online tutorial.
// Input: none. Output: a line for every failed check, then a summary.

#include <sstream>
#include <string>
 #include <iostream>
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

// ---------- classes being tested ----------
 // Node class
 class Node {
	int key;
	Node* left;
	Node* right;
 public:
	Node() { key=-1; left=NULL; right=NULL; };
	void setKey(int aKey) { key = aKey; };
	void setLeft(Node* aLeft) { left = aLeft; };
	void setRight(Node* aRight) { right = aRight; };
	int Key() { return key; };
	Node* Left() { return left; };
	Node* Right() { return right; };
 };
 
 // Tree class
 class Tree {
	Node* root;
 public:
	Tree();
	~Tree();
	Node* Root() { return root; };
	void addNode(int key);
	void inOrder(Node* n);
	void preOrder(Node* n);
	void postOrder(Node* n);
 private:
	void addNode(int key, Node* leaf);
	void freeNode(Node* leaf);
 };
 
 // Constructor
 Tree::Tree() {
	root = NULL;
 }
 
 // Destructor
 Tree::~Tree() {
	freeNode(root);
 }
 
 // Free the node
 void Tree::freeNode(Node* leaf){
	if ( leaf != NULL ){
		freeNode(leaf->Left());
		freeNode(leaf->Right());
		delete leaf;
	}
 }
 
 // Add a node
 void Tree::addNode(int key) {
	// No elements. Add the root
	if ( root == NULL ) {
		cout << "add root node ... " << key << endl;
		Node* n = new Node();
		n->setKey(key);
		root = n;
	} else {
		cout << "add other node ... " << key << endl;
		addNode(key, root);
	}
 }
 
 // Add a node (private)
 void Tree::addNode(int key, Node* leaf) {
 if ( key <= leaf->Key() ) {
	 if ( leaf->Left() != NULL )
		    addNode(key, leaf->Left());
 
    else {
        Node* n = new Node();
        n->setKey(key);
        leaf->setLeft(n);
    }
 }  else {
    if ( leaf->Right() != NULL )
        addNode(key, leaf->Right());
 
    else {
        Node* n = new Node();
        n->setKey(key);
        leaf->setRight(n);
    }
    }
 }
 
 // Print the tree in-order
 // Traverse the left sub-tree, root, right sub-tree
 void Tree::inOrder(Node* n) {
 if ( n ) {
    inOrder(n->Left());
    cout << n->Key() << " ";
    inOrder(n->Right());
 }
 }
 
 // Print the tree pre-order
 // Traverse the root, left sub-tree, right sub-tree
 void Tree::preOrder(Node* n) {
 if ( n ) {
    cout << n->Key() << " ";
    preOrder(n->Left());
    preOrder(n->Right());
 }
 }
 
 // Print the tree post-order
 // Traverse left sub-tree, right sub-tree, root
 void Tree::postOrder(Node* n) {
 if ( n ) {
    postOrder(n->Left());
    postOrder(n->Right());
    cout << n->Key() << " ";
 }
 }

struct tree{
  int x;
  tree* l;
  tree* r;
  tree(int n):x(n),l(nullptr),r(nullptr){}
};


tree* lca(tree* root, tree* n1, tree* n2){
  if(!root) return nullptr;
  while(root){
    if(root->x > n1->x and root->x > n2->x)
      root = root->l;
    
    else if(root->x < n1->x and root->x < n2->x)
      root = root->r;
    
    else break;
  }
  return root;
  /*
   tree* t2 = new tree(20);
   t2->l = new tree(8);
   t2->r = new tree(22);
   t2->l->l = new tree(4);
   t2->l->r = new tree(12);
   t2->l->r->l = new tree(10);
   t2->l->r->r = new tree(14);
   
   tree* n1 = t2->l->r->l;
   tree* n2 = t2->l->r->r;
   tree* res = lca(t2,n1,n2);
   cout<<"lca 10 and 14 is "<<res->x<<endl;
   */
}

// ---------- tests ----------

// the old main
void test_Tree(){
  CHECK(printed([&]{
 Tree* tree = new Tree();
 tree->addNode(30);
 tree->addNode(10);
 tree->addNode(20);
 tree->addNode(40);
 tree->addNode(50);
 
 cout << "In order traversal" << endl;
 tree->inOrder(tree->Root());
 cout << endl;
 
 cout << "Pre order traversal" << endl;
 tree->preOrder(tree->Root());
 cout << endl;
 
 cout << "Post order traversal" << endl;
 tree->postOrder(tree->Root());
 cout << endl;
 
 delete tree;
  }) == "add root node ... 30\nadd other node ... 10\nadd other node ... 20\nadd other node ... 40\nadd other node ... 50\n"
        "In order traversal\n10 20 30 40 50 \nPre order traversal\n30 10 20 40 50 \nPost order traversal\n20 10 50 40 30 \n");
  // an equal key goes to the left
  Tree t;
  printed([&]{ t.addNode(5); t.addNode(5); t.addNode(3); });
  CHECK(printed([&]{ t.inOrder(t.Root()); }) == "3 5 5 ");
  CHECK(t.Root()->Left()->Key() == 5 && t.Root()->Right() == NULL);
}

// frees a tree made with new
void freeTree(tree* t){
  if(!t) return;
  freeTree(t->l);
  freeTree(t->r);
  delete t;
}

// the tree from the comment in lca: 20 has 8 and 22 below it, 8 has 4 and 12, and 12 has 10 and 14
void test_lca(){
   tree* t2 = new tree(20);
   t2->l = new tree(8);
   t2->r = new tree(22);
   t2->l->l = new tree(4);
   t2->l->r = new tree(12);
   t2->l->r->l = new tree(10);
   t2->l->r->r = new tree(14);
   
   tree* n1 = t2->l->r->l;
   tree* n2 = t2->l->r->r;
  CHECK(printed([&]{
   tree* res = lca(t2,n1,n2);
   cout<<"lca 10 and 14 is "<<res->x<<endl;
  }) == "lca 10 and 14 is 12\n");
  freeTree(t2);
}

void test_lca_more(){
  tree* t2 = new tree(20);
  t2->l = new tree(8);
  t2->r = new tree(22);
  t2->l->l = new tree(4);
  t2->l->r = new tree(12);
  t2->l->r->l = new tree(10);
  t2->l->r->r = new tree(14);
  CHECK(lca(t2, t2->l->l, t2->l->r->r) == t2->l);           // 4 and 14: 8
  CHECK(lca(t2, t2->l->r->l, t2->r) == t2);                 // 10 and 22: 20
  CHECK(lca(t2, t2->l, t2->l->r->r) == t2->l);              // 8 and 14: 8 itself
  CHECK(lca(t2, t2->l->r->r, t2->l->r->r) == t2->l->r->r);  // 14 and 14
  CHECK(lca(nullptr, t2, t2) == nullptr);
  freeTree(t2);
}

int main(){
  test_Tree();
  test_lca();
  test_lca_more();

  cout<<checks<<" checks, "<<failures<<" failed"<<endl;
  return failures == 0 ? 0 : 1;
}
