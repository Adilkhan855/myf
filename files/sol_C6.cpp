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
	
	int ans = 0;
	
	for(int ls = 0; ls < n; ls++) {
		for(int rt = n - 1; rt >= ls; rt--) {
			{
				// cout << nl;
				// cout << "here1: " << nl;
				// cout << ls + 1 << ' ' << rt + 1 << nl;
				// cout << ls + 1 << ' ' << rt + 1 << nl;
				ans++;
			}
			
			for(int rs = ls; ls < rt - (rs - ls); rs++) {
				// if(n > 100 && rs - ls > 100) {
					// break;
				// }
				
				int lt = rt - (rs - ls);
				if(check(ls, rs, lt, rt)) {
					// cout << nl;
					// cout << "here2: " << nl;
					// cout << rs + 2 << ' ' << rt + 1 << nl;
					// cout << ls + 1 << ' ' << lt << nl;
					// cout << nl;
					// cout << ls + 1 << ' ' << rs + 1 << nl;
					// cout << lt + 1 << ' ' << rt + 1 << nl;
					ans++;
				}
				swap(ls, lt);
				swap(rs, rt);
				if(check(ls, rs, lt, rt)) {
					// cout << nl;
					// cout << "here2: " << nl;
					// cout << rs + 2 << ' ' << rt + 1 << nl;
					// cout << ls + 1 << ' ' << lt << nl;
					// cout << nl;
					// cout << ls + 1 << ' ' << rs + 1 << nl;
					// cout << lt + 1 << ' ' << rt + 1 << nl;
					ans++;
				}
				swap(ls, lt);
				swap(rs, rt);
			}
			if(s[rt] != t[rt]) break;
		}
		if(s[ls] != t[ls]) break;
	}
	
	// cout << nl;
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	pw[0] = 1;
	
	for(int i = 1; i <= N; i++) pw[i] = mul(pw[i - 1], pr);
	
	solve();
}
