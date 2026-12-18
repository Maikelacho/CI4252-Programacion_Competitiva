#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

const int MAXN = 10005;

struct Arista {
    int destino;
    int peso;
    int id;
};

vector<Arista> grafo[MAXN];
int padre[MAXN], profundidad[MAXN], tam[MAXN], hijo_pesado[MAXN];
int cabeza[MAXN], pos[MAXN], peso_nodo[MAXN], arista_a_nodo[MAXN];
int pos_actual;

int seg[2 * MAXN];
int n_nodos;

void construir_st() {
    for (int i = n_nodos - 1; i > 0; i--) {
        seg[i] = max(seg[i * 2], seg[i * 2 + 1]);
    }
}

void actualizar_st(int p, int valor) {
    p += n_nodos;
    seg[p] = valor;
    for (p /= 2; p > 0; p /= 2) {
        seg[p] = max(seg[p * 2], seg[p * 2 + 1]);
    }
}

int consultar_st(int l, int r) {
    int res = 0;
    l += n_nodos;
    r += n_nodos + 1;
    while (l < r) {
        if (l % 2 == 1) res = max(res, seg[l++]);
        if (r % 2 == 1) res = max(res, seg[--r]);
        l /= 2;
        r /= 2;
    }
    return res;
}

void dfs_tam(int u, int p, int d) {
    padre[u] = p;
    profundidad[u] = d;
    tam[u] = 1;
    hijo_pesado[u] = -1;
    int max_tam = 0;

    for (const auto& e : grafo[u]) {
        if (e.destino == p) continue;
        arista_a_nodo[e.id] = e.destino;
        peso_nodo[e.destino] = e.peso;
        dfs_tam(e.destino, u, d + 1);
        tam[u] += tam[e.destino];
        if (tam[e.destino] > max_tam) {
            max_tam = tam[e.destino];
            hijo_pesado[u] = e.destino;
        }
    }
}

void dfs_hld(int u, int c) {
    cabeza[u] = c;
    pos[u] = pos_actual++;
    seg[n_nodos + pos[u]] = peso_nodo[u];

    if (hijo_pesado[u] != -1) {
        dfs_hld(hijo_pesado[u], c);
    }

    for (const auto& e : grafo[u]) {
        if (e.destino != padre[u] && e.destino != hijo_pesado[u]) {
            dfs_hld(e.destino, e.destino);
        }
    }
}

int consultar_camino(int a, int b) {
    int res = 0;
    while (cabeza[a] != cabeza[b]) {
        if (profundidad[cabeza[a]] < profundidad[cabeza[b]]) {
            swap(a, b);
        }
        res = max(res, consultar_st(pos[cabeza[a]], pos[a]));
        a = padre[cabeza[a]];
    }
    if (a == b) return res;
    if (profundidad[a] > profundidad[b]) {
        swap(a, b);
    }
    res = max(res, consultar_st(pos[a] + 1, pos[b]));
    return res;
}

void resolver() {
    cin >> n_nodos;

    for (int i = 1; i <= n_nodos; i++) {
        grafo[i].clear();
    }

    for (int i = 1; i < n_nodos; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        grafo[u].push_back({v, w, i});
        grafo[v].push_back({u, w, i});
    }

    pos_actual = 0;
    peso_nodo[1] = 0;
    dfs_tam(1, 0, 0);
    dfs_hld(1, 1);
    construir_st();

    string comando;
    while (cin >> comando && comando != "DONE") {
        if (comando == "QUERY") {
            int a, b;
            cin >> a >> b;
            cout << consultar_camino(a, b) << "\n";
        } else if (comando == "CHANGE") {
            int i, ti;
            cin >> i >> ti;
            int nodo = arista_a_nodo[i];
            actualizar_st(pos[nodo], ti);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (cin >> t) {
        while (t--) {
            resolver();
        }
    }
    return 0;
}