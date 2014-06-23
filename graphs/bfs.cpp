// Breadth-first search on an undirected graph, as self-checking tests
// Visits every vertex reachable from a start vertex, nearest first, and prints them in order.
// Input: none. Output: a line for every failed check, then a summary.

#include <iostream>
#include <sstream>
#include <queue>
#include <vector>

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

// ---------- graph being tested ----------

// An undirected graph with vertices numbered 1 to n, stored as a table:
// connected[u][v] is true when there is an edge between u and v.
class Graph {
public:
  // a graph needs at least 2 vertices
  Graph(int size = 2): n(size < 2 ? 2 : size), connected(n + 1, vector<bool>(n + 1, false)) {}

  bool isConnected(int u, int v) { return connected[u][v]; }

  void addEdge(int u, int v) { connected[u][v] = connected[v][u] = true; }

  // Prints every vertex reachable from s, nearest first.
  // The queue holds vertices found but not yet visited. A vertex is
  // marked as found when it joins the queue, so it joins only once.
  void BFS(int s) {
    vector<bool> found(n + 1, false);
    queue<int> waiting;
    waiting.push(s);
    found[s] = true;
    cout << "Breadth first Search starting from vertex " << s << " : " << endl;
    while (!waiting.empty()) {
      int v = waiting.front();
      waiting.pop();
      cout << v << " ";
      for (int w = 1; w <= n; ++w)
        if (connected[v][w] && !found[w]) {
          found[w] = true;
          waiting.push(w);
        }
    }
    cout << endl;
  }

private:
  int n;
  vector<vector<bool>> connected;
};

// ---------- tests ----------

// the graph from the old main: 12 vertices, 8 to 12 have no edges
//   1 - 2     3 - 6
//   1 - 3     4 - 7
//   2 - 4     5 - 6
//   3 - 4     5 - 7
void addEdges(Graph& g){
    g.addEdge(1, 2); g.addEdge(1, 3);
    g.addEdge(2, 4); g.addEdge(3, 4);
    g.addEdge(3, 6); g.addEdge(4 ,7);
    g.addEdge(5, 6); g.addEdge(5, 7);
}

void test_edges(){
    Graph g(12);
    addEdges(g);
    CHECK(g.isConnected(1, 2));
    CHECK(g.isConnected(2, 1));   // edges go both ways
    CHECK(!g.isConnected(1, 4));
    Graph small(1);               // fewer than 2 vertices: 2
    small.addEdge(1, 2);
    CHECK(small.isConnected(2, 1));
}

void test_bfs(){
    Graph g(12);
    addEdges(g);
    CHECK(printed([&]{ g.BFS(1); }) ==
          "Breadth first Search starting from vertex 1 : \n1 2 3 4 6 7 5 \n");
    CHECK(printed([&]{ g.BFS(5); }) ==
          "Breadth first Search starting from vertex 5 : \n5 6 7 3 4 1 2 \n");
    CHECK(printed([&]{ g.BFS(8); }) ==
          "Breadth first Search starting from vertex 8 : \n8 \n");   // no edges
}

int main() {
    test_edges();
    test_bfs();

    cout<<checks<<" checks, "<<failures<<" failed"<<endl;
    return failures == 0 ? 0 : 1;
}
