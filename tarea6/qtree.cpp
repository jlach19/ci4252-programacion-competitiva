/*
 * Tenemos un arbol de n nodos con n - 1 aristas ponderadas y debemos
 * responder instrucciones de dos tipos hasta recibir "DONE":
 * - CHANGE i ti: actualiza el costo de la i-esima arista a ti.
 * - QUERY a b: consulta el costo maximo de una arista en el camino entre a y b.
 *
 * Lo que vamos hacer es enraizar el arbol en el nodo 1 y asignamos el peso de cada arista a su
 * nodo hijo mas profundo. Usamos Heavy-Light Decomposition (HLD) junto con un
 * Segment Tree de maximos para actualizar aristas y consultar caminos
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <utility>

using namespace std;

struct Arista {
    int u, v, costo;
};

int tam;
vector<vector<pair<int, int>>> grafo; // {vecino, indice_arista}
vector<Arista> aristas;

vector<int> padre, prof, tam_sub, hijo_pesado, arista_padre;
vector<int> cabeza, pos_base, nodo_en_arista;
vector<int> seg;
int tiempo;

// Calcula padre, profundidad, tamano de subarbol e hijo pesado de cada nodo
int dfs_tam(int nodo, int p, int d) {
    padre[nodo] = p;
    prof[nodo] = d;
    tam_sub[nodo] = 1;
    int max_sub = 0;

    for (auto [vec, id] : grafo[nodo]) {
        if (vec == p) continue;
        arista_padre[vec] = id;
        int sub = dfs_tam(vec, nodo, d + 1);
        tam_sub[nodo] += sub;
        if (sub > max_sub) {
            max_sub = sub;
            hijo_pesado[nodo] = vec;
        }
    }
    return tam_sub[nodo];
}

// Descompone el arbol en cadenas pesadas y asigna posiciones para el Segment Tree
void dfs_hld(int nodo, int cab) {
    cabeza[nodo] = cab;
    pos_base[nodo] = tiempo++;
    if (nodo != 1) {
        // Cada arista se representa en su nodo hijo mas profundo
        nodo_en_arista[arista_padre[nodo]] = nodo;
    }

    if (hijo_pesado[nodo] != 0) {
        dfs_hld(hijo_pesado[nodo], cab);
    }

    for (auto [vec, id] : grafo[nodo]) {
        if (vec != padre[nodo] && vec != hijo_pesado[nodo]) {
            dfs_hld(vec, vec);
        }
    }
}

// Segment Tree de maximos sobre el arreglo base del HLD
void seg_actualizar(int idx, int ini, int fin, int pos, int val) {
    if (ini == fin) {
        seg[idx] = val;
        return;
    }
    int mid = (ini + fin) / 2;
    if (pos <= mid) {
        seg_actualizar(idx * 2, ini, mid, pos, val);
    } else {
        seg_actualizar(idx * 2 + 1, mid + 1, fin, pos, val);
    }
    seg[idx] = max(seg[idx * 2], seg[idx * 2 + 1]);
}

int seg_consulta(int idx, int ini, int fin, int l, int r) {
    if (l > fin || r < ini) return 0;
    if (l <= ini && fin <= r) return seg[idx];
    int mid = (ini + fin) / 2;
    return max(
        seg_consulta(idx * 2, ini, mid, l, r),
        seg_consulta(idx * 2 + 1, mid + 1, fin, l, r)
    );
}

// Consulta el costo maximo en el camino de a a b subiendo por cadenas pesadas
int consultar_camino(int a, int b) {
    int res = 0;
    while (cabeza[a] != cabeza[b]) {
        if (prof[cabeza[a]] < prof[cabeza[b]]) {
            swap(a, b);
        }
        res = max(res, seg_consulta(1, 0, tam - 1, pos_base[cabeza[a]], pos_base[a]));
        a = padre[cabeza[a]];
    }
    if (a == b) return res;
    if (prof[a] > prof[b]) swap(a, b);
    // +1 para excluir la arista que sube desde el LCA
    res = max(res, seg_consulta(1, 0, tam - 1, pos_base[a] + 1, pos_base[b]));
    return res;
}

void resolver() {
    if (!(cin >> tam)) return;

    grafo.assign(tam + 1, {});
    aristas.assign(tam, {0, 0, 0});

    // Carga los costos iniciales de cada arista en el Segment Tree
    for (int i = 1; i <= tam - 1; ++i) {
        int u, v, costo;
        cin >> u >> v >> costo;
        aristas[i] = {u, v, costo};
        grafo[u].push_back({v, i});
        grafo[v].push_back({u, i});
    }

    padre.assign(tam + 1, 0);
    prof.assign(tam + 1, 0);
    tam_sub.assign(tam + 1, 0);
    hijo_pesado.assign(tam + 1, 0);
    arista_padre.assign(tam + 1, 0);
    cabeza.assign(tam + 1, 0);
    pos_base.assign(tam + 1, 0);
    nodo_en_arista.assign(tam, 0);
    seg.assign(4 * tam + 5, 0);
    tiempo = 0;

    dfs_tam(1, 0, 0);
    dfs_hld(1, 1);

    // Carga los costos iniciales de cada arista en el Segment Tree
    for (int i = 1; i <= tam - 1; ++i) {
        int hijo = nodo_en_arista[i];
        seg_actualizar(1, 0, tam - 1, pos_base[hijo], aristas[i].costo);
    }

    string op;
    while (cin >> op && op != "DONE") {
        if (op == "CHANGE") {
            int id_arista, nuevo_costo;
            cin >> id_arista >> nuevo_costo;
            int hijo = nodo_en_arista[id_arista];
            seg_actualizar(1, 0, tam - 1, pos_base[hijo], nuevo_costo);
        } else if (op == "QUERY") {
            int a, b;
            cin >> a >> b;
            cout << consultar_camino(a, b) << "\n";
        }
    }
}

int main() {
    int casos;
    if (cin >> casos) {
        while (casos--) {
            resolver();
        }
    }

    return 0;
}
