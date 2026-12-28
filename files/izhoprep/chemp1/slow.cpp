#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int mod = 46021;

int mul(int a, int b) {
	return a * b % mod;
}

int add(int a, int b) {
	return ((a + b) % mod + mod) % mod;
}

int binpow(int a, int b) {
	int res = 1;
	
	while(b > 0) {
		if(b & 1) res = mul(res, a);
		a = mul(a, a);
		b >>= 1;
	}
	
	return res;
}

int custompow(int a, int b) {
	int sum = 1, res = 0;
	
	while(b > 0) {
		if(b & 1) {
			res = mul(res, a);
			res = add(res, sum);
		}
		sum = add(sum, mul(sum, a));
		a = mul(a, a);
		b >>= 1;
	}
	
	return res;
}

void solve() {
	int a, b; cin >> a >> b;
	
	map<int, int> mp;
	
	for(int i = 2; i * i <= a; i++) {
		while(a % i == 0) {
			mp[i]++;
			a /= i;
		}
	}
	
	if(a > 1) mp[a]++;
	
	 
	
	// cout << custompow(145242277, 42) << nl;
	
	// assert(false);
	
	int ans = 1;
	
	for(auto &[key, val] : mp) {
		// while(true);
		
		// cout << key << nl;
		
		// cout << add(binpow(key, val + 1), -1) << nl;
		
		int cur = 0;
		
		for(int i = 0; i <= val * b; i++) {
			cur = add(cur, binpow(key, i));
		}
		
		// cout << val << ' ' << b << nl;
		// cout << key << ' ' << val * b << ' ' << cur << nl;
		
		// int cur = mul(add(binpow(key, val + 1), -1), binpow(key - 1, mod - 2));
		
		// cout << binpow(key - 1, mod - 2) << nl;
		
		ans = mul(ans, cur);
	}
	
	cout << ans << nl;
	// return ans;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}
