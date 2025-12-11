#include <bits/stdc++.h>
using namespace std;

struct DSU {
    int n, components;
    vector<int> parent, sz;
    stack<pair<int, int>> history;

    DSU() {}

    DSU(int n) : n(n), components(n) {
        parent.resize(n + 1);
        sz.resize(n + 1);

        for (int i = 0; i <= n; i++) {
            make_set(i);
        }
    }   

    void make_set(int v) {
        parent[v] = v;
        sz[v] = 1;
    }

    int find_set(int v) {
        if (parent[v] == v) {
            return v;
        }
        else {
            return find_set(parent[v]);
        }

    }

    void union_set(int a, int b) {
        a = find_set(a);
        b = find_set(b);

        if (a != b) {
            if (sz[a] < sz[b]) swap(a, b);
            
            parent[b] = a;
            sz[a] += sz[b];
            history.push({a, b});
            
            components--;
        }
    }

    void rollback(int oldSize) {
        while (history.size() > oldSize) {
            auto [a, b] = history.top();
            history.pop();
            sz[a] -= sz[b];
            parent[b] = b;
            components++;
        }
    }

    bool query(int a, int b) {
        return find_set(a) == find_set(b);
    }

    int get_components() {
        return components;
    }

    int snapshot() {
        return history.size();
    }
};

struct OfflineDynamicConnectivity {
    int n, q;
    map<pair<int, int>, int> mp;
    DSU dsu;
    vector<vector<tuple<int, int, int>>> operations;
    vector<int> answer_queries;
    int t = 0;

    OfflineDynamicConnectivity(int n, int q) : n(n), q(q) {
        dsu = DSU(n);
        operations.resize(4*q + 4);
    }

    void push_to_tree(int v, int tl, int tr, int l, int r, tuple<int, int, int> operation) {
        if (l > r) {

        }
        else if (tl == l && tr == r) {
            operations[v].push_back(operation);
        }
        else {
            int tm = (tl + tr) / 2;
            push_to_tree(v*2, tl, tm, l, min(r, tm), operation);
            push_to_tree(v*2 + 1, tm + 1, tr, max(l, tm + 1), r, operation);
        }
    }

    void add(int u, int v) {  
        if (u > v) swap(u, v);      
        mp[{u, v}] = t;
        t++;
    }

    void del(int u, int v) {
        if (u > v) swap(u, v);

        int l = mp[{u, v}];
        int r = t;
        
        tuple<int, int, int> operation = {0, u, v};
        
        push_to_tree(1, 0, q, l, r, operation);
        
        mp.erase({u, v});
        t++;
    }

    void query(int u, int v) {
        int l = t;
        int r = t;

        tuple<int, int, int> operation = {1, u, v};
        push_to_tree(1, 0, q, l, r, operation);
        t++;
    }

    void query_comp_size() {
        int l = t;
        int r = t;
        tuple<int, int, int> operation = {2, -1, -1};
        push_to_tree(1, 0, q, l, r, operation);
        t++;
    }

    void go_tree(int v, int tl, int tr) {
        int snapshot = dsu.snapshot();

        for (auto [type, a, b] : operations[v]) {
            if (type == 0) { // add
                dsu.union_set(a, b);
            }
        }
        
        if (tl == tr) {
            for (auto [type, a, b] : operations[v]) {
                if (type == 1) {
                    answer_queries.push_back(dsu.query(a, b));
                }
                else if (type == 2) {
                    answer_queries.push_back(dsu.get_components());
                }
            }
        }
        else if (tl < tr) {
            int tm = (tl + tr) / 2;
            go_tree(v*2, tl, tm);
            go_tree(v*2 + 1, tm + 1, tr);
        }

        dsu.rollback(snapshot);
    }

    vector<int> answer() {
        vector<pair<int, int>> missing;

        for (auto [key, l] : mp) {
            auto [u, v] = key;
            missing.push_back({u, v});
        }

        for (auto [u, v] : missing) {
            del(u, v);
            t--;
        }
        
        go_tree(1, 0, q);
        return answer_queries;
    }
};

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int n, m, k;
    cin >> n >> m >> k;

    OfflineDynamicConnectivity data_structure(n, m + k + k + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        data_structure.add(u, v);
    }

    data_structure.query_comp_size();

    for (int i = 0; i < k; i++) {
        int type, u, v;
        cin >> type >> u >> v;

        if (type == 1) {
            data_structure.add(u, v);
        }
        else {
            data_structure.del(u, v);
        }

        data_structure.query_comp_size();
    }

    for (int num : data_structure.answer()) {
        cout << num << " ";
    }
    cout << endl;
}