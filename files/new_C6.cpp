#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;
using lint =__int128;

const int N = 3e5 + 5, pr = 31, mod_small = 1e9 + 7, mod = mod_small * mod_small;

int pw[N + 1];

int mul(int a, int b) {
	return (lint)a * b % mod;
}

int add(int a, int b) { // a < mod || b < mod
	return a + b - mod * (a + b >= mod);
}

void solve() {
	int n; cin >> n;
	
	string s, t; cin >> s >> t;
	
	// if(s[0] == t[0] && count(s.begin(), s.end(), s[0]) == n && count(t.begin(), t.end(), t[0]) == n) {
		// int ans = 0;
		
		// for(int len = 1; len <= n; len++) {
			// ans += (n - len + 1) * (n - len + 1);
		// }
		
		// cout << ans << nl;
		// return;
	// }
	
	vector<int> spref(n + 1), tpref(n + 1);
	
	for(int i = 0; i < n; i++) {
		spref[i + 1] = add(spref[i], mul(s[i], pw[i]));
		tpref[i + 1] = add(tpref[i], mul(t[i], pw[i]));
	}
	
	auto check = [&](int ls, int rs, int lt, int rt) -> bool {
		rs++, rt++;
		int shash = mul(add(spref[rs], mod - spref[ls]), pw[N - ls]);
		int thash = mul(add(tpref[rt], mod - tpref[lt]), pw[N - lt]);
		return shash == thash;
	};
	
	vector<int> p(n);
	
	for(int i = 0; i < n; i++) {
		for(int j = i; j > 0; j--) {
			if(check(0, j - 1, i - j + 1, i)) {
				p[i] = j;
				break;
			}
		}
	}
	
	for(int i = 0; i < n; i++) cout << p[i] << ' ';
	
	cout << nl;
	
	// for(int i = n - 1; i >= 0; i--) {
		
	// }
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	pw[0] = 1;
	
	for(int i = 1; i <= N; i++) pw[i] = mul(pw[i - 1], pr);
	
	solve();
}
