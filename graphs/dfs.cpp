// Depth-first search of a directed graph, as self-checking tests
// Prints the vertices reachable from a start vertex, in depth-first order. Based on GeeksforGeeks DFS.
// Input: none. Output: a line for every failed check, then a summary.

#include<iostream>
#include <list>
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

// runs f and returns what it printed instead of printing it
template<class F> string printed(F f){
  stringstream out;
  streambuf* old = cout.rdbuf(out.rdbuf());
  f();
  cout.rdbuf(old);
  return out.str();
}

// ---------- functions being tested ----------
 // Graph class represents a directed graph using adjacency list representation
 class Graph{
	int V;    // No. of vertices
	list<int> *adj;    // Pointer to an array containing adjacency lists
	void DFSUtil(int v, bool visited[]);  // A function used by DFS
 public:
	Graph(int V);   // Constructor
	void addEdge(int v, int w);   // function to add an edge to graph
	void DFS(int v);    // DFS traversal of the vertices reachable from v
 };
 
 Graph::Graph(int V){
	this->V = V;
	adj = new list<int>[V];
 }
 
 void Graph::addEdge(int v, int w){
	adj[v].push_back(w); // Add w to v’s list.
 }
 
 void Graph::DFSUtil(int v, bool visited[]){
	// Mark the current node as visited and print it
	visited[v] = true;
	cout << v << " ";
 
	// Recur for all the vertices adjacent to this vertex
	list<int>::iterator i;
	for(i = adj[v].begin(); i != adj[v].end(); ++i)
		if(!visited[*i])
			DFSUtil(*i, visited);
 }
 
 // DFS traversal of the vertices reachable from v. It uses recursive DFSUtil()
 void Graph::DFS(int v){
	 // Mark all the vertices as not visited
	bool *visited = new bool[V];
	for(int i = 0; i < V; i++)
		visited[i] = false;
 
	// Call the recursive helper function to print DFS traversal
	DFSUtil(v, visited);
	delete[] visited;
 }

// ---------- tests ----------

// the old main: from 2, then 0, 1 (2 is already visited), then 3
void test_DFS(){
	CHECK(printed([&]{
 // Create a graph given in the above diagram
	Graph g(4);
	g.addEdge(0, 1);
	g.addEdge(0, 2);
	g.addEdge(1, 2);
	g.addEdge(2, 0);
	g.addEdge(2, 3);
	g.addEdge(3, 3);
 
	cout << "Following is Depth First Traversal (starting from vertex 2) \n";
	g.DFS(2);
	}) == "Following is Depth First Traversal (starting from vertex 2) \n2 0 1 3 ");
}

void test_DFS_other_starts(){
	Graph g(4);
	g.addEdge(0, 1);
	g.addEdge(0, 2);
	g.addEdge(1, 2);
	g.addEdge(2, 0);
	g.addEdge(2, 3);
	g.addEdge(3, 3);
	CHECK(printed([&]{ g.DFS(0); }) == "0 1 2 3 ");
	CHECK(printed([&]{ g.DFS(3); }) == "3 ");
}

// vertices that can't be reached from the start are not printed
void test_DFS_unreachable(){
	Graph g(5);
	g.addEdge(0, 1);
	g.addEdge(3, 4);
	g.addEdge(4, 0);
	CHECK(printed([&]{ g.DFS(0); }) == "0 1 ");
	CHECK(printed([&]{ g.DFS(3); }) == "3 4 0 1 ");
	CHECK(printed([&]{ g.DFS(2); }) == "2 ");
}

int main(){
	test_DFS();
	test_DFS_other_starts();
	test_DFS_unreachable();

	cout<<checks<<" checks, "<<failures<<" failed"<<endl;
	return failures == 0 ? 0 : 1;
}
