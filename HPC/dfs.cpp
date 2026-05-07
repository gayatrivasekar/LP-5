#include <iostream>
#include <vector>
#include <stack>
#include <omp.h>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

public:
    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u); // undirected graph
    }

    void parallelDFS(int start) {
        vector<bool> visited(V, false);
        stack<int> s;

        s.push(start);

        #pragma omp parallel
        {
            while (true) {
                int node = -1;

                // Safe stack access
                #pragma omp critical
                {
                    if (!s.empty()) {
                        node = s.top();
                        s.pop();
                    }
                }

                if (node == -1) break;

                bool alreadyVisited;

                // Check + mark visited safely
                #pragma omp critical
                {
                    alreadyVisited = visited[node];
                    if (!visited[node]) {
                        visited[node] = true;
                    }
                }

                if (!alreadyVisited) {

                    // Print node
                    #pragma omp critical
                    cout << "Visited " << node
                         << " by thread "
                         << omp_get_thread_num() << endl;

                    // Push neighbors
                    for (int neighbor : adj[node]) {
                        #pragma omp critical
                        {
                            if (!visited[neighbor]) {
                                s.push(neighbor);
                            }
                        }
                    }
                }
            }
        }
    }
};

int main() {
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V);

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;

        if (u >= 0 && u < V && v >= 0 && v < V)
            g.addEdge(u, v);
        else
            cout << "Invalid edge! Try again.\n";
    }

    int start;
    cout << "Enter starting node: ";
    cin >> start;

    cout << "\nParallel DFS Traversal:\n";
    g.parallelDFS(start);

    return 0;
}