#include <bits/stdc++.h>
#define sz(v) ((int)(v).size())
#define all(v) (v).begin(), (v).end()
#define cr(v, n) (v).clear(), (v).resize(n);
using namespace std;
using lint = long long;
using pi = array<int, 2>;

// Fuente: https://github.com/ecnerwala/cp-book/blob/master/src/top_tree.hpp

/**
 * ¡Top tree!
 *
 * Cómo usarlo:
 * Arma un `struct T : public top_tree_node_base<T>` (CRTP), que implemente:
 * void update()
 * void downdate()
 * void do_flip_path()
 * void do_other_operation() ...
 * Cuando se llama a update(), puedes asumir que downdate() ya se ejecutó.
 *
 * En general, do_op() debería aplicar la operación de una, pero sin tocar
 * a los hijos. En downdate(), ahí sí empujas los cambios a los hijos con ch->do_op().
 * * OJO: si tienes operaciones diferentes que no conmutan fácilmente, *tienes*
 * que implementar una forma de intercambiarlas o alterarlas para componerlas
 * en un orden consistente, y debes usar ese orden en downdate(). ¡Esto no siempre es trivial!
 *
 * Para crear vértices:
 * n->is_path = n->is_vert = true;
 * n->update();
 *
 * Para crear aristas: no necesitas setup ni update(), solo llama:
 * link(e, va, vb);
 *
 * Actualizaciones:
 * auto cur = get_path(va, vb); // o get_subtree(va, vb)
 * cur->do_stuff();
 * cur->downdate();
 * cur->update_all();
 *
 * Tipos de nodos:
 * aristas de camino: compress(c[0], self, c[1])
 * assert(is_path && !is_vert);
 * assert(c[0] && c[1]);
 * assert(c[0]->is_path && c[1]->is_path);
 * assert(!c[2]);
 * vértices (de camino): self + rake(c[0], c[1])
 * assert(is_path && is_vert);
 * assert(!c[2]);
 * if (c[0]) assert(!c[0]->is_path);
 * if (c[1]) assert(!c[1]->is_path);
 * aristas fuera del camino (non-path): rake(c[0], self + c[2], c[1])
 * assert(!is_path && !is_vert);
 * assert(c[2])
 * assert(c[2]->is_path);
 * if (c[0]) assert(!c[0]->is_path);
 * if (c[1]) assert(!c[1]->is_path);
 */

template <typename top_tree_node>
struct top_tree_node_base {
  private:
	top_tree_node *derived_this() { return static_cast<top_tree_node *>(this); }
	const top_tree_node *derived_this() const { return static_cast<const top_tree_node *>(this); }

  public:
	mutable top_tree_node *p = nullptr;
	std::array<top_tree_node *, 3> c{nullptr, nullptr, nullptr};

	int d() const {
		assert(p);
		if (this == p->c[0]) {
			return 0;
		} else if (this == p->c[1]) {
			return 1;
		} else if (this == p->c[2]) {
			return 2;
		} else
			assert(false);
	}
	top_tree_node *&p_c() const { return p->c[d()]; } // El puntero p->c que te señala a ti

	// 3 tipos de vértices: aristas de camino, vértices de camino, aristas fuera del camino
	bool is_path;
	bool is_vert;

	bool r() const { return !p || p->is_path != is_path; }

  private:
	// Atajos para facilitarle la vida a las funciones derivadas.
	void do_flip_path() { derived_this()->do_flip_path(); }
	void downdate() { derived_this()->downdate(); }
	void update() { derived_this()->update(); }

  public:
	void downdate_all() {
		if (p)
			p->downdate_all();
		downdate();
	}

	// Retorna la raíz
	top_tree_node *update_all() {
		top_tree_node *cur = derived_this();
		cur->update();
		while (cur->p) {
			cur = cur->p;
			cur->update();
		}
		return cur;
	}

  private:
	void rot() {
		assert(!is_vert);
		assert(!r());
		top_tree_node *pa = p;
		int x = d();
		assert(x == 0 || x == 1);
		top_tree_node *ch = c[!x];

		if (pa->p)
			pa->p_c() = derived_this();
		this->p = pa->p;

		pa->c[x] = ch;
		if (ch)
			ch->p = pa;

		this->c[!x] = pa;
		pa->p = derived_this();

		pa->update();
	}

