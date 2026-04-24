#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAXN = 3005;
const int INF = 1e9;

int n, m;
vector<int> graph[MAXN];
int capacity[MAXN][MAXN];
int residual[MAXN][MAXN];
int parent[MAXN];

int maxFlow(int source, int sink) {
    // Initialize residual graph
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            residual[i][j] = capacity[i][j];
        }
    }
    
    int total_flow = 0;
    
    while (true) {
        memset(parent, -1, sizeof(parent));
        parent[source] = source;
        queue<int> q;
        q.push(source);
        
        bool found = false;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            
            if (u == sink) {
                found = true;
                break;
            }
            
            for (int v : graph[u]) {
                if (parent[v] == -1 && residual[u][v] > 0) {
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        
        if (!found) break;
        
        // Find minimum capacity along the path
        int path_flow = INF;
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            path_flow = min(path_flow, residual[u][v]);
        }
        
        // Update residual capacities
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            residual[u][v] -= path_flow;
            residual[v][u] += path_flow;
        }
        
        total_flow += path_flow;
    }
    
    return total_flow;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cin >> n >> m;
    
    memset(capacity, 0, sizeof(capacity));
    
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        
        // Add edge to adjacency list if not already present
        bool found_a = false, found_b = false;
        for (int v : graph[a]) {
            if (v == b) {
                found_a = true;
                break;
            }
        }
        for (int v : graph[b]) {
            if (v == a) {
                found_b = true;
                break;
            }
        }
        
        if (!found_a) graph[a].push_back(b);
        if (!found_b) graph[b].push_back(a);
        
        // Bidirectional edge with capacity 1
        capacity[a][b] = 1;
        capacity[b][a] = 1;
    }
    
    long long total_sum = 0;
    
    for (int a = 1; a <= n; a++) {
        for (int b = a + 1; b <= n; b++) {
            int flow = maxFlow(a, b);
            total_sum += flow;
        }
    }
    
    cout << total_sum << endl;
    
    return 0;
}
