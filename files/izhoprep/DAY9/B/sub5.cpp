#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

struct dsu {
	vector<int> p, sz;
	
	dsu(int n) : p(n), sz(n, 1) {
		iota(p.begin(), p.end(), 0);
	}
	
	int find(int v) {
		return v == p[v] ? v : p[v] = find(p[v]);
	}
	
	bool unite(int u, int v) {
		u = find(u), v = find(v);
		
		if(u == v) return false;
		
		if(sz[u] < sz[v]) swap(u, v);
		
		p[v] = u;
		sz[u] += sz[v];
		
		return true;
	}
};

bool chmax(int &a, const int &b) {
	return a < b ? a = b, true : false;
}

void solve() {
	int n; cin >> n;
	
	int mx = 0, comp = 0;
	
	for(int i = 0; i < n; i++) {
		int m; cin >> m;
		
		dsu d(n);
		
		for(int j = 0; j < m; j++) {
			int u, v; cin >> u >> v;
			
			u--, v--;
			
			d.unite(u, v);
		}
		
		int cnt = 0, cur = 0, cnt_cur = 0;
		
		for(int v = 0; v < n - 1; v++) {
			if(v == d.p[v]) {
				cnt++;
				if(chmax(cur, d.sz[v])) {
					cnt_cur = 1;
				} else if(cur == d.sz[v]) {
					cnt_cur++;
				}
			}
		}
		
		if(chmax(mx, cur)) {
			comp = cnt_cur;
		}
	}
	
	if(mx == n - 1) {
		cout << 1 << nl;
		cout << n << nl;
		return;
	}
	
	comp++;
	
	cout << comp << nl;
	for(int i = 0; i < comp; i++) cout << mx << ' ';
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