	void rot_2(int c_d) {
		assert(!is_vert);
		assert(!r());
		assert(c[c_d]);
		assert(!c[c_d]->is_vert);

		if (d() == c_d) {
			rot();
			return;
		}

		top_tree_node *pa = p;
		int x = d();
		assert(x == 0 || x == 1);
		assert(c_d == !x);
		top_tree_node *ch = c[c_d]->c[!x];

		if (pa->p)
			pa->p_c() = derived_this();
		this->p = pa->p;

		pa->c[x] = ch;
		if (ch)
			ch->p = pa;

		this->c[c_d]->c[!x] = pa;
		pa->p = this->c[c_d];

		pa->update();
	}

	void splay_dir(int x) {
		while (!r() && d() == x) {
			if (!p->r() && p->d() == x) {
				p->rot();
			}
			rot();
		}
	}

	void splay_2(int c_d) {
		assert(!is_vert && is_path);
		assert(c[c_d] && !c[c_d]->is_vert);
		while (!r()) {
			if (!p->r()) {
				if (p->d() == d()) {
					p->rot();
				} else {
					rot_2(c_d);
				}
			}
			rot_2(c_d);
		}
	}

	void splay_2() {
		assert(!is_vert && is_path);
		assert(!r());
		p->splay_2(d());
	}

	void splay_vert() {
		assert(is_vert);
		if (r()) {
			return;
		}
		p->splay_dir(d());
		if (p->r()) {
			return;
		}

		assert(p->d() != d());
		// Preferimos quedar como hijo izquierdo
		if (d() == 1) {
			p->rot();
		}
		assert(d() == 0);

		p->splay_2();
		assert(d() == 0);
		assert(p->d() == 1);
		assert(p->p->r());
	}

	void splay() {
		assert(!is_vert);
		while (!r()) {
			if (!p->r()) {
				if (p->d() == d()) {
					p->rot();
				} else {
					rot();
				}
			}
			rot();
		}
	}

	top_tree_node *cut_right() {
		assert(is_vert && is_path);
		splay_vert();

		if (r() || d() == 1) {
			assert(r() || (d() == 1 && p->r()));
			assert(c[0] == nullptr);
			return nullptr;
		}

		top_tree_node *pa = p;
		assert(pa->r() || (pa->d() == 1 && pa->p->r()));
		assert(!pa->is_vert);
		assert(pa->is_path);
		assert(pa->c[0] == this);
		assert(pa->c[2] == nullptr);

		if (pa->p)
			pa->p_c() = derived_this();
		this->p = pa->p;

		pa->is_path = false;
		pa->c[2] = pa->c[1]; // No hace falta cambiar el padre

		pa->c[0] = c[0];
		if (c[0])
			c[0]->p = pa;
		pa->c[1] = c[1];
		if (c[1])
			c[1]->p = pa;

		c[0] = nullptr;
		c[1] = pa;
		pa->p = derived_this();
		assert(c[2] == nullptr);

		assert(c[0] == nullptr);

		pa->update();
		return pa;
	}

	top_tree_node *splice_non_path() {
		assert(!is_path);
		assert(!is_vert);

		splay();
		assert(p && p->is_vert && p->is_path);
		p->cut_right();

		if (!p->is_path)
			rot();
		assert(p && p->is_vert && p->is_path);
		assert(p->r() || (p->d() == 1 && p->p->r()));
		assert(p->c[d()] == this && p->c[!d()] == nullptr);

		top_tree_node *pa = p;

		if (pa->p)
			pa->p_c() = derived_this();
		this->p = pa->p;

		pa->c[0] = c[0];
		if (c[0])
			c[0]->p = pa;
		pa->c[1] = c[1];
		if (c[1])
			c[1]->p = pa;

		assert(c[2] && c[2]->is_path);
		c[1] = c[2]; // No hace falta cambiar el padre
		c[0] = pa;
		pa->p = derived_this();
		c[2] = nullptr;

		is_path = true;

		pa->update();
		return pa;
	}

