#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

void solve() {
	int n; cin >> n;
	
	string s, t; cin >> s >> t;
	
	int ans = 0;
	
	for(int l1 = 0; l1 < n; l1++) {
		for(int r1 = l1; r1 < n; r1++) {
			for(int l2 = 0; l2 + (r1 - l1) < n; l2++) {
				int r2 = l2 + (r1 - l1);
				string _s, _t;
				for(int i = 0; i < n; i++) {
					if(i < l1 || i > r1) _s += s[i];
					if(i < l2 || i > r2) _t += t[i];
				}
				if(_s == _t) {
					cout << nl;
					cout << "here: " << nl;
					cout << l1 + 1 << ' ' << r1 + 1 << nl;
					cout << l2 + 1 << ' ' << r2 + 1 << nl;
					ans++;
				}
				// ans += (_s == _t);
			}
		}
	}
	
	cout << nl;
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
