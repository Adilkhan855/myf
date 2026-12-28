#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int inf = 1e9 + 5;

void solve() {
	int n; cin >> n;
	
	vector<array<int, 2>> a(n);
	
	for(auto &[x, y] : a) cin >> x >> y;
	
	sort(a.begin(), a.end());
	
	vector<int> mx(n + 1, -inf), mn(n + 1, inf);
	
	for(int i = 0; i < n; i++) {
		mx[i + 1] = max(mx[i], a[i][1]);
		mn[i + 1] = min(mn[i], a[i][1]);
	}
	
	// cout << "a: " << nl;
	
	// for(auto [x, y] : a) {
		// cout << x << ' ' << y << nl;
	// }
	
	// cout << nl;
	
	auto check = [&](int d) {
		for(int i = 0; i < n; i++) {
			auto [x, y] = a[i];
			
			int j = upper_bound(a.begin(), a.end(), array<int, 2>{x - d, inf}) - a.begin();
			
			if(j > 0 && (abs(y - mn[j]) >= d || abs(y - mx[j]) >= d)) {
				return true;
			}
		}
		
		return false;
	};
	
	int l = 0, r = inf;
	
	while(l < r) {
		int mid = (l + r + 1) >> 1;
		
		// cout << "here: " << mid << ' ' << check(mid) << nl;
		
		if(check(mid)) l = mid;
		else r = mid - 1;
	}
	
	cout << l << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
