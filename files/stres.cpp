#include <bits/stdc++.h>

using namespace std;

#define nl endl
#define int long long

using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rnd(l, r) uniform_int_distribution<int>(l, r)(rng)

const int inf = 1e9 + 5, N = 205;

struct SparseTable {
	int n;
	
	vector<vector<int>> sp;
	
	vector<int> b;
	
	vector<int> lg;
	
	SparseTable() {}
	
	SparseTable(vector<int> a) : n(a.size()), b(a), lg(n + 1) {
		sp = vector(20, vector(n, 0ll));
		
		iota(sp[0].begin(), sp[0].end(), 0);
		
		for(int i = 0; i + 1 < 20; i++) {
			for(int j = 0; j + (1 << i) < n; j++) {
				int u = sp[i][j], v = sp[i][j + (1 << i)];
				sp[i + 1][j] = (a[u] > a[v] ? u : v);
			}
		}
		
		for(int i = 2; i <= n; i++) {
			lg[i] = lg[i / 2] + 1;
		}
	}
	
	int query(int l, int r) {
		r++;
		int i = lg[r - l];
		int u = sp[i][l], v = sp[i][r - (1 << i)];
		return (b[u] > b[v] ? u : v);
	};
};


auto slow(int n, vector<array<int, 2>> p) {
	// int n; cin >> n;
	
	// vector<array<int, 2>> p(n);
	
	// for(auto &[x, y] : p) cin >> x >> y;
	
	sort(p.begin(), p.end());
	p.erase(unique(p.begin(), p.end()), p.end());
	
	n = p.size();
	
	vector used(N, vector(N, 0));
	
	for(auto &[x, y] : p) used[x][y] = 1;
	
	map<int, int> diag1, diag2;
	
	for(int i = 0; i < N; i++) {
		for(int j = 0; j < N; j++) {
			if(used[i][j]) {
				diag1[i - j]++;
				diag2[i + j]++;
			}
		}
	}
	
	int ans = -1, ansx = 0, ansy = 0;
	
	for(int i = 0; i < N; i++) {
		for(int j = 0; j < N; j++) {
			int cur = diag1[i - j] + diag2[i + j];
			if(used[i][j]) cur -= 2;
			if(ans < cur) {
				ans = cur;
				ansx = i;
				ansy = j;
			}
		}
	}
	
	// cout << ans << nl;
	
	// cout << ansx << ' ' << ansy << nl;
	
	return ans;
}

auto fast(int n, vector<array<int, 2>> p) {
	// int n; cin >> n;
	
	// vector<array<int, 2>> p(n);
	
	// for(auto &[x, y] : p) cin >> x >> y;
	
	sort(p.begin(), p.end());
	p.erase(unique(p.begin(), p.end()), p.end());
	
	n = p.size();
	
	// cout << "p: " << nl;
	
	// for(auto &[x, y] : p) cout << x << ' ' << y << nl;
	
	vector<int> xa(n), ya(n);
	
	map<int, vector<int>> diag1, diag2;
	
	for(int i = 0; i < n; i++) {
		xa[i] = p[i][0], ya[i] = p[i][1];
		diag1[xa[i] - ya[i]].push_back(i);
		diag2[xa[i] + ya[i]].push_back(i);
	}
	
	array<vector<int>, 2> vals, cnt;
	
	int ans = -1, ansx = 0, ansy = 0;
	
	for(auto &[key, val] : diag2) {
		int f = (abs(key) & 1);
		
		vals[f].push_back(key);
		cnt[f].push_back(val.size());
		
		int x = xa[val[0]], y = ya[val[0]];
		x--, y++;
		int cur = val.size();
		if(ans < cur) {
			ans = cur;
			ansx = x;
			ansy = y;
		}
	}
	
	array<SparseTable, 2> sp;
	
	for(int i = 0; i < 2; i++) {
		sp[i] = SparseTable(cnt[i]);
	}
	
	for(auto &[key, val] : diag1) {
		int f = (abs(key) & 1);
		
		for(int i = -1; i < (int)val.size(); i++) {
			int xl, yl;
			
			if(i >= 0) {
				xl = xa[val[i]], yl = ya[val[i]];
				
				int j = lower_bound(vals[f].begin(), vals[f].end(), xl + yl) - vals[f].begin();
				
				int cur = val.size() + cnt[f][j] - 2;
				
				if(ans < cur) {
					ans = cur;
					ansx = xl;
					ansy = yl;
				}
			} else {
				xl = -inf, yl = -inf;
			}
			
			int xr, yr;
			
			if(i + 1 < (int)val.size()) {
				xr = xa[val[i + 1]], yr = ya[val[i + 1]];
			} else {
				xr = inf, yr = inf;
			}
			
			int l = lower_bound(vals[f].begin(), vals[f].end(), xl + yl + 2) - vals[f].begin();
			int r = upper_bound(vals[f].begin(), vals[f].end(), xr + yr - 2) - vals[f].begin() - 1;
			
			if(l <= r) {
				int j = sp[f].query(l, r);
				
				// x - y = key
				// x + y = vals[j]
				
				int x = (vals[f][j] + key) / 2;
				int y = (vals[f][j] - key) / 2;
				
				int cur = val.size() + cnt[f][j];
				
				if(ans < cur) {
					ans = cur;
					ansx = x;
					ansy = y;
				}
			}
		}
		
		int cur = val.size();
		
		if(ans < cur) {
			ans = cur;
			ansx = xa[val.back()] + 1;
			ansy = ya[val.back()] + 1;
		}
	}
	
	// cout << ans << nl;
	
	// cout << ansx << ' ' << ansy << nl;
	
	return ans;
}

void solve() {
	int n = rnd(1, 10);
	
	vector<array<int, 2>> p(n);
	
	for(auto &[x, y] : p) {
		x = rnd(1, 10);
		y = rnd(1, 10);
	}
	
	auto F = fast(n, p);
	auto S = slow(n, p);
	
	if(F != S) {
		cout << "WA: " << nl;
		
		cout << n << nl;
		
		for(auto &[x, y] : p) cout << x << ' ' << y << nl;
		
		cout << "Your answer: " << nl;
		
		cout << F << nl;
		
		cout << "Correct answer: " << nl;
		
		cout << S << nl;
		
		exit(0);
	}
}

/**

5
4 1
3 5
2 4
1 2
4 1

10
6 9
1 3
4 8
3 5
2 10
10 6
6 1
4 3
7 7
9 3

7
8 5
5 10
2 9
1 1
2 6
1 5
2 1




**/

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	for(int tt = 1; ; tt++) {
		solve();
		cout << "Passed test: " << tt << nl;
	}
}
