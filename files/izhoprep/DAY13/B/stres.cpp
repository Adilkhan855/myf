#include <bits/stdc++.h>

using namespace std;

#define nl endl
#define int long long

using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rnd(l, r) uniform_int_distribution<int>(l, r)(rng)

bool chmin(int &a, const int &b) {
	return a > b ? a = b, true : false;
}

const int inf = 1e13 + 5;

// /**
auto fast(int n, int q, int a, int b, vector<array<int, 2>> edges, vector<int> x) {
	// int n, q, a, b; cin >> n >> q >> a >> b;
	
	a--, b--;
	
	vector<vector<int>> adj(n);
	
	for(auto &[u, v] : edges) {
		// int u, v; cin >> u >> v;
		
		u--, v--;
		
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
	vector<int> d(n), tin(n), tout(n);
	
	vector jmp(n, vector(20, 0ll));
	
	int timer = -1;
	
	vector<int> pos(n);
	
	// vector<int> euler;
	
	auto dfs = [&](auto &&self, int v, int p) -> void {
		tin[v] = ++timer;
		
		pos[tin[v]] = v;
		
		jmp[v][0] = p;
		
		for(int i = 1; i < 20; i++) {
			jmp[v][i] = jmp[ jmp[v][i - 1] ][i - 1];
		}
		
		// euler.push_back(v);
		
		for(auto to : adj[v]) {
			if(to == p) continue;
			d[to] = d[v] + 1;
			self(self, to, v);
		}
		
		// euler.push_back(v);
		
		tout[v] = timer;
	};
	
	dfs(dfs, 0, 0);
	
	// cout << "euler: ";
	
	// for(int i = 0; i < (int)euler.size(); i++) {
		// cout << i + 1 << ' ';
	// }
	// cout << nl;
	
	// cout << "euler: ";
	
	// for(auto v : euler) cout << v + 1 << ' ';
	// cout << nl;
	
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
	
	// cout << nl;
	// cout << "here: " << nl;
	
	// for(int i = 0; i < n; i++) {
		// cout << i + 1 << ": " << tin[i] + 1 << ' ' << tout[i] + 1 << nl;
	// }
	// cout << nl;
	
	// vector<int> x(q + 1);
	
	x[0] = a;
	
	for(int i = 1; i <= q; i++) {
		// cin >> x[i];
		x[i]--;
	}
	
	vector<int> f(n, inf), dp(n, inf);
	
	dp[ tin[b] ] = 0;
	f[ tin[b] ] = dist(b, x[1]);
	
	for(int i = 1; i <= q; i++) {
		int C = dist(x[i - 1], x[i]);
		
		for(int v = 0; v < n; v++) {
			dp[v] += C;
		}
		
		int mn = inf;
		
		for(int v = 0; v < n; v++) {
			mn = min(mn, f[v]);
		}
		
		dp[ tin[x[i - 1]] ] = min(dp[ tin[x[i - 1]] ], mn);
		
		// cout << "i: " << i << endl;
		
		if(i + 1 <= q) {
			// for(int v = 0; v < n; v++) {
				// f[ tin[v] ] += C + (dist(v, x[i + 1]) - dist(v, x[i]));
			// }
			
			// f[ tin[x[i - 1]] ] = dp[ tin[x[i - 1]] ] + dist(x[i - 1], x[i + 1]);
			
			for(int v = 0; v < n; v++) {
				f[v] += C;
			}
			
			vector<int> cur(n);
			
			int L = LCA(x[i], x[i + 1]);
			
			int D = d[x[i + 1]] - d[x[i]]; // (d[x[i + 1]] - d[L]) - (d[x[i]] - d[L])
			
			// cout << "D: " << D << nl;
			
			for(int v = 0; v < n; v++) {
				cur[v] += D;
			}
			
			for(int v = x[i], s = d[x[i]] - d[L]; v != L; v = jmp[v][0], s--) {
				cur[tin[v]] += 2 * s;
			}
			
			// for(int v = tin[x[i]] + 1; v <= tout[x[i]]; v++) {
				// cur[v] += 2 * (d[x[i]] - d[L]);
			// }
			
			// cout << "here: " << tin[L] + 1 << ' ' << tin[x[i]] << ' ' << "+d" << nl;
			
			// for(int v = tin[L], d = 0; v < tin[x[i]]; v++, d += 2) {
				// cur[v] += d;
			// }
			
			// cout << "here: " << tin[x[i]] + 1 << ' ' << tout[x[i]] + 1 << ' ' << 2 * (d[x[i]] - d[L]) << nl;
			
			for(int v = 0; v < n; v++) {
				if(upper(x[i], v) && v != x[i]) {
					cur[tin[v]] += 2 * (d[x[i]] - d[L]);
				}
			}
			
			for(int v = x[i + 1], s = d[x[i + 1]] - d[L]; v != L; v = jmp[v][0], s--) {
				cur[tin[v]] -= 2 * s;
			}
			
			// for(int v = tin[x[i + 1]] + 1; v <= tout[x[i + 1]]; v++) {
				// cur[v] -= 2 * (d[x[i + 1]] - d[L]);
			// }
			
			// cout << "here: " << tin[L] + 1 << ' ' << tin[x[i + 1]] << ' ' << "-d" << nl;
			
			// for(int v = tin[L], d = 0; v < tin[x[i + 1]]; v++, d += 2) {
				// cur[v] -= d;
			// }
			
			// cout << "here: " << tin[x[i + 1]] + 1 << ' ' << tout[x[i + 1]] + 1 << ' ' << 2 * (d[x[i + 1]] - d[L]) << nl;
			
			for(int v = 0; v < n; v++) {
				if(upper(x[i + 1], v) && v != x[i + 1]) {
					cur[tin[v]] -= 2 * (d[x[i + 1]] - d[L]);
				}
			}
			
			// for(int v = 0; v < n; v++) {
				// cout << cur[tin[v]] << ' ';
			// }
			// cout << endl;
			
			// for(int v = 0; v < n; v++) {
				// cout << dist(v, x[i + 1]) - dist(v, x[i]) << ' ';
			// }
			// cout << endl;
			
			for(int t = 0; t < n; t++) {
				f[t] += cur[t];
				
				// int v = pos[t];
				// assert( cur[t] == dist(v, x[i + 1]) - dist(v, x[i]) );
			}
			
			f[ tin[x[i - 1]] ] = dp[ tin[x[i - 1]] ] + dist(x[i - 1], x[i + 1]);
		}
	}
	
	// cout << *min_element(dp.begin(), dp.end()) << nl;
	return *min_element(dp.begin(), dp.end());
}

auto slow(int n, int q, int a, int b, vector<array<int, 2>> edges, vector<int> x) {
	// int n, q, a, b; cin >> n >> q >> a >> b;
	
	a--, b--;
	
	vector<vector<int>> adj(n);
	
	for(auto &[u, v] : edges) {
		// int u, v; cin >> u >> v;
		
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
	
	// vector<int> x(q + 1);
	
	x[0] = a;
	
	for(int i = 1; i <= q; i++) {
		// cin >> x[i];
		x[i]--;
	}
	
	vector dp(q + 1, vector(n, inf));
	
	dp[0][b] = 0;
	
	for(int i = 1; i <= q; i++) {
		int dist1 = dist(x[i], x[i - 1]);
		
		for(int v = 0; v < n; v++) {
			chmin(dp[i][v], dp[i - 1][v] + dist1);
			chmin(dp[i][x[i - 1]], dp[i - 1][v] + dist(v, x[i]));
		}
	}
	
	// cout << *min_element(dp[q].begin(), dp[q].end()) << nl;
	return *min_element(dp[q].begin(), dp[q].end());
}
// **/

void solve() {
	int n = rnd(1, 5);
	
	vector<array<int, 2>> edges;
	
	for(int i = 2; i <= n; i++) {
		edges.push_back({i, rnd(1, i - 1)});
	}
	
	int q = rnd(1, 5);
	
	vector<int> x(q + 1);
	
	for(int i = 1; i <= q; i++) x[i] = rnd(1, n);
	
	int a = rnd(1, n), b = rnd(1, n);
	
	// /**
	auto F = fast(n, q, a, b, edges, x);
	
	auto S = slow(n, q, a, b, edges, x);
	
	if(F != S) {
		cout << "WA: " << nl;
		
		cout << n << ' ' << q << nl;
		
		cout << a << ' ' << b << nl;
		
		for(auto &[u, v] : edges) {
			cout << u << ' ' << v << nl;
		}
		
		for(int i = 1; i <= q; i++) cout << x[i] << ' ';
		cout << nl;
		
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
