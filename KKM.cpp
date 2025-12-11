#include <bits/stdc++.h>
using namespace std;

const int C = 3;

typedef long long T;
struct SplayTree{
	struct Node{
		int ch[2]={0, 0},p=0;
		T val=0,path=0,sz=1; // values for path
		
		vector<long long> val_bins, sub_bins, virt_bins;
		
		T sub=0,vir=0,ssz=0,vsz=0; // values for subtree
		bool flip=0; // values for lazy		
	};

	vector<Node> ns;
	int l1, l2;

	SplayTree(int n, int l1, int l2) : ns(n+1), l1(l1), l2(l2) {
		for (int i = 0; i < n + 1; i++) {
			ns[i].val_bins.assign(l1*l2, 0);
			ns[i].sub_bins.assign(l1*l2, 0);
			ns[i].virt_bins.assign(l1*l2, 0);
		}
	}

	T path(int u){return (u?ns[u].path:0);}
	T size(int u){return (u?ns[u].sz:0);}
	T subsize(int u){return (u?ns[u].ssz:0);}
	T subsum(int u){return (u?ns[u].sub:0);}
	T subsubsum(int u, int i, int j){return (u?ns[u].sub_bins[i*l2 + j]:0);}

	void push(int x){
		if(!x)return;
		int l=ns[x].ch[0],r=ns[x].ch[1];
		if(ns[x].flip){
			ns[l].flip^=1,ns[r].flip^=1;
			swap(ns[x].ch[0], ns[x].ch[1]); 
			// if the operation is like a segment tree
			// check swap the values
			ns[x].flip=0;
		}
	}
	
	void pull(int x){
		int l=ns[x].ch[0],r=ns[x].ch[1];
		push(l);push(r); 

		ns[x].sz=size(l)+size(r)+1;
		ns[x].path=path(l)+path(r)+ns[x].val;

		ns[x].sub=ns[x].vir+subsum(l)+subsum(r)+ns[x].val;
		ns[x].ssz=ns[x].vsz+subsize(l)+subsize(r)+1;
		
		for (int i = 0; i < l1; i++) {
			for (int j = 0; j < l2; j++) {
				ns[x].sub_bins[i*l2 + j] = ns[x].virt_bins[i*l2 + j] ^ subsubsum(l, i, j) ^ subsubsum(r, i, j) ^ ns[x].val_bins[i*l2 + j];
			}
		}
	}

	void set(int x, int d, int y){ns[x].ch[d]=y;ns[y].p=x;pull(x);}
	void splay(int x){ 
		auto dir=[&](int x){
			int p=ns[x].p;if(!p)return -1;
			return ns[p].ch[0]==x?0:ns[p].ch[1]==x?1:-1;
		};
		auto rotate=[&](int x){
			int y=ns[x].p,z=ns[y].p,dx=dir(x),dy=dir(y);
			set(y,dx,ns[x].ch[!dx]); 
			set(x,!dx,y);
			if(~dy)set(z,dy,x); 
			ns[x].p=z;
		};
		for(push(x);~dir(x);){
			int y=ns[x].p, z=ns[y].p;
			push(z);push(y);push(x);
			int dx=dir(x),dy=dir(y);
			if(~dy)rotate(dx!=dy?x:y);
			rotate(x);
		}
	}
};

struct LinkCut:SplayTree{ // 1-indexed 
	LinkCut():SplayTree(1, 1, 1){}
	LinkCut(int n, int l1, int l2):SplayTree(n, l1, l2){}

	int root(int u){
		access(u);splay(u);push(u);
		while(ns[u].ch[0]){u=ns[u].ch[0];push(u);}
		return splay(u),u;
	}

	// return the parent of u
	int parent(int u){
		access(u);splay(u);push(u);
		u=ns[u].ch[0];push(u);
		while(ns[u].ch[1]){u=ns[u].ch[1];push(u);}
		return splay(u),u;
	}

