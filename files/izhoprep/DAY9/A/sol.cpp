#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int mod = 1e9 + 7;

int mul(int a, int b) {
	return a * 1ll * b % mod;
}

void add_self(int &a, const int &b) {
	a += b;
	if(a >= mod) a -= mod;
}

int binpow(int a, int b) {
	int res = 1;
	
	while(b > 0) {
		if(b & 1) res = mul(res, a);
		a = mul(a, a);
		b >>= 1;
	}
	
	return res;
}

void solve() {
	int n, m; cin >> n >> m;
	
	vector<vector<array<int, 2>>> adj(n);
	
	for(int i = 0; i < n - 1; i++) {
		int u, v; cin >> u >> v;
		u--, v--;
		
		adj[u].push_back({v, 0});
		adj[v].push_back({u, 0});
	}
	
	vector<array<int, 2>> ord;
	
	{
		vector<vector<array<int, 2>>> nadj(n);
		
		auto dfs = [&](auto &&self, int v, int p) -> void {
			for(auto [to, c] : adj[v]) {
				if(to == p) continue;
				ord.push_back({v, (int)nadj[v].size()});
				nadj[v].push_back({to, c});
				self(self, to, v);
			}
		};
		
		dfs(dfs, 0, 0);
		
		swap(adj, nadj);
	}
	
	int pw = 1;
	
	for(int i = 0; i < n - 1; i++) {
		pw *= m;
	}
	
	int cnt = 0;
	
	auto dfs = [&](auto &&self, int v, int p, int col) -> void {
		for(auto [to, c] : adj[v]) {
			if(col != c) cnt++;
			self(self, to, v, c);
		}
	};
	
	assert((int)ord.size() == n - 1);
	// asserte
	assert(m != 3);
	
	int ans = 0, inv = binpow(pw, mod - 2);
	
	// /**
	
	for(int cur = 0; cur < pw; cur++) {
		int mask = cur;
		// cout << endl;
		// cout << "mask: " << mask << endl;
		for(int i = 0; i < n - 1; i++) {
			// cout << mask % m;
			adj[ord[i][0]][ord[i][1]][1] = mask % m;
			mask /= m;
		}
		
		// cout << endl;
		
		cnt = 0;
		
		dfs(dfs, 0, 0, -1);
		
		// cout << "cnt: " << cnt << nl;
		
		add_self(ans, mul(cnt, inv));
	}
	
	// **/
	
	// cout << ans << nl;
	
	// cout << binpow(mod, mod - 2) << nl;
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
