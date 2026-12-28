#include <bits/stdc++.h>

using namespace std;

#define nl endl
#define int long long

using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rnd(l, r) uniform_int_distribution<int>(l, r)(rng)

const int inf = 1e9 + 5;

// /**
auto fast(int n, vector<array<int, 2>> edges) {
	// int n; cin >> n;
	
	vector<vector<int>> adj(n);
	
	// for(int i = 0; i < n - 1; i++) {
		// int u, v; cin >> u >> v;
		
		// u--, v--;
		
		// adj[u].push_back(v);
		// adj[v].push_back(u);
	// }
	
	for(auto &[u, v] : edges) {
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
	
	// for(auto &x : E) cout << x << ' ';
	// cout << nl;
	
	return *max_element(E.begin(), E.end());
}

auto slow(int n, vector<array<int, 2>> edges) {
	// int n; cin >> n;
	
	vector<vector<int>> adj(n);
	
	// for(int i = 0; i < n - 1; i++) {
		// int u, v; cin >> u >> v;
		
		// u--, v--;
		
		// adj[u].push_back(v);
		// adj[v].push_back(u);
	// }
	
	for(auto &[u, v] : edges) {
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
	
	// for(auto &x : E) cout << x << ' ';
	// cout << nl;
	
	return *max_element(E.begin(), E.end());
}
// **/

void solve() {
	int n = rnd(1, 8);
	
	vector<array<int, 2>> edges;
	
	for(int i = 2; i <= n; i++) {
		edges.push_back({i, rnd(1, i - 1)});
	}
	
	// /**
	auto F = fast(n, edges);
	
	auto S = slow(n, edges);
	
	if(F != S) {
		cout << "WA: " << nl;
		
		cout << n << nl;
		
		for(auto [u, v] : edges) {
			cout << u << ' ' << v << nl;
		}
		
		cout << "Your answer: " << nl;
		
		cout << F << nl;
		
		cout << "Correct answer: " << nl;
		
		cout << S << nl;
		
		exit(0);
	}
	// **/
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int tt = 1; true; tt++) {
		solve();
		cout << "Passed tests: " << tt << nl;
	}
}
