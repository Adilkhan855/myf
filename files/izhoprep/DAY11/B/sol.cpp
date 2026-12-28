#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;
using ar = array<int, 2>;

const int inf = 1e18 + 5, mod = 1e9 + 7;

int mul(int a, int b) {
	return a * b % mod;
}

void add_self(int &a, const int &b) {
	a += b;
	if(a >= mod) a -= mod;
	if(a < 0) a += mod;
}

void solve() {
	int n, m; cin >> n >> m;
	
	int s, t; cin >> s >> t;
	
	s--, t--;
	
	vector<vector<ar>> adj(n);
	
	for(int i = 0; i < m; i++) {
		int u, v, w; cin >> u >> v >> w;
		
		u--, v--;
		
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	}
	
	// assert(false);
	
	auto get = [&](int st, vector<int> &d, vector<int> &dp) -> void {
		set<ar> pq;
		
		fill(d.begin(), d.end(), inf);
		fill(dp.begin(), dp.end(), 0);
		
		d[st] = 0;
		dp[st] = 1;
		
		pq.insert({d[st], st});
		
		while(!pq.empty()) {
			auto [d_v, v] = *pq.begin();
			pq.erase(pq.begin());
			
			for(auto [to, c] : adj[v]) {
				if(d[to] > d[v] + c) {
					pq.erase({d[to], to});
					d[to] = d[v] + c;
					dp[to] = dp[v];
					pq.insert({d[to], to});
				} else if(d[to] == d[v] + c) {
					add_self(dp[to], dp[v]);
				}
			}
		}
	};
	
	vector<int> sd(n), sdp(n);
	vector<int> td(n), tdp(n);
	
	get(s, sd, sdp);
	get(t, td, tdp);
	
	assert(sd[t] == td[s]);
	
	int X = sd[t];
	
	assert(sdp[t] == tdp[s]);
	
	int cnt = sdp[t];
	
	int ans = mul(cnt, cnt), ans2 = 0;
	
	for(int v = 0; v < n; v++) {
		if(X % 2 == 0 && sd[v] == X / 2 && td[v] == X / 2) {
			int cur = mul(sdp[v], tdp[v]);
			add_self(ans2, mul(cur, cur));
		}
		
		for(auto [to, c] : adj[v]) {
			if(sd[v] + td[to] + c > X) continue;
			
			assert(sd[v] + td[to] + c == X);
			
			if(2 * sd[v] < X && 2 * td[to] < X) {
				int cur = mul(sdp[v], tdp[to]);
				add_self(ans2, mul(cur, cur));
			}
		}
	}
	
	// cout << ans2 << nl;
	
	ans = ((ans - ans2) % mod + mod) % mod;
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
