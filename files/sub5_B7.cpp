#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

struct dsu_rollback {
	vector<int> p, sz;
	
	vector<array<int, 2>> stk;
	
	dsu_rollback(int n) : p(n), sz(n, 1) {
		iota(p.begin(), p.end(), 0);
	}
	
	int find(int v) {
		return v == p[v] ? v : find(p[v]);
	}
	
	bool unite(int u, int v) {
		u = find(u), v = find(v);
		
		if(u == v) return false;
		
		if(sz[u] < sz[v]) swap(u, v);
		
		p[v] = u;
		sz[u] += sz[v];
		
		stk.push_back({u, v});
		
		return true;
	}
	
	bool same(int u, int v) {
		return find(u) == find(v);
	}
	
	void rollback() {
		assert(!stk.empty());
		
		auto [u, v] = stk.back();
		stk.pop_back();
		
		p[v] = v;
		sz[u] -= sz[v];
	}
};

void solve() {
	int n, m, q; cin >> n >> m >> q;
	
	vector<array<int, 5>> edges(m);
	
	for(auto &[u, v, w, y1, y2] : edges) {
		cin >> u >> v >> w >> y1 >> y2;
		u--, v--;
	}
	
	vector<array<int, 5>> qs(q);
	
	for(int i = 0; i < q; i++) {
		auto &[y, u, v, w, id] = qs[i];
		
		cin >> u >> v >> w >> y;
		u--, v--;
		
		id = i;
	}
	
	sort(qs.begin(), qs.end());
	
	int W = qs[0][3];
	
	dsu_rollback d(n);
	
	vector<int> ans(q);
	
	// cout << nl;
	// cout << "qs: " << nl;
	
	// for(auto &[y, u, v, w, id] : qs) {
		// cout << y << ' ' << u + 1 << ' ' << v + 1 << ' ' << w << ' ' << id + 1 << nl;
	// }
	
	auto dnc = [&](auto &&self, int l, int r, vector<array<int, 5>> es) -> void {
		int cnt = 0;
		
		vector<array<int, 5>> esch;
		
		int Y1 = qs[l][0], Y2 = qs[r][0];
		
		// cout << nl;
		// cout << "range: " << l << ' ' << r << nl;
		
		for(auto &e : es) {
			auto &[u, v, w, y1, y2] = e;
			
			if(w < W) continue;
			if(Y1 > y2 || y1 > Y2) continue;
			
			if(y1 <= qs[l][0] && qs[r][0] <= y2) {
				cnt += d.unite(u, v);
				// cout << "unite: " << u + 1 << ' ' << v + 1 << nl;
			} else {
				esch.push_back(e);
			}
		}
		
		if(l == r) {
			auto &[y, u, v, w, id] = qs[l];
			ans[id] = d.same(u, v);
		} else {
			int m = (l + r) >> 1;
			self(self, l, m, esch);
			self(self, m + 1, r, esch);
		}
		
		while(cnt--) {
			d.rollback();
		}
	};
	
	dnc(dnc, 0, q - 1, edges);
	
	for(auto flag : ans) {
		cout << (flag ? "Yes" : "No") << nl;
	}
}

/**
4 5 5
1 2 5 1 3
1 2 10 3 5
1 3 6 1 2
2 3 8 2 5
2 4 7 2 3
1 4 1 2
1 3 1 5
3 4 1 3
1 2 1 2
2 3 1 1

**/

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
