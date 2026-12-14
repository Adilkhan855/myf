#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

const ll inf = 1e18 + 5;

void solve() {
	int n, m, q; cin >> n >> m >> q;
	
	vector<array<ll, 2>> h(n);
	
	for(int i = 0; i < n; i++) cin >> h[i][1];
	
	for(int i = 0; i < n; i++) cin >> h[i][0];
	
	vector<int> l(m);
	
	for(auto &x : l) cin >> x;
	
	vector<array<ll, 2>> t(q);
	
	for(int i = 0; i < q; i++) {
		cin >> t[i][0];
		t[i][1] = i;
	}
	
	sort(h.begin(), h.end());
	
	vector<ll> hpref(n + 1);
	
	for(int i = 0; i < n; i++) {
		hpref[i + 1] = hpref[i] + h[i][1];
	}
	
	vector<ll> lpref(m + 1);
	
	for(int i = 0; i < m; i++) {
		lpref[i + 1] = lpref[i] + l[i];
	}
	
	vector<ll> hsuf(n + 1, inf);
	
	for(int i = n - 1; i >= 0; i--) {
		hsuf[i] = min(hsuf[i + 1], h[i][0] - hpref[i + 1]);
	}
	
	vector<ll> prefmx = hsuf;
	
	for(int i = 1; i <= n; i++) {
		prefmx[i] = max(prefmx[i], prefmx[i - 1]);
	}
	
	// cout << nl;
	
	// cout << "hpref[i]" << ' ' << "hsuf[i]" << nl;
	
	// for(int i = 0; i <= n; i++) {
		// cout << hpref[i] << ' ' << hsuf[i] << nl;
	// }
	
	// cout << nl;
	
	vector<int> ans(q);
	
	for(auto [tk, j] : t) {
		auto check = [&](int cnt) {
			ll k = lpref[cnt];
			
			int j = upper_bound(hpref.begin(), hpref.end(), tk - k) - hpref.begin();
			
			return j != 0 && prefmx[j - 1] >= k;
			
			// for(int i = 0; i <= n; i++) {
				// if(hpref[i] <= tk - k && hsuf[i] >= k) {
					// return true;
				// }
			// }
			
			// return false;
		};
		
		int l = 0, r = m;
		
		while(l < r) {
			int mid = (l + r + 1) >> 1;
			
			if(check(mid)) {
				l = mid;
			} else {
				r = mid - 1;
			}
		}
		
		ans[j] = l;
	}
	
	for(auto &x : ans) cout << x << ' ';
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int tt; cin >> tt;
	while(tt--) solve();
}
