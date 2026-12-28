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
	
	int r = 0;
	
	vector<int> d(n), mxd(n);
	
	{
		auto dfs = [&](auto &&self, int v, int p) -> void {
			mxd[v] = d[v];
			
			for(auto to : adj[v]) {
				if(to == p) continue;
				d[to] = d[v] + 1;
				self(self, to, v);
				mxd[v] = max(mxd[v], mxd[to]);
			}
		};
		
		dfs(dfs, r, r);
	}
	
	{
		auto find = [&](auto &&self, int v, int p) -> int {
			int u = -1;
			
			for(auto to : adj[v]) {
				if(to == p) continue;
				
				if(u == -1 || (mxd[u] < mxd[to])) {
					u = to;
				}
			}
			
			if(u == -1) return v;
			
			return self(self, u, v);
		};
		
		r = find(find, r, r);
	}
	
	fill(d.begin(), d.end(), 0);
	fill(mxd.begin(), mxd.end(), 0);
	
	{
		auto dfs = [&](auto &&self, int v, int p) -> void {
			mxd[v] = d[v];
			
			for(auto to : adj[v]) {
				if(to == p) continue;
				d[to] = d[v] + 1;
				self(self, to, v);
				mxd[v] = max(mxd[v], mxd[to]);
			}
		};
		
		dfs(dfs, r, r);
	}
	
	vector<int> E(n);
	
	// cout << "root: " << r + 1 << nl;
	
	{
		int cur = 1;
		
		auto dfs = [&](auto &&self, int v, int p) -> void {
			E[v] = cur;
			
			vector<int> ord;
			
			for(auto to : adj[v]) {
				if(to == p) continue;
				ord.push_back(to);
			}
			
			sort(ord.begin(), ord.end(), [&](int u, int v) {
				return mxd[u] < mxd[v];
			});
			
			int prev = d[v];
			
			for(auto to : ord) {
				cur++;
				cur += prev - d[v];
				self(self, to, v);
				prev = mxd[to];
			}
		};
		
		dfs(dfs, r, r);
	}
	
	for(auto &x : E) cout << x << ' ';
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
