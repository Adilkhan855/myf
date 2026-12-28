#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

struct dsu_kruskal {
	vector<int> p, sz, rep;
	
	dsu_kruskal(int n) : p(n), sz(n, 1), rep(n, -1) {
		iota(p.begin(), p.end(), 0);
	}
	
	void reset(int v) {
		p[v] = v;
		sz[v] = 1;
		rep[v] = -1;
	}
	
	int find(int v) {
		return v == p[v] ? v : p[v] = find(p[v]);
	}
	
	void unite(int u, int v) {
		if(sz[u] < sz[v]) swap(u, v);
		p[v] = u;
		sz[u] += sz[v];
		if(rep[u] == -1) rep[u] = rep[v];
	}
};

void solve() {
	int n, m, q; cin >> n >> m >> q;
	
	vector<array<int, 5>> edges(m);
	
	for(auto &[w, u, v, y1, y2] : edges) {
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
	
	sort(edges.begin(), edges.end(), greater<>());
	sort(qs.begin(), qs.end());
	
	dsu_kruskal d(n);
	
	vector<int> ans(q);
	
	auto dnc = [&](auto &&self, int l, int r, vector<array<int, 5>> es) -> void {
		int Y1 = qs[l][0], Y2 = qs[r][0];
		
		for(auto &[w, u, v, y1, y2] : es) {
			if(y1 <= Y1 && Y2 <= y2) {
				d.reset(u); 
				d.reset(v);
			}
		}
		
		for(auto &[w, u, v, y1, y2] : es) {
			if(Y1 > y2 || y1 > Y2) continue;
			if(y1 <= Y1 && Y2 <= y2) continue;
			d.rep[u] = u;
			d.rep[v] = v;
		}
		
		for(int i = l; i <= r; i++) {
			int u = qs[i][1], v = qs[i][2];
			d.rep[u] = u;
			d.rep[v] = v;
		}
		
		vector<array<int, 5>> esch;
		
		for(auto &e : es) {
			auto &[w, u, v, y1, y2] = e;
			
			if(Y1 > y2 || y1 > Y2) continue; // trash
			
			if(y1 <= Y1 && Y2 <= y2) { // permanent
				u = d.find(u), v = d.find(v);
				
				if(u == v) continue;
				
				int x = d.rep[u], y = d.rep[v];
				
				if(x != -1 && y != -1) {
					esch.push_back({w, x, y, Y1, Y2}); // virtual edge
				}
				
				d.unite(u, v);
			} else { // temporary
				esch.push_back(e);
			}
		}
		
		// cout << l + 1 << ' ' << r + 1 << endl;
		
		// cout << nl;
		// cout << l + 1 << ' ' << r + 1 << nl;
		// for(auto &[w, u, v, y1, y2] : esch) {
			// cout << u + 1 << ' ' << v + 1 << ' ' << w << ' ' << y1 << ' ' << y2 << nl;
		// }
		
		if(l == r) {
			ans[qs[l][4]] = (!esch.empty() && esch[0][0] >= qs[l][3]);
			return;
		}
		
		int m = (l + r) >> 1;
		
		self(self, l, m, esch);
		self(self, m + 1, r, esch);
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
1 4 6 2
1 3 8 5
3 4 8 3
1 2 10 2
2 3 5 1

1 5
1 2 10 3 5
2 3 8 2 5
2 4 7 2 3
1 3 6 1 2
1 2 5 1 3

1 3
2 3 8 2 5
2 4 7 2 3
1 3 6 1 2
1 2 5 1 2

1 2
2 3 8 2 5
2 4 7 2 3
1 3 6 1 2
1 2 5 1 2

1 1
3 2 5 1 1

2 2
1 4 6 2 2

3 3
1 2 6 2 2

4 5
1 2 10 3 5
1 3 8 3 5
2 4 7 2 3
1 2 5 1 3

4 4
3 4 7 3 3

5 5
1 3 8 5 5
Yes
Yes
No
No
Yes


**/

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