	// Retorna el vértice más alto donde se hizo el splice
	top_tree_node *splice_all() {
		top_tree_node *res = nullptr;
		for (top_tree_node *cur = derived_this(); cur; cur = cur->p) {
			if (!cur->is_path) {
				res = cur->splice_non_path();
			}
			assert(cur->is_path);
		}
		return res;
	}

  public:
	// Retorna el vértice más alto donde se hizo el splice
	top_tree_node *expose() {
		assert(is_vert);
		downdate_all();

		top_tree_node *res = splice_all();

		cut_right();

		update_all();

		return res;
	}

	// Retorna el vértice más alto donde se hizo el splice
	top_tree_node *expose_edge() {
		assert(!is_vert);
		downdate_all();

		top_tree_node *v = is_path ? c[1] : c[2];
		v->downdate();

		while (!v->is_vert) {
			v = v->c[0];
			v->downdate();
		}

		top_tree_node *res = v->splice_all();
		v->cut_right();
		v->update_all();

		assert(!p);
		assert(v == c[1]);

		return res;
	}

	// Retorna la nueva raíz
	top_tree_node *meld_path_end() {
		assert(!p);
		top_tree_node *rt = derived_this();
		while (true) {
			rt->downdate();
			if (rt->is_vert)
				break;
			rt = rt->c[1];
		}
		assert(rt->is_vert);
		rt->splay_vert();
		if (rt->c[0] && rt->c[1]) {
			top_tree_node *ch = rt->c[1];
			while (true) {
				ch->downdate();
				if (!ch->c[0])
					break;
				ch = ch->c[0];
			}
			ch->splay();
			assert(ch->c[0] == nullptr);

			ch->c[0] = rt->c[0];
			ch->c[0]->p = ch;

			rt->c[0] = nullptr;

			ch->update();
		} else if (rt->c[0]) {
			rt->c[1] = rt->c[0];
			rt->c[0] = nullptr;
		}
		assert(rt->c[0] == nullptr);
		return rt->update_all();
	}

	void make_root() {
		expose();

		top_tree_node *rt = derived_this();
		while (rt->p) {
			assert(rt->d() == 1);
			rt = rt->p;
		}
		rt->do_flip_path();
		rt->meld_path_end();

		expose();

		assert(!p);
	}

	// Conecta v2 como hijo de v1 usando la arista e
	friend void link(top_tree_node *e, top_tree_node *v1, top_tree_node *v2) {
		assert(e && v1 && v2);
		assert(!e->c[0] && !e->c[1] && !e->c[2]);
		v1->expose();
		while (v1->p)
			v1 = v1->p;
		v2->make_root();

		assert(!v1->p);
		assert(!v2->p);

		e->is_path = true, e->is_vert = false;
		e->c[0] = v1;
		v1->p = e;
		e->c[1] = v2;
		v2->p = e;
		e->update();
	}

	// Conecta la raíz de v2 como hijo de v1 usando la arista e
	// Retorna false si ya están en el mismo subárbol
	friend bool link_root(top_tree_node *e, top_tree_node *v1, top_tree_node *v2) {
		assert(e && v1 && v2);
		assert(!e->c[0] && !e->c[1] && !e->c[2]);
		v1->expose();
		v2->expose();

		while (v1->p)
			v1 = v1->p;
		while (v2->p)
			v2 = v2->p;
		if (v1 == v2)
			return false;

		assert(!v1->p);
		assert(!v2->p);

		e->is_path = true, e->is_vert = false;
		e->c[0] = v1;
		v1->p = e;
		e->c[1] = v2;
		v2->p = e;
		e->update();

		return true;
	}

	// Corta la arista e
	// Retorna las raíces top-tree de las dos mitades; ojo que no necesariamente son los vértices de corte.
	friend std::pair<top_tree_node *, top_tree_node *> cut(top_tree_node *e) {
		assert(!e->is_vert);
		e->expose_edge();

		assert(!e->p);
		assert(e->is_path);

		top_tree_node *l = e->c[0];
		top_tree_node *r = e->c[1];
		assert(l && r);

		e->c[0] = e->c[1] = nullptr;
		l->p = r->p = nullptr;

		assert(e->c[2] == nullptr);

		l = l->meld_path_end();

		return {l, r};
	}