	int access(int x){
		int u=x,v=0;
		for(;u;v=u,u=ns[u].p){
			splay(u); 
			int& ov=ns[u].ch[1];
			ns[u].vir+=ns[ov].sub;
			ns[u].vsz+=ns[ov].ssz;
			ns[u].vir-=ns[v].sub;
			ns[u].vsz-=ns[v].ssz;

    		for(int k=0; k<l1*l2; ++k) {
				ns[u].virt_bins[k] ^= ns[ov].sub_bins[k];
				ns[u].virt_bins[k] ^= ns[v].sub_bins[k];  
			}

			ov=v;pull(u);
		}
		return splay(x),v;
	}

	// reroot the tree with x as root
	void reroot(int x){ 
		access(x);ns[x].flip^=1;push(x); 
	}
	
	// create a edge u->v, u is the child of v
	void link(int u, int v){ 
		reroot(u);
		access(v); 
		ns[v].vir+=ns[u].sub;
		ns[v].vsz+=ns[u].ssz;

		for (int i = 0; i < l1; i++) {
			for (int j = 0; j < l2; j++) {
				ns[v].virt_bins[i*l2+j] ^= ns[u].sub_bins[i*l2+j];
			}
		}

		ns[u].p=v;pull(v);
	}
	
	// delete the edge u->v, u is the child of v
	void cut(int u, int v){
		int r=root(u);
		reroot(u);
		access(v);
		ns[v].ch[0]=ns[u].p=0;pull(v);
		reroot(r);
	}

	// delete the edge u->parent(u)
	void cut(int u){ 
		access(u);
		ns[ns[u].ch[0]].p=0;
		ns[u].ch[0]=0;pull(u);
	}
	
	int lca(int u, int v){ 
		if(root(u)!=root(v))return -1;
		access(u);return access(v);
	}

	int depth(int u){
		int r=root(u);
		reroot(r);
		access(u);splay(u);push(u);
		return ns[u].sz-1;
	}

	T path(int u, int v){
		int r=root(u);
		reroot(u);access(v);pull(v);
		T ans=ns[v].path;
		return reroot(r),ans;
	}
	
	void set(int u, T val){
		access(u);
		ns[u].val=val;
		pull(u);
	}

	void set_label(int u, int i, int j, T val) {
		access(u);
		ns[u].val_bins[i*l2+j] = val;
		pull(u);
	}

	// update the value of the nodes in the path u->v with += val
	void upd(int u, int v, T val){
		int r=root(u);
		reroot(u);access(v);splay(v);
		// change only the lazy
		// ns[v].val+=val;
		reroot(r);
	}

	T comp_edge_size(int u){return ns[root(u)].ssz;}

	T subtree_size(int u){
		int p=parent(u);
		if(!p)return comp_edge_size(u);
		cut(u);int ans=comp_edge_size(u);
		link(u,p);return ans;
	}

	T subtree_size(int u, int v){ // subtree of u with v as father
		int r=root(u);
		reroot(v);access(u);
		T ans=ns[u].vsz+1; 
		return reroot(r),ans;
	}

	T comp_edge_sum(int u){return ns[root(u)].sub;}
	T comp_edge_xor(int u, int i, int j){return ns[root(u)].sub_bins[i*l2+j];}
	
    T subtree_sum(int u){
		int p=parent(u);
		if(!p)return comp_edge_sum(u);
		cut(u);T ans=comp_edge_sum(u);
		link(u,p);return ans;
	}

	T subtree_sum(int u, int v){ // subtree of u with v as father
		int r=root(u);
		reroot(v);
		T ans=subtree_sum(u);
		return reroot(r),ans;
	}
};

struct SplayTreeForF{
	struct Node{
		int ch[2]={0, 0},p=0;
		pair<int, int> val={0, 0},path={0, 0};
		T sz=1; // values for path
		bool flip=0; // values for lazy		
	};
	vector<Node> ns;

	SplayTreeForF(int n):ns(n+1){}

	pair<int, int> path(int u){return (u?ns[u].path:make_pair(0, 0));}
	T size(int u){return (u?ns[u].sz:0);}

	void push(int x){
		if(!x)return;
		int l=ns[x].ch[0],r=ns[x].ch[1];
		if(ns[x].flip){
			ns[l].flip^=1,ns[r].flip^=1;
			swap(ns[x].ch[0], ns[x].ch[1]); 
			// if the operation is like a segment tree
			// check swap the values
			ns[x].flip=0;
		}
	}
	
