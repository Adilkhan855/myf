#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int inf = 1e18 + 5;

void solve() {
	int n; cin >> n;
	
	vector<int> A(n);
	
	for(auto &x : A) cin >> x;
	
	vector<int> pref(n + 1), suf(n + 1);
	
	for(int i = 0; i < n; i++) {
		pref[i + 1] = pref[i] + A[i];
	}
	
	for(int i = n - 1; i >= 0; i--) {
		suf[i] = suf[i + 1] + A[i];
	}
	
	auto valid1 = [&](int i, int j) {
		return j >= 1 && j < i;
	};
	
	auto valid2 = [&](int i, int j) {
		return j > i && j <= n - 1;
	};
	
	int ans = inf;
	
	auto chmin = [&](int i, int j1, int j2) {
		if(!valid1(i, j1) || !valid2(i, j2)) return;
		
		int a = pref[j1], b = suf[j1] - suf[i];
		int c = pref[j2] - pref[i], d = suf[j2];
		
		ans = min(ans, max({a, b, c, d}) - min({a, b, c, d}));
	};
	
	// for(int i = 0; i <= n; i++) {
		// cout << i << ' ';
	// }
	
	// cout << endl;
	
	// for(int i = 0; i <= n; i++) {
		// cout << pref[i] << ' ';
	// }
	
	// cout << endl;
	
	// for(int i = 0; i <= n; i++) {
		// cout << suf[i] << ' ';
	// }
	
	// cout << endl;
	
	for(int i = 2, j1 = 1; i <= n - 2; i++) {
		// cout << endl;
		// cout << i << ": " << endl;
		
		while(j1 < i && pref[j1] <= suf[j1] - suf[i]) {
			j1++;
		}
		
		auto check = [&](int j) {
			return pref[j] - pref[i] > suf[j];
		};
		
		int l = i + 1, r = n - 1;
		
		while(l < r) {
			int mid = (l + r) >> 1;
			
			// cout << l << ' ' << r << ' ' << mid << endl;
			// cout << pref[mid] - pref[i] << ' ' << suf[mid] << endl;
			
			if(check(mid)) r = mid;
			else l = mid + 1;
		}
		
		int j2 = r;
		
		for(int d1 = 0; d1 < 2; d1++) {
			for(int d2 = 0; d2 < 2; d2++) {
				chmin(i, j1 - d1, j2 - d2);
			}
		}
		
		// cout << nl;
		// cout << "here: " << j1 << ' ' << pref[j1] << ' ' << suf[j1] - suf[i] << nl;
	}
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