	friend top_tree_node *get_path(top_tree_node *a, top_tree_node *b) {
		assert(a->is_vert && b->is_vert);
		a->make_root();
		b->expose();
		if (a == b) {
			assert(!b->p);
			return b;
		}
		assert(!b->p->p);
		return b->p;
	}

	friend top_tree_node *get_subtree(top_tree_node *rt, top_tree_node *n) {
		rt->make_root();
		n->expose();
		return n;
	}
};

struct node : public top_tree_node_base<node> {
	bool lazy_flip_path = false;
	int idx;
	lint agg = 0;
	char hack = 0; // (str, sbk, tr, bk, sz)
	int nodes = 0;
	void do_flip_path() {
		assert(is_path);
		std::swap(c[0], c[1]);
		lazy_flip_path ^= 1;
	}

	void downdate() {
		if (lazy_flip_path) {
			assert(is_path);
			if (!is_vert) {
				c[0]->do_flip_path();
				c[1]->do_flip_path();
			}
			lazy_flip_path = false;
		}
	}

	// NOTA: Asume que downdate() ya corrió en este nodo actual, pero
	// ¡pilas! porque puede que NO haya corrido en los hijos.
	// Ten cuidado al acceder a info de los nietos.
	void update() {
		nodes = (hack >> 4);
		hack &= ~3;
		hack |= ((hack & 12) >> 2);
		for (int i = 0; i < 3; i++) {
			if (c[i]) {
				nodes += c[i]->nodes;
				hack |= (c[i]->hack & 3);
			}
		}
	}
	void gather_tree(vector<int> &v) {
		if (hack & 4)
			v.push_back(idx);
		for (int i = 0; i < 3; i++) {
			if (c[i] && (c[i]->hack & 1))
				c[i]->gather_tree(v);
		}
	}
	int find_back() {
		if (hack & 8)
			return idx;
		for (int i = 0; i < 3; i++) {
			if (c[i] && (c[i]->hack & 2))
				return c[i]->find_back();
		}
		assert(0);
	}
};

