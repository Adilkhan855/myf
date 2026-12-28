#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

void solve() {
	int n; cin >> n;
	
	vector<int> a(n), b(n);
	
	for(auto &x : a) cin >> x, x--;
	for(auto &x : b) cin >> x, x--;
	
	// for(int i = 0; i < n; i++) {
		// for(int j = i + 1; j < n; j++) {
			// if(pos_a[j] < pos_a[i] && pos_b[j] > pos_b[i]) {
				// cout << "here: " << i + 1 << ' ' << j + 1 << nl;
				// cout << "NO" << nl;
				// return;
			// }
		// }
	// }
	
	// auto init_a = a;
	
	vector<int> used(n);
	
	for(int i = 0; i < n; i++) {
		if(a[i] == b[i]) used[i] = true;
	}
	
	vector<array<int, 2>> ans;
	
	bool flag = false	;
	
	auto rec = [&](auto &&self) -> void {
		if(flag) return;
		
		if(a == b) {
			flag = true;
			cout << "YES" << nl;
			cout << ans.size() << nl;
			for(auto [i, j] : ans) {
				cout << i + 1 << ' ' << j + 1 << nl;
			}
			return;
		}
		
		for(int i = 0; i < n && !flag; i++) {
			if(used[i]) continue;
			for(int j = i + 1; j < n && !flag; j++) {
				if(used[j]) continue;
				if(a[i] < a[j]) {
					swap(a[i], a[j]);
					ans.push_back({i, j});
					if(a[i] == b[i]) used[i] = true;
					if(a[j] == b[j]) used[j] = true;
					self(self);
					used[i] = used[j] = false;
					ans.pop_back();
					swap(a[i], a[j]);
				}
			}
		}
	};
	
	rec(rec);
	
	if(!flag) {
		cout << "NO" << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int tt; cin >> tt;
	while(tt--) solve();
}