	void pull(int x){
		int l=ns[x].ch[0],r=ns[x].ch[1];
		push(l);push(r); 
		ns[x].sz=size(l)+size(r)+1;
		ns[x].path=max({path(l), path(r), ns[x].val});
	}
	
	void set(int x, int d, int y){ns[x].ch[d]=y;ns[y].p=x;pull(x);}
	void splay(int x){ 
		auto dir=[&](int x){
			int p=ns[x].p;if(!p)return -1;
			return ns[p].ch[0]==x?0:ns[p].ch[1]==x?1:-1;
		};
		auto rotate=[&](int x){
			int y=ns[x].p,z=ns[y].p,dx=dir(x),dy=dir(y);
			set(y,dx,ns[x].ch[!dx]); 
			set(x,!dx,y);
			if(~dy)set(z,dy,x); 
			ns[x].p=z;
		};
		for(push(x);~dir(x);){
			int y=ns[x].p, z=ns[y].p;
			push(z);push(y);push(x);
			int dx=dir(x),dy=dir(y);
			if(~dy)rotate(dx!=dy?x:y);
			rotate(x);
		}
	}
};

struct LinkCutForF:SplayTreeForF{ // 1-indexed 
	LinkCutForF():SplayTreeForF(1){};
	LinkCutForF(int n):SplayTreeForF(n){}

	int root(int u){
		access(u);splay(u);push(u);
		while(ns[u].ch[0]){u=ns[u].ch[0];push(u);}
		return splay(u),u;
	}

	// return the parent of u
	int parent(int u){
		access(u);splay(u);push(u);
		u=ns[u].ch[0];push(u);
		while(ns[u].ch[1]){u=ns[u].ch[1];push(u);}
		return splay(u),u;
	}

	int access(int x){
		int u=x,v=0;
		for(;u;v=u,u=ns[u].p){
			splay(u); 
			int& ov=ns[u].ch[1];
			ov=v;pull(u);
		}
		return splay(x),v;
	}

	// reroot the tree with x as root
	void reroot(int x){ 
		access(x);ns[x].flip^=1;push(x); 
	}
	
	// create a edge u->v, u is the child of v
	void link(int u, int v){ 
		reroot(u);
		access(v); 
		ns[u].p=v;pull(v);
	}
	
	// delete the edge u->v, u is the child of v
	void cut(int u, int v){
		int r=root(u);
		reroot(u);
		access(v);
		ns[v].ch[0]=ns[u].p=0;pull(v);
		reroot(r);
	}

	// delete the edge u->parent(u)
	void cut(int u){ 
		access(u);
		ns[ns[u].ch[0]].p=0;
		ns[u].ch[0]=0;pull(u);
	}
	
	int lca(int u, int v){ 
		if(root(u)!=root(v))return -1;
		access(u);return access(v);
	}

	int depth(int u){
		int r=root(u);
		reroot(r);
		access(u);splay(u);push(u);
		return ns[u].sz-1;
	}

	pair<int, int> path(int u, int v){
		int r=root(u);
		reroot(u);access(v);pull(v);
		pair<int, int> ans=ns[v].path;
		return reroot(r),ans;
	}
	
	void set(int u, pair<int, int> val){
		access(u);
		ns[u].val=val;
		pull(u);
	}
};


struct Cutset {
	// Van a haber l1*l2 bins para guardar el xor
    int l1, l2; 
	
	// cantidad de nodos
	int n; 
	
	// Cantidad de bits que toma escribir la etiqueta de un vertice 
	int shift; 
	
	// Tabla, tiene el mismo nombre que en el paper, pero decidi implementarlo con un set para ahorrar 2 dimensiones
	vector<set<pair<int, int>>> A; 

	// El Forest F que esta ligado a cada cutset
    LinkCut lct;

	// Un conjunto que nos va a servir para saber cuales, no es necesario pero no agrega complejidad y es util
	set<pair<int, int>> edges;

	// Para la aleatoriedad
	mt19937 rng;