// Conectividad Dinámica Online (sin aristas duplicadas)
namespace HDLT {
int n;
vector<vector<node *>> ptr;
vector<vector<set<int>>> gph_tree, gph_back;
vector<map<pi, node *>> mp;
void make_new_level() {
	vector<node *> v(n);
	for (int j = 0; j < n; j++) {
		v[j] = new node();
		v[j]->is_path = v[j]->is_vert = true;
		v[j]->hack = 16;
		v[j]->idx = j;
		v[j]->update_all();
	}
	ptr.push_back(v);
	gph_tree.push_back(vector<set<int>>(n));
	gph_back.push_back(vector<set<int>>(n));
	mp.push_back(map<pi, node *>());
}
void init(int _n) {
	n = _n;
	make_new_level();
}
bool is_conn(int i, int u, int v) {
	if (u == v)
		return true;
	ptr[i][u]->make_root();
	ptr[i][v]->make_root();
	return ptr[i][u]->p != NULL;
}
void upd(int i, int u) {
	ptr[i][u]->make_root();
	ptr[i][u]->hack = 16;
	if (sz(gph_tree[i][u]))
		ptr[i][u]->hack |= 4;
	if (sz(gph_back[i][u]))
		ptr[i][u]->hack |= 8;
	ptr[i][u]->update_all();
}

void link_tree(int l, int u, int v) {
	if (u > v)
		swap(u, v);
	node *e = new node();
	link(e, ptr[l][u], ptr[l][v]);
	mp[l][pi{u, v}] = e;
}
void add_edge(int u, int v) {
	if (u > v)
		swap(u, v);
	//	cout << "add edge " << u << " " << v << endl;
	if (is_conn(0, u, v)) {
		//	cout << "add as back " << endl;
		gph_back[0][u].insert(v);
		gph_back[0][v].insert(u);
		upd(0, u);
		upd(0, v);
		return;
	} else {
		gph_tree[0][u].insert(v);
		gph_tree[0][v].insert(u);
		upd(0, u);
		upd(0, v);
		link_tree(0, u, v);
	}
}
void del_tree_edge(int l, int u, int v) {
	gph_tree[l][u].erase(v);
	gph_tree[l][v].erase(u);
	for (int i = 0; i <= l; i++) {
		node *e = mp[i][pi{u, v}];
		mp[i].erase(pi{u, v});
		upd(i, u);
		upd(i, v);
		cut(e);
	}
	for (int i = l; i >= 0; i--) {
		ptr[i][u]->make_root();
		ptr[i][v]->make_root();
		if (ptr[i][u]->nodes > ptr[i][v]->nodes)
			swap(u, v);
		if (ptr[i][u]->hack & 1) {
			vector<int> vect;
			ptr[i][u]->gather_tree(vect);
			if (i + 1 >= sz(ptr))
				make_new_level();
			for (auto &v : vect) {
				for (auto &w : gph_tree[i][v]) {
					gph_tree[i][w].erase(v);
					gph_tree[i + 1][w].insert(v);
					gph_tree[i + 1][v].insert(w);
					link_tree(i + 1, v, w);
					upd(i + 1, v);
					upd(i + 1, w);
				}
				gph_tree[i][v].clear();
			}
			for (auto &v : vect)
				upd(i, v);
			ptr[i][u]->make_root();
		}
		while (ptr[i][u]->hack & 2) {
			auto u1 = ptr[i][u]->find_back();
			ptr[i][u1]->make_root();
			int v1 = *gph_back[i][u1].begin();
			//	cout << "found back " << u1 << " " << v1 << endl;
			if (!is_conn(i, u1, v1)) {
				// si encontramos algo, lo agregamos a todos los niveles de 0 a i y paramos
				//	cout << "found rep " << u1 << " " << v1 << endl;
				for (int j = 0; j <= i; j++) {
					link_tree(j, u1, v1);
				}
				gph_tree[i][u1].insert(v1);
				gph_tree[i][v1].insert(u1);
				gph_back[i][u1].erase(v1);
				gph_back[i][v1].erase(u1);
				upd(i, u1);
				upd(i, v1);
				return;
			} else {
				//	cout << "bye " << endl;
				gph_back[i][u1].erase(v1);
				gph_back[i][v1].erase(u1);
				gph_back[i + 1][u1].insert(v1);
				gph_back[i + 1][v1].insert(u1);
				upd(i, u1);
				upd(i, v1);
				if (i + 1 >= sz(ptr))
					make_new_level();
				upd(i + 1, u1);
				upd(i + 1, v1);
			}
			ptr[i][u]->make_root();
		}
	}
}
void del_edge(int u, int v) {
	if (u > v)
		swap(u, v);
	for (int i = sz(ptr) - 1; i >= 0; i--) {
		if (mp[i].count(pi{u, v})) {
			del_tree_edge(i, u, v);
			return;
		}
	}
	// entonces no es una arista del árbol
	for (int i = 0; i < sz(ptr); i++) {
		if (gph_back[i][u].count(v)) {
			gph_back[i][u].erase(v);
			gph_back[i][v].erase(u);
			upd(i, u);
			upd(i, v);
		}
	}
}
}; // namespace HDLT

int main() {
	int n, m;
	scanf("%d %d", &n, &m);
	HDLT::init(n);
	int last = 0;
	set<pi> s;
	while (m--) {
		int t;
		scanf("%d", &t);
		int x, y;
		scanf("%d %d", &x, &y);
		x += last - 1;
		y += last - 1;
		x %= n;
		y %= n;
		if (x > y)
			swap(x, y);
		if (t == 2)
			swap(x, y);
		if (x < y) {
			if (s.find(pi{x, y}) != s.end()) {
				HDLT::del_edge(x, y);
				s.erase(pi{x, y});
			} else {
				HDLT::add_edge(x, y);
				s.insert(pi{x, y});
			}
		} else
			printf("%d", last = HDLT::is_conn(0, x, y));
	}
}
