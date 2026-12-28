#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int N = 55, inf = 1e18 + 5;

int cnk[N][N];

void solve() {
	int n, k; cin >> n >> k;
	
	/**
	vector<int> root(k + 1);
	
	root[1] = n;
	
	for(int i = 2; i <= k; i++) {
		auto check = [&](int x) {
			int pw = 1;
			
			for(int it = 0; it < i; it++) {
				if(pw > inf / x) return false;
				pw *= x;
			}
			
			return pw <= n;
		};
		
		int l = 1, r = root[i - 1];
		
		while(l < r) {
			int mid = (l + r + 1) >> 1;
			
			if(check(mid)) l = mid;
			else r = mid - 1;
		}
		
		root[i] = l;
	}
	**/
	
	vector<int> div;
	
	for(int i = 1; i * i <= n; i++) {
		if(n % i == 0) {
			// cout << i << endl;
			div.push_back(i);
			div.push_back(n / i);
		}
	}
	
	vector<int> div1, div2;
	
	for(int i = 0; i < (int)div.size(); i++) {
		if(i & 1) div2.push_back(div[i]);
		else div1.push_back(div[i]);
	}
	
	if(div2.back() == div1.back()) div2.pop_back();
	
	reverse(div2.begin(), div2.end());
	
	for(auto &x : div2) div1.push_back(x);
	
	// assert(is_sorted(div1.begin(), div1.end()));
	
	int m = div1.size();
	
	vector<vector<int>> power(m);
	
	for(int i = 0; i < m; i++) {
		if(div1[i] == 1) {
			power[i].push_back(1);
			continue;
		}
		
		for(int pw = 1; pw <= n; pw *= div1[i]) {
			power[i].push_back(pw);
			if(pw > inf / div1[i]) break;
			// cout << pw << endl;
		}
	}
	
	vector<vector<int>> a(k);
	
	for(int i = 0; i < k; i++) {
		a[i].resize(k - i);
	}
	
	vector<int> b;
	
	int ans = inf;
	
	auto chmin = [&]() {
		// cout << nl;
		// cout << "chmin: " << nl;
		
		int sum = 0;
		
		for(int i = 0; i < k; i++) {
			for(int j = 0; j < k - i; j++) {
				if(i > 0) a[i][j] = a[i - 1][j] * a[i - 1][j + 1];
				sum += a[i][j];
				// if(i == 0) cout << a[i][j] << ' ';
			}
			// if(i == 0) cout << nl;
		}
		
		if(ans > sum) {
			ans = sum;
			b = a[0];
		}
	};
	
	// for(int i = 0; i < k; i++) {
		// cout << cnk[k - 1][i] << ' ';
	// }
	
	// cout << nl;
	
	auto rec = [&](auto &&self, int idx, int cur) -> void {
		if(idx == k) {
			if(cur == 1) chmin();
			return;
		}
		
		int cnt = cnk[k - 1][idx];
		
		// cout << "here: " << idx << ' ' << cnt << nl;
		
		for(int i = 0; i < m; i++) {
			if(div1[i] == 1) {
				a[0][idx] = 1;
				self(self, idx + 1, cur);
				continue;
			}
			
			if(cnt >= (int)power[i].size() || power[i][cnt] > cur) break;
			
			if(cur % power[i][cnt] == 0) {
				a[0][idx] = div1[i];
				self(self, idx + 1, cur / power[i][cnt]);
			}
		}
	};
	
	rec(rec, 0, n);
	
	a[0] = b;
	
	for(int i = 1; i < k; i++) {
		for(int j = 0; j < k - i; j++) {
			a[i][j] = a[i - 1][j] * a[i - 1][j + 1];
		}
	}
	
	// cout << "ans: " << ans << nl;
	
	for(int i = k - 1; i >= 0; i--) {
		for(int j = 0; j < k - i; j++) {
			cout << a[i][j] << ' ';
		}
		cout << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	for(int i = 0; i < N; i++) {
		for(int j = 0; j <= i; j++) {
			if(j == 0 || j == i) {
				cnk[i][j] = 1;
			} else {
				cnk[i][j] = min(100ll, cnk[i - 1][j] + cnk[i - 1][j - 1]);
			}
		}
	}
	
	solve();
}
