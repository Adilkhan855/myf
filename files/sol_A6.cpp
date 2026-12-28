#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

void solve() {
	int n; cin >> n;
	
	vector<int> a(n);
	
	for(auto &x : a) cin >> x;
	
	bool s2 = true;
	
	for(auto x : a) {
		if(__builtin_popcount(x) != 1) {
			s2 = false;
			break;
		}
	}
	
	if(s2) {
		set<int> st;
		for(int i = 0; i < n; i++) {
			st.emplace(a[i]);
			cout << st.size() << nl;
		}
		return;
	}
	
	set<int> st;
	
	for(int i = 0; i < n; i++) {
		st.emplace(a[i]);
		vector<int> b;
		for(auto &x : st) b.push_back(x);
		int m = b.size();
		int ans = 1;
		do {
			int g = b[0];
			for(int j = 1; j < m; j++) {
				if(g == gcd(g, b[j])) break;
				ans = max(ans, j + 1);
				g = gcd(g, b[j]);
			}
		} while(next_permutation(b.begin(), b.end()));
		cout << ans << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
