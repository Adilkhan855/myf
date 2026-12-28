#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

const int inf = 1e9 + 5;

void solve() {
	int n; cin >> n;
	
	vector<deque<int>> a(n);
	
	vector<int> k(n);
	
	vector<int> ans;
	
	for(int i = 0; i < n; i++) {
		cin >> k[i];
		
		a[i].resize(k[i]);
		
		for(auto &x : a[i]) {
			cin >> x;
			ans.push_back(x);
		}
	}
	
	sort(ans.begin(), ans.end());
	
	cout << ans.size() << nl;
	
	for(auto &x : ans) cout << x << ' ';
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
