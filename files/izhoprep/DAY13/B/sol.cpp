#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

bool chmin(int &a, const int &b) {
	return a > b ? a = b, true : false;
}

const int inf = 1e13 + 5;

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
	
	vector<int> x(q + 1);
	
	for(int i = 1; i <= q; i++) {
		cin >> x[i];
		x[i]--;
	}
	
	vector<int> d1(n), tin(n), tout(n);
	
	vector jmp(n, vector(20, 0ll));
	
	{
		int timer = -1;
		
		auto dfs = [&](auto &&self, int v, int p) -> void {
			tin[v] = ++timer;
			
			jmp[v][0] = p;
			
			for(int i = 1; i < 20; i++) {
				jmp[v][i] = jmp[ jmp[v][i - 1] ][i - 1];
			}
			
			for(auto to : adj[v]) {
				if(to == p) continue;
				d1[to] = d1[v] + 1;
				self(self, to, v);
			}
			
			tout[v] = timer;
		};
		
		dfs(dfs, 0, 0);
	}
	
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
		return d1[u] + d1[v] - 2 * d1[LCA(u, v)];
	};
	
	vector<vector<array<int, 2>>> roots(n);
	
	{
		vector<int> del(n), sz(n);
		
		int r, SZ;
		
		auto asi = [&](auto &&self, int v, int p) -> void {
			sz[v] = 1;
			
			for(auto to : adj[v]) {
				if(to == p || del[to]) continue;
				self(self, to, v);
				sz[v] += sz[to];
			}
		};
		
		auto ctr = [&](auto &&self, int v, int p) -> int {
			for(auto to : adj[v]) {
				if(to == p || del[to]) continue;
				
				if(2 * sz[to] > SZ) {
					return self(self, to, v);
				}
			}
			
			return v;
		};
		
		auto dfs = [&](auto &&self, int v, int p, int d) -> void {
			roots[v].push_back({r, d});
			
			for(auto to : adj[v]) {
				if(to == p || del[to]) continue;
				self(self, to, v, d + 1);
			}
		};
		
		auto dec = [&](auto &&self, int v) -> void {
			asi(asi, v, v);
			
			SZ = sz[v];
			
			r = ctr(ctr, v, v);
			
			dfs(dfs, r, r, 0);
			
			del[r] = true;
			
			for(auto to : adj[r]) {
				if(!del[to]) self(self, to);
			}
		};
		
		dec(dec, 0);
	}
	
	// cout << nl;
	
	for(int v = 0; v < n; v++) {
		assert( (int)roots[v].size() < 20 );
		// cout << "roots: " << v + 1 << nl;
		// for(auto [r, d] : roots[v]) {
			// cout << r + 1 << ' ' << d << nl;
		// }
		// cout << nl;
	}
	
	vector<int> f(n, inf), dp(n, inf);
	
	int tot = 0;
	
	auto update = [&](int v) {
		for(auto &[r, d] : roots[v]) {
			chmin(f[r], dp[v] + d);
		}
	};
	
	auto get = [&](int v) {
		int res = inf;
		
		for(auto &[r, d] : roots[v]) {
			chmin(res, f[r] + d);
		}
		
		return res;
	};
	
	x[0] = a;
	
	dp[b] = 0;
	update(b);
	
	for(int i = 1; i <= q; i++) {
		int C = dist(x[i], x[i - 1]);
		
		chmin(dp[x[i - 1]], get(x[i]) - C);
		update(x[i - 1]);
		
		tot += C;
	}
	
	cout << *min_element(dp.begin(), dp.end()) + tot << nl;
}

/**
4 5
3 4
2 1
3 2
4 2
3 1 4 1 2

**/

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
