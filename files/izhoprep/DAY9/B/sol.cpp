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
	
	vector<vector<int>> u(n), v(n);
	
	int mx_cnt = 0, mx_m = 0;
	
	for(int i = 0; i < n; i++) {
		int m; cin >> m;
		
		u[i].resize(m);
		v[i].resize(m);
		
		dsu d(n);
		
		for(int j = 0; j < m; j++) {
			cin >> u[i][j] >> v[i][j];
			
			u[i][j]--, v[i][j]--;
			
			d.unite(u[i][j], v[i][j]);
		}
		
		int cnt = 0;
		
		for(int v = 0; v < n - 1; v++) {
			if(v == d.p[v]) {
				cnt++;
			}
		}
		
		chmax(mx_cnt, cnt);
		chmax(mx_m, m);
	}
	
	if(mx_m == 0) {
		cout << n << nl;
		for(int i = 0; i < n; i++) cout << 1 << ' ';
		cout << nl;
		return;
	}
	
	vector<vector<int>> vsz(n);
	
	for(int i = 0; i < n; i++) {
		int m = u[i].size();
		
		dsu d(n);
		
		for(int j = 0; j < m; j++) {
			d.unite(u[i][j], v[i][j]);
		}
		
		int cnt = 0;
		
		for(int v = 0; v < n - 1; v++) {
			if(v == d.p[v]) {
				cnt++;
				vsz[i].push_back(d.sz[v]);
			}
		}
		
		if(cnt < mx_cnt && m == mx_m) {
			// assert(cnt == mx_cnt - 1);
			vector<int> ans;
			ans.push_back(1);
			for(int v = 0; v < n - 1; v++) {
				if(v == d.p[v]) {
					ans.push_back(d.sz[v]);
				}
			}
			sort(ans.begin(), ans.end());
			cout << ans.size() << nl;
			for(auto &x : ans) cout << x << ' ';
			cout << nl;
			return;
		}
	}
	
	for(int i = 0; i < n; i++) {
		if(vsz[i].size() == 1) {
			cout << 1 << nl;
			cout << vsz[i][0] + 1 << nl;
			return;
		}
	}
	
	for(int i = 0; i < n; i++) {
		if(vsz[i].size() == 2) {
			int a = vsz[i][0], b = vsz[i][1];
			if(a > b) swap(a, b);
			a++;
			if(a > b) swap(a, b);
			cout << 2 << nl;
			cout << a << ' ' << b << nl;
			return;
		}
	}
	
	if(n % 2 == 0) {
		n /= 2;
		cout << n << nl;
		for(int i = 0; i < n; i++) {
			cout << 2 << ' ';
		}
		cout << nl;
		return;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
