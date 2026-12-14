#include <bits/stdc++.h>

using namespace std;

#define nl endl
#define int long long

using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rnd(l, r) uniform_int_distribution<int>(l, r)(rng)

constexpr int SZ = 20;
int64_t pw[19];
int64_t dpc[SZ + 2][SZ + 2][SZ + 2];
int64_t dpl[SZ + 2][SZ + 2][SZ + 2];
int64_t dp[SZ + 2][SZ + 2][SZ + 2][SZ + 2][10];

array<int, 2> fast(int l, int r) {
	    // int64_t l, r; std::cin >> l >> r; ++r;
    std::string sl = std::to_string(l);
    std::string sr = std::to_string(r);
    for (int sz = (int)sr.size(); sz > 0; --sz) {
      int64_t sum = 0;
      int64_t ls = 0;
      int L = sl.size(), R = sr.size();
      for (int d = 1; d < sr[0] - '0'; ++d) {
        sum += dpc[R - 1][sz][1];
      }
      bool eq = false;
      for (int i = 0; i + 1 < R; ++i) {
      int64_t old = sum ;
        if (i && sr[i] == sr[i - 1]) ls++;
        else ls = 1;
        if (ls > sz) break;
        if (ls == sz) eq = true;
        for (int d = 0; d < sr[i + 1] - '0'; ++d) {
          if (!eq) {
            if (d == sr[i] - '0') {
              if (ls + 1 <= sz) sum += dpc[R - i - 2][sz][ls + 1];
            } else {
              sum += dpc[R - i - 2][sz][1];
            }
          } else {
            if (d == sr[i] - '0') {
              if (ls + 1 <= sz) sum += dpl[R - i - 2][sz][ls + 1];
            } else {
              sum += dpl[R - i - 2][sz][1];
            }
          }
        }
//      if (sz == 6) std::cout << sum - old << '\n';
      }
      for (int d = 1; d < sl[0] - '0'; ++d) {
        sum -= dpc[L - 1][sz][1];
      }
      eq = false;
      for (int i = 0; i + 1 < L; ++i) {
      int64_t old = sum ;
        if (i && sl[i] == sl[i - 1]) ls++;
        else ls = 1;
        if (ls > sz) break;
        if (ls == sz) eq = true;
        for (int d = 0; d < sl[i + 1] - '0'; ++d) {
          if (!eq) {
            if (d == sl[i] - '0') {
//              if (sz == 6 && L - i - 2 == 4) std::cout << "HERE:\n";
              if (ls + 1 <= sz) sum -= dpc[L - i - 2][sz][ls + 1];
            } else {
              sum -= dpc[L - i - 2][sz][1];
            }
          } else {
            if (d == sl[i] - '0') {
              if (ls + 1 <= sz) sum -= dpl[L - i - 2][sz][ls + 1];
            } else {
              sum -= dpl[L - i - 2][sz][1];
            }
          }
        }
//      if (sz == 6) std::cout << sum - old << ' ' << dpc[4][6][2] << '\n';
      }
      if (sum) {
        return array<int, 2>{sz, (int)sum};
      }
    }
}

array<int, 2> slow(int l, int r) {
	int mx = 0, cnt_mx = 0;
	
	for(int i = l; i <= r; i++) {
		string s = to_string(i);
		
		int cnt = 0, cur_mx = 0, last = -1;
		
		for(int j = 0; j < (int)s.size(); j++) {
			if(s[j] == last) {
				cnt++;
			} else {
				last = s[j];
				cnt = 1;
			}
			cur_mx = max(cur_mx, cnt);
		}
		
		if(mx < cur_mx) {
			mx = cur_mx;
			cnt_mx = 1;
		} else if(mx == cur_mx) {
			cnt_mx++;
		}
	}
	
	return array<int, 2>{mx, cnt_mx};
}

const int N = 1e5 + 5;

void solve() {
	int l = rnd(1, (int)1e18 - N), r = rnd(l, l + N);
	
	cout << l << ' ' << r << nl;
	
	auto F = fast(l, r);
	// auto F = array<int, 2>{0, 0};
	
	auto S = slow(l, r);
	// auto S = array<int, 2>{0, 0};
	
	if(F != S) {
		cout << "WA: " << nl;
		
		cout << l << ' ' << r << nl;
		
		cout << "Your answer: " << nl;
		
		cout << F[0] << ' ' << F[1] << nl;
		
		cout << "Correct answer: " << nl;
		
		cout << S[0] << ' ' << S[1] << nl;
		
		exit(0);
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
    pw[0] = 1;
  for (int i = 1; i < 19; ++i) pw[i] = pw[i - 1] * 10LL;
  for (int pf = 0; pf + 1 < SZ; ++pf) {
    dp[1][pf + 1][pf][pf + 1][1] = 1;
    dp[1][std::max(pf, 1ll)][pf][1][0] = 1;
    for (int d = 2; d < 10; ++d) dp[1][std::max(pf, 1ll)][pf][1][d] = 1;
  }
  for (int i = 2; i < SZ; ++i) 
    for (int mx = 1; mx < SZ; ++mx) 
      for (int pf = 0; pf < SZ; ++pf) 
        for (int j = 1; j < SZ; ++j) 
          for (int d = 0; d < 10; ++d) 
            for (int od = 0; od < 10; ++od) {
              if (od == d) {
                dp[i][std::max(mx, j + 1)][pf][j + 1][d] += dp[i - 1][mx][pf][j][od];
              } else {
                dp[i][mx][pf][1][d] += dp[i - 1][mx][pf][j][od];
              }
            }
//  std::cout << dp[4][6][2][6][1] << '\n';
  for (int i = 0; i < SZ; ++i) 
    for (int j = 0; j < SZ; ++j) 
      for (int k = 0; k <= j; ++k) 
        for (int l = 0; l <= j; ++l) 
          for (int m = 0; m < 10; ++m) 
            dpc[i][j][k] += dp[i][j][k][l][m];
  for (int i = 0; i < SZ; ++i) 
    for (int j = 0; j < SZ; ++j) 
      for (int k = 0; k <= j; ++k) 
        for (int l = 0; l <= j; ++l)
            dpl[i][j][k] += dpc[i][l][k];
  for (int j = 0; j < SZ; ++j) 
    dpc[0][j][j] = 1;
  for (int j = 0; j < SZ; ++j) 
    for (int k = 0; k <= j; ++k)
      dpl[0][j][k] = 1;
      
	for(int tt = 1; ; tt++) {
		solve();
		cout << "Passed test: " << tt << nl;
	}
}
