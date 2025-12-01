#include <iostream>
using namespace std;

bool visited[1000];
int graph[1000][1000];
int dist[1000];
bool vis[100][100];
char grid[100][100];
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

int parent[1000];

void bfs(int n, int start) {
    int queue[1000], front = 0, rear = 0;
    queue[rear++] = start;
    visited[start] = true;
    while (front < rear) {
        int curr = queue[front++];
        cout << curr << " ";
        for (int i = 0; i < n; i++) {
            if (graph[curr][i] && !visited[i]) {
                queue[rear++] = i;
                visited[i] = true;
            }
        }
    }
}

void dfs(int u, int n) {
    visited[u] = true;
    cout << u << " ";
    for (int v = 0; v < n; v++) {
        if (graph[u][v] && !visited[v]) {
            dfs(v, n);
        }
    }
}

int find(int x) {
    if (parent[x] == x) return x;
    return parent[x] = find(parent[x]);
}

void unionSets(int x, int y) {
    x = find(x);
    y = find(y);
    if (x != y) parent[x] = y;
}

struct Edge {
    int u, v, w;
};

void dijkstra(int n, int start) {
    for (int i = 0; i < n; i++) {
        dist[i] = 9999;
        visited[i] = false;
    }
    dist[start] = 0;
    for (int count = 0; count < n; count++) {
        int u = -1, min = 9999;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[v] < min) {
                min = dist[v];
                u = v;
            }
        }
        if (u == -1) break;
        visited[u] = true;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
    for (int i = 0; i < n; i++) cout << dist[i] << " ";
}

void dfsIsland(int x, int y, int m, int n) {
    vis[x][y] = true;
    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d];
        int ny = y + dy[d];
        if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == '1' && !vis[nx][ny]) {
            dfsIsland(nx, ny, m, n);
        }
    }
}

int main() {
    int choice, n, m, start;
    cin >> choice;
    
    if (choice == 1) {
        cin >> n >> m >> start;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) graph[i][j] = 0;
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            graph[u][v] = graph[v][u] = 1;
        }
        for (int i = 0; i < n; i++) visited[i] = false;
        bfs(n, start);
    }
    
    else if (choice == 2) {
        cin >> n >> m >> start;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) graph[i][j] = 0;
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            graph[u][v] = graph[v][u] = 1;
        }
        for (int i = 0; i < n; i++) visited[i] = false;
        dfs(start, n);
    }
    
    else if (choice == 3) {
        cin >> n >> m;
        Edge edges[1000];
        for (int i = 0; i < m; i++) {
            cin >> edges[i].u >> edges[i].v >> edges[i].w;
        }
        for (int i = 0; i < n; i++) parent[i] = i;
        int total = 0;
        for (int i = 0; i < m; i++) {
            if (find(edges[i].u) != find(edges[i].v)) {
                unionSets(edges[i].u, edges[i].v);
                total += edges[i].w;
                cout << edges[i].u << " " << edges[i].v << endl;
            }
        }
        cout << total << endl;
    }
    
    else if (choice == 4) {
        cin >> n;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> graph[i][j];
            }
        }
        for (int i = 0; i < n; i++) {
            dist[i] = 9999;
            visited[i] = false;
        }
        dist[0] = 0;
        for (int count = 0; count < n; count++) {
            int u = -1, min = 9999;
            for (int v = 0; v < n; v++) {
                if (!visited[v] && dist[v] < min) {
                    min = dist[v];
                    u = v;
                }
            }
            if (u == -1) break;
            visited[u] = true;
            for (int v = 0; v < n; v++) {
                if (!visited[v] && graph[u][v] && graph[u][v] < dist[v]) {
                    dist[v] = graph[u][v];
                }
            }
        }
        int total = 0;
        for (int i = 1; i < n; i++) {
            total += dist[i];
            cout << i << " ";
        }
        cout << total << endl;
    }
    
    else if (choice == 5) {
        cin >> n >> start;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> graph[i][j];
            }
        }
        dijkstra(n, start);
    }
    
    else if (choice == 6) {
        cin >> n >> m;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) graph[i][j] = 0;
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            graph[u][v] = graph[v][u] = 1;
        }
        int components = 0;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i, n);
                components++;
            }
        }
        cout << components << endl;
    }
    
    else if (choice == 7) {
        int r, c;
        cin >> r >> c;
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                cin >> grid[i][j];
            }
        }
        int islands = 0;
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                if (grid[i][j] == '1' && !vis[i][j]) {
                    dfsIsland(i, j, r, c);
                    islands++;
                }
            }
        }
        cout << islands << endl;
    }
    return 0;
}
