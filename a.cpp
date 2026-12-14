#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

void solve() {
	int n; cin >> n;
	
	vector<int> a(n);
	
	for(auto &x : a) cin >> x, x--;
	
	set<int> st;
	
	for(int i = 0; i < n; i++) st.emplace(i);
	
	vector<array<int, 2>> ans;
	
	for(int i = 0; i < n; i++) {
		vector<array<int, 2>> t;
		
		for(auto &x : st) {
			if(x > a[i]) {
				ans.push_back({x, a[i]});
				t.push_back({a[i], x});
			}
		}
		
		reverse(t.begin(), t.end());
		
		for(auto &p : t) {
			ans.push_back(p);
		}
		
		vector<array<int, 2>> p;
		
		for(auto &x : st) {
			if(x < a[i]) {
				p.push_back({a[i], x});
			}
		}
		
		reverse(p.begin(), p.end());
		
		for(auto &x : p) ans.push_back(x);
		
		st.erase(a[i]);
	}
	
	cout << ans.size() << nl;
	
	for(auto &[x, y] : ans) cout << x + 1 << ' ' << y + 1 << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