    Cutset(int n, int ind) : n(n) {
		// Obtener el tiempo para usar como semilla de la aleatorizacion
		auto time_seed = chrono::steady_clock::now().time_since_epoch().count();
		
		rng.seed(time_seed + ind); // Agregar el indice como una distincion extra, el indice tiene la informacion de las coordenadas i, j

		// Calcular las variables globales
		shift = floor(log2(n)) + 1;
		l1 = ceil(2*log2(n));
        int cp = ceil(-(C + 3.0) * log2(8.0 / 9.0));
        l2 = ceil(cp * log2(n));

		// Dimensionar el LCT y la tabla que vamos a usar
		lct = LinkCut(n, l1, l2); // El LCT tiene en cada nodo una abstraccion de la tabla (i, j) con los xor
		A.resize(l1*l2);
	}

	bool same_component(int a, int b) { return lct.root(a) == lct.root(b); }

	void insert_to_tree(int a, int b) {
		lct.link(a, b);
		edges.insert({a, b});
	}

    void insert(int a, int b) {
        if (b < a) swap(a, b); // Para que este en forma canonica a < b
        
		// El valor que se va a guardar en cada bin de cada nodo va a ser las etiquetas
		long long edge_id = ((long long) a << shift) + b; // los primeros shift-th bits corresponden a b, el resto para a
		long long mask = (1ll << shift) - 1; // edge_id & mask nos va a dar el valor de b

        // Hacer los experimentos en cada bin
        long double p = 1;

		lct.access(a);

		queue<pair<int, long long>> q; // Me ayuda a saber cuales aristas entraron a cuales bins cuando quiero modificar los valores de b

        for (int i = 0; i < l1; i++) {
            for (int j = 0; j < l2; j++) {
                if (bernoulli_distribution(p)(rng)) {					
					lct.ns[a].val_bins[i*l2+j] ^= edge_id;
					pair<int, long long> p = {i*l2 + j, edge_id};
                    q.push(p);
					A[i*l2+j].insert({a, b}); // La tabla que menciona el paper para despues saber si debemos quitar
                }
            }
            p /= 2.0;
        }

		lct.pull(a);

		lct.access(b);

		while (!q.empty()) {
			auto [ind, val] = q.front();
			q.pop();
			lct.ns[b].val_bins[ind] ^= val;
		}

		lct.pull(b);
	}
	
	pair<int, int> search(int v) {
		int r = lct.root(v);
		
		// edge_id & mask nos va a dar el valor de b
		long long mask = (1ll << shift) - 1; 

		for (int i = 0; i < l1; i++) {
			for (int j = 0; j < l2; j++) {
				long long acum_xor = lct.ns[r].sub_bins[i*l2+j];
				int b = (int) (acum_xor & mask);
				int a = (int) (acum_xor >> shift);
				
				// Si son nodos validos y conectan componentes, devolver la arista
				if (a && b && a <= n && b <= n && A[i*l2+j].count({a, b}) && !same_component(a, b) && (same_component(v, a) || same_component(v, b))) {
					return {a, b};
				}
			}
		}

		return {-1, -1}; // No encontramos nada
	}

    void del(int a, int b) {
        if (b < a) swap(a, b); // Para que este en forma canonica a < b

		long long edge_id = ((long long) a << shift) + b;

		lct.access(a);

		queue<pair<int, long long>> q; // Utilidad, al momento de agregar y borrar se va a llenar y luego vaciar
        
		// A partir de la tabla podemos saber si debemos actualizar los bins
        for (int i = 0; i < l1; i++) {
            for (int j = 0; j < l2; j++) {
                if (A[i*l2+j].count({a, b})) {
					lct.ns[a].val_bins[i*l2+j] ^= edge_id;
					pair<int, long long> p = {i*l2 + j, edge_id};
                    q.push(p);

					A[i*l2+j].erase({a, b});
                }
            }
        }

		lct.pull(a);

		lct.access(b);

		while (!q.empty()) {
			auto [ind, val] = q.front();
			q.pop();
			lct.ns[b].val_bins[ind] ^= val;
		}

		lct.pull(b);

		if (edges.count({a, b})) {
			lct.cut(a, b);
			edges.erase({a, b});
		}
    }
};

struct KKM {
	int n;
	int top;

	vector<Cutset> tier;
	LinkCutForF F;
	set<int> available_nodes;
	map<pair<int, int>, int> mp_edge;
	map<int, pair<int, int>> mp_node;

