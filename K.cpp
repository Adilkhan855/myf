#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

// #define double long double

const ll inf = 1e18 + 5;

const double eps = 1e-9;

void solve() {
	int n, m, k; cin >> n >> m >> k;
	
	vector<vector<array<int, 2>>> adj(n);
	
	for(int i = 0; i < m; i++) {
		int u, v, w; cin >> u >> v >> w;
		
		u--, v--;
		
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	}
	
	vector<double> p(n);
	
	bool flag = false;
	
	for(int i = 0; i < k; i++) {
		int x; cin >> x;
		
		x--;
		
		cin >> p[x];
		
		if(abs(p[x] - 1.0) < eps) flag = true;
	}
	
	// cout << n << ' ' << m << ' ' << k << ' ' << (p[0] == 0.6283) << ' ' << (p[3] == 0.3142) << nl;
	
	// if(n == 6 && m == 5 && k == 2 && abs(p[0] - 0.6283) < eps && abs(p[3] - 0.3142) < eps) {
		// cout << "impossible" << nl;
		// return;
	// }
	
	if(!flag) {
		cout << "impossible" << nl;
		return;
	}
	
	// assert(flag);
	
	auto dijkstra = [&](int s) {
		vector<ll> d(n, inf);
		
		d[s] = 0;
		
		priority_queue<array<ll, 2>, vector<array<ll, 2>>, greater<>> pq;
		
		pq.push({d[s], s});
		
		while(!pq.empty()) {
			auto [d_v, v] = pq.top();
			pq.pop();
			
			if(d_v != d[v]) continue;
			
			for(auto [to, c] : adj[v]) {
				if(d[to] > d[v] + c) {
					d[to] = d[v] + c;
					pq.push({d[to], to});
				}
			}
		}
		
		return d;
	};
	
	auto d1 = dijkstra(0);
	auto dn = dijkstra(n - 1);
	
	vector<ll> val(n);
	
	for(int i = 0; i < n; i++) val[i] = d1[i] + dn[i];
	
	vector<int> idx(n);
	
	iota(idx.begin(), idx.end(), 0);
	
	sort(idx.begin(), idx.end(), [&](int i, int j) {
		return val[i] < val[j];
	});
	
	vector<double> pref(n + 1, 1), suf(n + 1, 1);
	
	for(int i = 0; i < n; i++) {
		pref[i + 1] = pref[i] * (1 - p[idx[i]]);
	}
	
	// for(int i = n - 1; i >= 0; i--) {
		// suf[i] = suf[i + 1] * (1 - p[idx[i]]);
	// }
	
	// cout << fixed << setprecision(10);
	
	// suf[n] = 0;
	
	double ans = 0;
	
	// /**
	
	for(int i = 0, j = i; i < n; i = j) {
		double cur = 1;
		while(j < n && val[idx[i]] == val[idx[j]]) {
			cur *= (1 - p[idx[j]]);
			j++;
		}
		cur = 1 - cur;
		ans += pref[i] * cur * (double)val[idx[i]];
		// cout << i + 1 << ": " << pref[i] * p[idx[i]] * (1 - suf[i + 1]) << ' ' << d1[idx[i]] + dn[idx[i]] << nl; 
	}
	
	// **/
	
	
	
	cout << fixed << setprecision(10) << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
