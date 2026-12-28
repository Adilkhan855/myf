#include <bits/stdc++.h>

using namespace std;

#define nl endl

#define int long long

using ll = long long;

const int inf = 1e9 + 5;

auto y = clock();

void solve() {
	int n; cin >> n;
	
	vector<int> r(n);
	
	for(auto &x : r) {
		cin >> x;
		x--;
	}
	
	vector<vector<int>> radj(n);
	
	for(int i = 0; i < n; i++) {
		radj[r[i]].push_back(i);
	}
	
	vector<int> lg(2 * n + 1);
	
	for(int i = 2; i <= 2 * n; i++) lg[i] = lg[i / 2] + 1;
	
	int M; cin >> M;
	
	vector<int> ans;
	
	auto check = [&](int T, bool build_answer = false) -> bool {
		vector<int> used(n), time(n, inf);
		
		int cnt = 0;
		
		auto dfs = [&](auto &&self, int v, bool flag) -> void {
			used[v] = true;
			
			for(auto to : radj[v]) {
				if(!used[to]) {
					self(self, to, true);
					time[v] = min(time[v], time[to] + 1);
				}
			}
			
			if(time[v] > T && flag) {
				time[v] = 0;
				cnt++;
				if(build_answer) ans.push_back(v);
			}
		};
		
		for(int v = 0; v < n; v++) {
			if(!used[v]) {
				// cout << i << nl;
				
				int a = r[v], b = r[r[v]];
				
				// cout << a << ' ' << b << nl;
				
				while(a != b) {
					a = r[a];
					b = r[r[b]];
				}
				
				// cout << "here: " << a << ' ' << b << nl;
				
				do {
					used[a] = true;
					a = r[a];
				} while(a != b);
				
				// cout << "here: " << a << ' ' << b << nl;
				
				vector<int> c;
				
				do {
					dfs(dfs, a, false);
					c.push_back(a);
					a = r[a];
				} while(a != b);
				
				// cout << "here: " << a << ' ' << b << nl;
				
				int m = c.size();
				
				for(int i = 0; i < m; i++) {
					c.push_back(c[i]);
				}
				
				vector<int> is(m * 2), nxt(m * 2, m * 2);
				
				int mn = inf;
				
				for(int i = 0; i < m * 2; i++) {
					is[i] = (time[c[i]] <= T || mn <= T);
					mn = min(mn, time[c[i]]);
					mn++;
				}
				
				for(int i = 0; i < m; i++) {
					is[i] |= is[i + m];
					is[i + m] |= is[i];
				}
				
				for(int i = 0; i < m * 2; i++) {
					is[i] = !is[i];
				}
				
				for(int i = m * 2 - 1; i >= 0; i--) {
					if(i + 1 < m * 2) nxt[i] = nxt[i + 1];
					if(is[i]) nxt[i] = i;
				}
				
				// cout << nl;
				
				// cout << "here: " << T << nl;
				
				// cout << "c: " << nl;
				
				// for(auto x : c) cout << x + 1 << ' ';
				
				// cout << nl;
				
				// cout << "is: " << nl;
				
				// for(auto x : is) cout << x << ' ';
				
				// cout << nl;
				
				// cout << "nxt: " << nl;
				
				// for(auto x : nxt) cout << x + 1 << ' ';
				
				// cout << nl;
				
				// cout << "start: " << T << nl;
				
				// vector jmp(m * 2 + 1, vector(20, m * 2));
				
				int L = lg[m * 2];
				
				vector<vector<int>> jmp(m * 2 + 1, vector(L + 1, m * 2));
				
				int opt_i = -1;
				
				int mn_cnt = m + 1;
				
				for(int i = m * 2 - 1; i >= 0; i--) {
					// if(!build_answer && (double)(clock() - y) / CLOCKS_PER_SEC > 2.00) break;
					
					jmp[i][0] = min(m * 2, nxt[i] + T + 1);
					
					for(int l = 1; l <= L; l++) {
						jmp[i][l] = jmp[ jmp[i][l - 1] ][l - 1];
					}
					
					if(i >= m) continue;
					
					// cout << "visit: " << i + 1 << nl;
					
					int cur_cnt = 0;
					
					int u = i;
					
					for(int l = lg[m / (T + 1)]; l >= 0; l--) {
						if(jmp[u][l] < i + m) {
							cur_cnt |= (1 << l);
							
							// cout << "watch: " << jmp[u][l] << nl;
							
							u = jmp[u][l];
								
							// cout << nxt[u] + 1 << ' ' << (1 << l) << nl;
						}
					}
					
					if(nxt[u] < i + m && is[nxt[u]]) {
						cur_cnt++;
						// cout << nxt[u] + 1 << nl;
					}
					
					// cout << nl;
					
					if(mn_cnt > cur_cnt) {
						mn_cnt = cur_cnt;
						opt_i = i;
					}
				}
				
				cnt += mn_cnt;
				
				if(!build_answer) continue;
				
				assert(opt_i != -1);
				
				int i = opt_i;
				
				vector<int> mn_cur;
				
				int u = i;
				
				for(int l = L; l >= 0; l--) {
					if(jmp[u][l] < i + m) {
						// cout << "watch: " << jmp[u][l] << nl;
						
						for(int j = 0; j < (1 << l); j++) {
							mn_cur.push_back(c[nxt[u]]);
							u = nxt[u] + T + 1;
							// cout << nxt[u] + 1 << nl;
						}
						
						// cout << nxt[u] + 1 << ' ' << (1 << l) << nl;
					}
				}
				
				if(nxt[u] < i + m && is[nxt[u]]) {
					mn_cur.push_back(c[nxt[u]]);
						
					// cout << nxt[u] + 1 << nl;
				}
				
				for(auto x : mn_cur) ans.push_back(x);
				
				// cout << "mn_cnt: " << mn_cnt << nl;
			}
		}
		
		// cout << "TNT: " << T << ' ' << cnt << nl;
		
		return cnt <= M;
	};
	
	// /**
	
	int L = 0, R = n;
	
	while(L < R) {
		int mid = (L + R) >> 1;
		
		// cout << mid << endl;
		
		if(check(mid)) R = mid;
		else L = mid + 1;
	}
	
	if(!check(R, true)) {
		cout << "NIE" << nl;
		return;
	}
	
	cout << R << nl;
	
	cout << ans.size() << nl;
	
	for(auto &x : ans) cout << x + 1 << ' ';
	cout << nl;
	
	// **/
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	// auto z = clock();
	
	solve();
	
	// cout << fixed << setprecision(10);
	
	// cout << (double)(clock() - z) / CLOCKS_PER_SEC << nl;
}
