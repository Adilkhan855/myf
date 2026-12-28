#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

struct fenw {
	int n;
	
	vector<int> bit;
	
	fenw(int n) : n(n), bit(n + 1, -1) {}
	
	void update(int i, int x) {
		for(; i <= n; i += i & -i) bit[i] = max(bit[i], x);
	}
	
	int get(int i) {
		int res = -1;
		for(; i >= 1; i -= i & -i) res = max(res, bit[i]);
		return res;
	}
};

struct dsu {
	vector<int> p, sz;
	
	dsu(int n) : p(n), sz(n, 1) {
		iota(p.begin(), p.end(), 0);
	}
	
	int find(int v) {
		return v == p[v] ? v : p[v] = find(p[v]);
	}
	
	void unite(int u, int v) {
		u = find(u), v = find(v);
		
		if(u == v) return;
		
		if(sz[u] < sz[v]) swap(u, v);
		
		p[v] = u;
		sz[u] += sz[v];
	}
	
	bool same(int u, int v) {
		return find(u) == find(v);
	}
};

void solve() {
	int n, m, q; cin >> n >> m >> q;
	
	if(n == 2) {
		vector<array<int, 3>> edges(m);
		
		vector<int> b;
		
		int u, v;
		
		for(auto &[w, y1, y2] : edges) {
			cin >> u >> v >> w >> y1 >> y2;
			b.push_back(y1);
			b.push_back(y2);
		}
		
		vector<array<int, 3>> qs(q);
		
		for(int i = 0; i < q; i++) {
			auto &[w, y, id] = qs[i];
			cin >> u >> v >> w >> y;
			
			b.push_back(y);
			
			id = i;
		}
		
		sort(b.begin(), b.end());
		b.erase(unique(b.begin(), b.end()), b.end());
		
		auto idx = [&](int x) {	
			return lower_bound(b.begin(), b.end(), x) - b.begin() + 1;
		};
		
		for(auto &[w, y1, y2] : edges) {
			y1 = idx(y1);
			y2 = idx(y2);
		}
		
		for(auto &[w, y, id] : qs) {
			y = idx(y);
		}
		
		int k = b.size();
		
		fenw fn(k);
		
		sort(edges.begin(), edges.end(), greater<>());
		sort(qs.begin(), qs.end(), greater<>());
		
		vector<int> ans(q);
		
		for(int i = 0, j = 0; i < q; i++) {
			auto [w, y, id] = qs[i];
			
			// cout << "w: " << w << nl;
			
			while(j < m && edges[j][0] >= w) {
				fn.update(edges[j][1], edges[j][2]);
				// cout << "here: " << edges[j][1] << ' ' << edges[j][2] << nl;
				j++;
			}
			
			// cout << "cur: " << y << ' ' << fn.get(y) << nl;
			
			ans[id] = (fn.get(y) >= y);
		}
		
		for(auto flag : ans) {
			cout << (flag ? "Yes" : "No") << nl;
		}
		
		return;
	}
	
	vector<array<int, 5>> edges(m);
	
	for(auto &[u, v, w, y1, y2] : edges) {
		cin >> u >> v >> w >> y1 >> y2;
		u--, v--;
	}
	
	for(int i = 0; i < q; i++) {
		int U, V, W, Y; cin >> U >> V >> W >> Y;
		
		U--, V--;
		
		dsu d(n);
		
		for(auto [u, v, w, y1, y2] : edges) {
			if(w >= W && y1 <= Y && Y <= y2) {
				d.unite(u, v);
			}
		}
		
		cout << (d.same(U, V) ? "Yes" : "No") << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
