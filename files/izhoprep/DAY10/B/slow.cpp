#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int inf = 1e9 + 5;

void solve() {
	int n; cin >> n;
	
	vector<vector<int>> adj(n);
	
	for(int i = 0; i < n - 1; i++) {
		int u, v; cin >> u >> v;
		
		u--, v--;
		
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
	vector<int> par(n), d(n), tin(n), tout(n);
	
	int timer = 0;
	
	auto dfs = [&](auto &&self, int v, int p) -> void {
		par[v] = p;
		
		tin[v] = ++timer;
		
		for(auto to : adj[v]) {
			if(to == p) continue;
			
			d[to] = d[v] + 1;
			
			self(self, to, v);
		}
		
		tout[v] = timer;
	};
	
	dfs(dfs, 0, 0);
	
	auto upper = [&](int u, int v) {
		return tin[v] >= tin[u] && tout[v] <= tout[u];
	};
	
	auto dist = [&](int u, int v) {
		int cnt = 0;
		
		while(!upper(u, v)) {
			cnt++;
			u = par[u];
		}
		
		return cnt + d[v] - d[u];
	};
	
	vector dists(n, vector(n, 0));
	
	for(int i = 0; i < n; i++) {
		for(int j = 0; j < n; j++) {
			dists[i][j] = dist(i, j);
		}
	}
	
	auto check = [&](vector<int> E) {
		for(int i = 0; i < n; i++) {
			for(int j = 0; j < n; j++) {
				if(abs(E[i] - E[j]) < dists[i][j]) return false;
			}
		}
		
		return true;
	};
	
	vector<int> is(2 * n);
	
	for(int i = 0; i < n; i++) {
		is[i] = 1;
	}
	
	reverse(is.begin(), is.end());
	
	vector<int> E;
	
	int mx = inf;
	
	do {
		vector<int> p;
		
		for(int i = 0; i < 2 * n; i++) {
			if(is[i]) p.push_back(i + 1);
		}
		
		int cur = p.back();
		
		cout << mx << endl;
		
		if(mx > cur) {
			do {
				if(check(p)) {
					mx = cur;
					E = p;
					break;
				}
			} while(next_permutation(p.begin(), p.end()));
		}
		
	} while(next_permutation(is.begin(), is.end()));
	
	for(auto &x : E) cout << x << ' ';
	cout << nl;
}

/**

10
1 2
2 3
3 4
4 5
4 6
3 7
7 8
7 9
9 10


**/

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
