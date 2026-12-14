#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int MAXM = 200005;

struct BB{
	int u,v,w;
};
vector<BB> edges;

bool com(BB a,BB b){
	return a.w > b.w;
}

int parent[MAXN];
int n, m;

//并查集 
int find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

long long kruskal(){
    for (int i = 1; i <= n; i++) parent[i] = i;
    
    long long total = 0;
    int edges_used = 1;
    
    for (int i = 0; i < m; i++){
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;
        
        int root_u = find(u);
        int root_v = find(v);
        
        if (root_u != root_v) {
            parent[root_v] = root_u;
            total += w;
            edges_used++;
            if (edges_used == n) break;
        }
    }
    
    if (edges_used != n) return -1; // 图不连通
    return total;
}

int main() {
    cin >> n >> m;
    edges.resize(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    sort(edges.begin(),edges.end(),com);
    cout << kruskal() << endl;
    return 0;
}
