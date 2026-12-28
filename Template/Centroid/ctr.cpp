#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

void solve() {
	int n; cin >> n;
	
	vector<vector<int>> adj(n);
	
	for(int i = 0; i < n - 1; i++) {
		int u, v; cin >> u >> v;
		
		u--, v--;
		
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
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
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