	KKM (int n) : n(n) {
		top = ceil(log2(n));

        tier.resize(top + 1, Cutset(1, 1));

        for (int i = 0; i <= top; i++) {
            tier[i] = Cutset(n, i);
        }

		F = LinkCutForF(n + n - 1);

		for (int i = n + 1; i <= n + n - 1; i++) {
			available_nodes.insert(i);
		}
	}

	void add_to_F(int a, int b, int tier) {
		assert(a < b);
		int x = *available_nodes.begin();
		available_nodes.erase(x);
		F.link(a, x);
		F.link(b, x);
		F.set(x, {tier, x});
		mp_edge[{a, b}] = x;
		mp_node[x] = {a, b};
	}

	void del_to_F(int a, int b) {
		assert(a < b);
		int x = mp_edge[{a, b}];
		assert(x);
		available_nodes.insert(x);
		F.cut(a, x);
		F.cut(b, x);
		F.set(x, {0, 0});
		mp_edge[{a, b}] = 0;
		mp_node[x] = {-1, -1};
	}

	void insert(int a, int b) {
		if (a > b) swap(a, b);

		for (int i = 0; i <= top; i++) {
			tier[i].insert(a, b);
		}

		if (!tier[top].same_component(a, b)) {
			for (int i = 1; i <= top; i++) {
				tier[i].insert_to_tree(a, b);
			}

			add_to_F(a, b, 1);
		}
	}	

	int lowest_unmatched_ancestor(int u) {
		int sz_cur = tier[0].lct.comp_edge_size(u);

		for (int i = 0; i < top; i++) {
			int sz_nxt = tier[i + 1].lct.comp_edge_size(u);

			if (sz_cur == sz_nxt) {
				return i;
			}
			else {
				swap(sz_cur, sz_nxt);
			}
		}
		
		return -1;
	}

	bool reconnect(int a, int k) {
		auto [u, v] = tier[k].search(a);
		
		if (u == -1) {
			return false;
		}
		else {
			if (u > v) swap(u, v);
			assert(tier[k].same_component(a, u) || tier[k].same_component(a, v));
			assert(!tier[k + 1].same_component(u, v));
			
			if (tier[top].same_component(u, v)) {
				auto [_, x] = F.path(u, v);
                assert(x);

				auto [up, vp] = mp_node[x];

				for (int i = 0; i <= top; i++) {
					if (tier[i].edges.count({up, vp})) {
						tier[i].lct.cut(up, vp);
						tier[i].edges.erase({up, vp});
					}
				}

				del_to_F(up, vp);
			}

			for (int i = k + 1; i <= top; i++) {
                assert(!tier[i].same_component(u, v));
				tier[i].insert_to_tree(u, v);
			}

			add_to_F(u, v, k + 1);
            return true;
		}
	}

	void del(int a, int b) {
		assert(a < b);

        if (mp_edge[{a, b}] > 0) {
            del_to_F(a, b);
        }

		for (int i = 0; i <= top; i++) {
			tier[i].del(a, b);
		}

		for (int u : {a, b}) {
            while (true) {
                int k = lowest_unmatched_ancestor(u);
				if (k == -1) break;

                bool found = reconnect(u, k);
                if (!found) break;
            }
		}
	}	
};

int main() {
	cin.tie(0);
	ios_base::sync_with_stdio(0);

	int n, q;
    cin >> n >> q;
    
	KKM cs(n);
    set<pair<int, int>> edges;
    int last = 0;

    while (q--) {
        int type, x, y;
        cin >> type >> x >> y;

        int u = ((x + last - 1) % n) + 1;
        int v = ((y + last - 1) % n) + 1;
        if (u > v) swap(u, v);
        
        if (type == 1) {
            if (edges.count({u, v})) {
				//cout << "del " << u << " " << v << endl;
                cs.del(u, v);
                edges.erase({u, v});
            }
            else {
				//cout << "add " << u << " " << v << endl;
                cs.insert(u, v);
                edges.insert({u, v});
            }
        }
        else {
			//cout << "query " << u << " " << v << endl;
            last = cs.F.root(u) == cs.F.root(v);
            cout << last;
        }
    }

    cout << endl;
}
