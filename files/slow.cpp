#include <bits/stdc++.h>

constexpr int SZ = 20;
int64_t pw[19];
int64_t dpc[SZ][SZ][SZ];
int64_t dpl[SZ][SZ][SZ];
int64_t dp[SZ][SZ][SZ][SZ][10];

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  pw[0] = 1;
  for (int i = 1; i < 19; ++i) pw[i] = pw[i - 1] * 10LL;
  for (int pf = 0; pf + 1 < SZ; ++pf) {
    dp[1][pf + 1][pf][pf + 1][1] = 1;
    dp[1][std::max(pf, 1)][pf][1][0] = 1;
    for (int d = 2; d < 10; ++d) dp[1][std::max(pf, 1)][pf][1][d] = 1;
  }
  for (int i = 2; i < SZ; ++i) 
    for (int mx = 1; mx <= i; ++mx) 
      for (int pf = 0; pf <= mx && i + pf < SZ; ++pf) 
        for (int j = 1; j <= mx; ++j) 
          for (int d = 0; d < 10; ++d) 
            for (int od = 0; od < 10; ++od) {
              if (od == d) {
                dp[i][std::max(mx, j + 1)][pf][j + 1][d] += dp[i - 1][mx][pf][j][od];
              } else {
                dp[i][mx][pf][1][d] += dp[i - 1][mx][pf][j][od];
              }
            }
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
  int tt; std::cin >> tt;
  while (tt--) {
    int64_t l, r; std::cin >> l >> r; ++r;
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
      }
      for (int d = 1; d < sl[0] - '0'; ++d) {
        sum -= dpc[L - 1][sz][1];
      }
      eq = false;
      for (int i = 0; i + 1 < L; ++i) {
        if (i && sl[i] == sl[i - 1]) ls++;
        else ls = 1;
        if (ls > sz) break;
        if (ls == sz) eq = true;
        for (int d = 0; d < sl[i + 1] - '0'; ++d) {
          if (!eq) {
            if (d == sl[i] - '0') {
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
      }
      if (sum) {
        std::cout << sz << ' ' << (int64_t)sum << '\n';
        break;
      }
    }
  }
  return 0;
}
