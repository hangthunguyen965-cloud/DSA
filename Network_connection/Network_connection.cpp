#include <iostream>
#include <fstream>
using namespace std;
 
const int MAX_VERTICES = 26;
 
struct Graph {
    int vertexCount;
    int edgeCount;
    int matrix[MAX_VERTICES][MAX_VERTICES]; // ma tran ke
    int adjList[MAX_VERTICES][MAX_VERTICES]; // danh sach ke
    int adjCount[MAX_VERTICES];              // so dinh ke = bac
};
 
// Doi chi so thanh ten dinh (0 -> A)
char vertexName(int index) {
    return 'A' + index;
}
 
// Dung danh sach ke tu ma tran ke, duyet theo thu tu A-F
void buildAdjList(Graph &g) {
    for (int i = 0; i < g.vertexCount; i++) {
        g.adjCount[i] = 0;
        for (int j = 0; j < g.vertexCount; j++) {
            if (g.matrix[i][j] == 1) {
                g.adjList[i][g.adjCount[i]++] = j;
            }
        }
    }
}
 
// Doc tep mang.txt, tra ve false neu loi
bool readGraph(const char *fileName, Graph &g) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Loi: khong mo duoc tep " << fileName << endl;
        return false;
    }
    file >> g.vertexCount >> g.edgeCount;
    if (g.vertexCount <= 0 || g.vertexCount > MAX_VERTICES) {
        cout << "Loi: so dinh khong hop le" << endl;
        return false;
    }
    for (int i = 0; i < g.vertexCount; i++)
        for (int j = 0; j < g.vertexCount; j++)
            g.matrix[i][j] = 0;
 
    for (int k = 0; k < g.edgeCount; k++) {
        char a, b;
        file >> a >> b;
        int u = a - 'A';
        int v = b - 'A';
        if (u < 0 || u >= g.vertexCount || v < 0 || v >= g.vertexCount) {
            cout << "Loi: dinh khong hop le o dong " << k + 2 << endl;
            return false;
        }
        g.matrix[u][v] = 1; // lien ket hai chieu
        g.matrix[v][u] = 1;
    }
    buildAdjList(g);
    return true;
}
 
void    printMatrix(const Graph &g) {
    cout << "  ";
    for (int j = 0; j < g.vertexCount; j++) cout << vertexName(j) << " ";
    cout << endl;
    for (int i = 0; i < g.vertexCount; i++) {
        cout << vertexName(i) << " ";
        for (int j = 0; j < g.vertexCount; j++) cout << g.matrix[i][j] << " ";
        cout << endl;
    }
}
 
void printAdjList(const Graph &g) {
    for (int i = 0; i < g.vertexCount; i++) {
        cout << vertexName(i) << ": ";
        for (int k = 0; k < g.adjCount[i]; k++)
            cout << vertexName(g.adjList[i][k]) << " ";
        cout << endl;
    }
}
 
void printDegrees(const Graph &g) {
    for (int i = 0; i < g.vertexCount; i++)
        cout << "Bac cua " << vertexName(i) << " = " << g.adjCount[i] << endl;
}
 
// BFS dung hang doi bang mang, in bang hang doi tung buoc
void bfs(const Graph &g, int start) {
    bool visited[MAX_VERTICES] = {false};
    int queue[MAX_VERTICES];
    int head = 0, tail = 0;
    int step = 1;
 
    queue[tail++] = start;
    visited[start] = true;
 
    cout << "Buoc | Lay ra | Hang doi sau khi them" << endl;
    while (head < tail) {
        int u = queue[head++];
        for (int k = 0; k < g.adjCount[u]; k++) {
            int v = g.adjList[u][k];
            if (!visited[v]) {
                visited[v] = true;
                queue[tail++] = v;
            }
        }
        cout << step++ << "    | " << vertexName(u) << "      | ";
        for (int i = head; i < tail; i++) cout << vertexName(queue[i]) << " ";
        cout << endl;
    }
    // Thu tu lay ra cung chinh la thu tu dinh duoc them vao hang doi
    cout << "Thu tu BFS: ";
    for (int i = 0; i < tail; i++) cout << vertexName(queue[i]) << " ";
    cout << endl;
}
 
// DFS de quy
void dfsVisit(const Graph &g, int u, bool visited[]) {
    visited[u] = true;
    cout << vertexName(u) << " ";
    for (int k = 0; k < g.adjCount[u]; k++) {
        int v = g.adjList[u][k];
        if (!visited[v]) dfsVisit(g, v, visited);
    }
}
 
void dfs(const Graph &g, int start) {
    bool visited[MAX_VERTICES] = {false};
    cout << "Thu tu DFS: ";
    dfsVisit(g, start, visited);
    cout << endl;
}
 
// Danh nhan thanh phan lien thong bang DFS
void labelComponent(const Graph &g, int u, int id, int label[]) {
    label[u] = id;
    for (int k = 0; k < g.adjCount[u]; k++) {
        int v = g.adjList[u][k];
        if (label[v] == -1) labelComponent(g, v, id, label);
    }
}
 
// In cac thanh phan lien thong, tra ve so thanh phan
int printComponents(const Graph &g) {
    int label[MAX_VERTICES];
    int count = 0;
    for (int i = 0; i < g.vertexCount; i++) label[i] = -1;
    for (int i = 0; i < g.vertexCount; i++) {
        if (label[i] == -1) {
            labelComponent(g, i, count, label);
            count++;
        }
    }
    for (int id = 0; id < count; id++) {
        cout << "Thanh phan " << id + 1 << ": { ";
        for (int v = 0; v < g.vertexCount; v++)
            if (label[v] == id) cout << vertexName(v) << " ";
        cout << "}" << endl;
    }
    return count;
}
 
// Xoa lien ket u-v (mo phong su co), tra ve false neu khong ton tai
bool removeEdge(Graph &g, int u, int v) {
    if (g.matrix[u][v] == 0) return false;
    g.matrix[u][v] = 0;
    g.matrix[v][u] = 0;
    g.edgeCount--;
    buildAdjList(g);
    return true;
}
 
int main() {
    Graph g;
    if (!readGraph("Network_connection.txt", g)) return 1;
 
    cout << "=== 1. MA TRAN KE ===" << endl;
    printMatrix(g);
    cout << "\n=== DANH SACH KE ===" << endl;
    printAdjList(g);
    cout << "\n=== BAC TUNG DINH ===" << endl;
    printDegrees(g);
 
    cout << "\n=== 2. BFS TU A ===" << endl;
    bfs(g, 0);
    cout << "\n=== DFS TU A ===" << endl;
    dfs(g, 0);
 
    cout << "\n=== 3. KIEM TRA LIEN THONG ===" << endl;
    int count = printComponents(g);
    if (count == 1) cout << "Mang lien thong" << endl;
    else cout << "Mang khong lien thong" << endl;
 
    cout << "\n=== MO PHONG SU CO MAT LIEN KET D-E ===" << endl;
    Graph broken = g; // sao chep de giu nguyen do thi goc
    if (!removeEdge(broken, 3, 4)) {
        cout << "Khong co lien ket D-E" << endl;
        return 1;
    }
    count = printComponents(broken);
    cout << "So thanh phan lien thong: " << count << endl;
    if (count > 1) cout << "Mang bi chia cat, D-E la diem gian doan" << endl;
 
    return 0;
}