#include <iostream>
#include <string>

using namespace std;

const int V = 11;           // Số lượng đỉnh
const int INF = 999999;     // Vô cực (không có đường đi)

string nodes[V] = {
    "Ha Noi", "Son Tay", "Hoa Binh", "Phu Ly", 
    "Hung Yen", "Hai Duong", "Hai Phong", "Bac Ninh", 
    "Thai Nguyen", "Bac Giang", "Uong Bi"
};

struct Edge {
    int u, v, weight;
};

// Hàm tìm và in đường đi ngắn nhất
void dijkstra(int graph[V][V], int start, int target) {
    int distance[V];
    bool visited[V];
    int trace[V];

    for (int i = 0; i < V; i++) {
        distance[i] = INF;
        visited[i] = false;
        trace[i] = -1;
    }
    
    distance[start] = 0;

    for (int count = 0; count < V - 1; count++) {
        int min_distance = INF;
        int u = -1;
        
        for (int i = 0; i < V; i++) {
            if (!visited[i] && distance[i] <= min_distance) {
                min_distance = distance[i];
                u = i;
            }
        }

        if (u == -1) break; 
        
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] > 0 && distance[u] != INF && distance[u] + graph[u][v] < distance[v]) {
                distance[v] = distance[u] + graph[u][v];
                trace[v] = u;
            }
        }
    }

    cout << "Tu: [" << nodes[start] << "] toi [" << nodes[target] << "]\n";

    if (distance[target] == INF) {
        cout << "Khong ton tai duong di!\n";
        return;
    }

    cout << "- Khoang cach ngan nhat: " << distance[target] << " (don vi)\n";
    
    int path[V];
    int pathLen = 0;
    int current = target;
    
    while (current != -1) {
        path[pathLen] = current;
        pathLen++;
        current = trace[current];
    }

    cout << "- Lo trinh di: ";
    for (int i = pathLen - 1; i >= 0; i--) {
        cout << nodes[path[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n\n";
}

// Thuật toán PRIM tìm cây khung nhỏ nhất
int minKey(int key[], bool mstSet[]) {
    int min = INF, min_index = -1;
    for (int v = 0; v < V; v++)
        if (mstSet[v] == false && key[v] < min)
            min = key[v], min_index = v;
    return min_index;
}

void primMST(int graph[V][V]) {
    int parent[V]; 
    int key[V];    
    bool mstSet[V]; 

    for (int i = 0; i < V; i++) {
        key[i] = INF;
        mstSet[i] = false;
    }

    key[0] = 0;     
    parent[0] = -1; 

    for (int count = 0; count < V - 1; count++) {
        int u = minKey(key, mstSet);
        if(u == -1) break;
        mstSet[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] && mstSet[v] == false && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    int mstMatrix[V][V] = {0};
    int totalWeight = 0;
    
    cout << "Danh sach cac canh cua cay khung:\n";
    for (int i = 1; i < V; i++) {
        if (parent[i] != -1) {
            cout << nodes[parent[i]] << " - " << nodes[i] << " (Trong so: " << graph[i][parent[i]] << ")\n";
            mstMatrix[parent[i]][i] = 1;
            mstMatrix[i][parent[i]] = 1;
            totalWeight += graph[i][parent[i]];
        }
    }
    cout << "-> Tong chi phi MST: " << totalWeight << "\n";
}

// Thuật toán KRUSKAL tìm cây khung nhỏ nhất
int findRoot(int parent[], int i) {
    if (parent[i] == i) return i;
    return findRoot(parent, parent[i]);
}

void unionSet(int parent[], int rank[], int x, int y) {
    int xroot = findRoot(parent, x);
    int yroot = findRoot(parent, y);
    if (rank[xroot] < rank[yroot]) parent[xroot] = yroot;
    else if (rank[xroot] > rank[yroot]) parent[yroot] = xroot;
    else { parent[yroot] = xroot; rank[xroot]++; }
}

void kruskalMST(Edge edges[], int E) {
    for (int i = 0; i < E - 1; i++) {
        for (int j = 0; j < E - i - 1; j++) {
            if (edges[j].weight > edges[j+1].weight) {
                Edge temp = edges[j]; edges[j] = edges[j+1]; edges[j+1] = temp;
            }
        }
    }

    int parent[V], rank[V];
    for (int v = 0; v < V; v++) { parent[v] = v; rank[v] = 0; }

    int e = 0, i = 0, totalWeight = 0;
    
    while (e < V - 1 && i < E) {
        Edge next_edge = edges[i++];
        int x = findRoot(parent, next_edge.u);
        int y = findRoot(parent, next_edge.v);

        if (x != y) {
            cout << nodes[next_edge.u] << " - " << nodes[next_edge.v] << " (D" << next_edge.weight << ")\n";
            totalWeight += next_edge.weight;
            unionSet(parent, rank, x, y);
            e++;
        }
    }
    cout << "=> Tong chi phi MST (Kruskal): " << totalWeight << "\n";
}

int main() {
    // Khởi tạo ma trận (tất cả bằng 0)
    int graph[V][V] = {0}; 

    // Khai báo các cạnh theo cấu trúc: {đỉnh_u, đỉnh_v, trọng_số_khoảng_cách}
    Edge edges[] = {
        {0, 5, 1}, {5, 4, 2}, {4, 3, 3}, {3, 0, 4}, {0, 2, 5}, {0, 1, 6},
        {0, 8, 7}, {0, 7, 8}, {7, 9, 9}, {9, 10, 10}, {7, 10, 11}, {10, 6, 12},
        {6, 5, 13} 
    };
    
    int numEdges = sizeof(edges) / sizeof(edges[0]);

    for (int i = 0; i < numEdges; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int weight = edges[i].weight;
        
        graph[u][v] = weight;
        graph[v][u] = weight; 
    }

    cout << "TIM DUONG DI NGAN NHAT GIUA 2 TINH THANH (DIJKSTRA)\n\n";

    // Test Case: Từ Hà Nội (0) đến Hải Phòng (6)
    dijkstra(graph, 0, 6);

    cout << "TIM CAY KHUNG NHO NHAT (PRIM)\n";
    primMST(graph);
    cout << "\n";

    cout << "TIM CAY KHUNG NHO NHAT (KRUSKAL)\n";
    kruskalMST(edges, numEdges);
    cout << "\n";

    return 0;
}