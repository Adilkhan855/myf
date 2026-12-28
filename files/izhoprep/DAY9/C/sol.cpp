#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

void solve() {
	int n, m; cin >> n >> m;
	
	vector<int> r(n), real(n);
	
	iota(r.begin(), r.end(), 0);
	
	for(int i = 0; i < m; i++) {
		int u, v; cin >> u >> v;
		
		u--, v--;
		
		r[u] = v;
		real[u] = true;
	}
	
	vector<vector<int>> radj(n);
	
	for(int i = 0; i < n; i++) {
		radj[r[i]].push_back(i);
	}
	
	vector<int> used(n);
	
	auto dfs = [&](auto &&self, int v) -> void {
		used[v] = true;
		for(auto to : radj[v]) {
			if(!used[to]) {
				self(self, to);
			}
		}
	};
	
	int cnt = 1;
	
	for(int i = 0; i < n; i++) {
		if(!used[i]) {
			int a = r[i], b = r[r[i]];
			
			while(a != b) {
				a = r[a];
				b = r[r[b]];
			}
			
			do {
				used[a] = true;
				a = r[a];
			} while(a != b);
			
			vector<int> c;
			
			do {
				dfs(dfs, a);
				c.push_back(a);
				a = r[a];
			} while(a != b);
			
			if(c.size() == 1) {
				cnt += real[c[0]];
			} else {
				cnt++;
			}
		}
	}
	
	if(cnt & 1) {
		cout << "Mistletoe: Time to go home!" << nl;
	} else {
		cout << "Daddy: We should have a date..." << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
