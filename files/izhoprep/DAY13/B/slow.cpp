#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

bool chmin(int &a, const int &b) {
	return a > b ? a = b, true : false;
}

const int inf = 1e9 + 5;

void solve() {
	int n, q, a, b; cin >> n >> q >> a >> b;
	
	a--, b--;
	
	vector<vector<int>> adj(n);
	
	for(int i = 0; i < n - 1; i++) {
		int u, v; cin >> u >> v;
		
		u--, v--;
		
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
	vector<int> d(n), tin(n), tout(n);
	
	vector jmp(n, vector(20, 0ll));
	
	int timer = 0;
	
	auto dfs = [&](auto &&self, int v, int p) -> void {
		tin[v] = ++timer;
		
		jmp[v][0] = p;
		
		for(int i = 1; i < 20; i++) {
			jmp[v][i] = jmp[ jmp[v][i - 1] ][i - 1];
		}
		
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
	
	auto LCA = [&](int u, int v) {
		if(upper(u, v)) return u;
		
		for(int i = 19; i >= 0; i--) {
			if(!upper(jmp[u][i], v)) {
				u = jmp[u][i];
			}
		}
		
		return jmp[u][0];
	};
	
	auto dist = [&](int u, int v) {
		return d[u] + d[v] - 2 * d[LCA(u, v)];
	};
	
	vector<int> x(q + 1);
	
	x[0] = a;
	
	for(int i = 1; i <= q; i++) {
		cin >> x[i];
		x[i]--;
	}
	
	vector<int> dp(n + 1)
	
	dp[0][b] = 0;
	
	for(int i = 1; i <= q; i++) {
		int dist1 = dist(x[i], x[i - 1]);
		
		vector<int> ndp(n, inf);
		
		for(int v = 0; v < n; v++) {
			chmin(ndp[v], dp[v] + dist1);
			chmin(ndp[x[i - 1]], dp[v] + dist(v, x[i]));
		}
	}
	
	cout << *min_element(dp[q].begin(), dp[q].end()) << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
