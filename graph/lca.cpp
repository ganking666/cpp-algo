#include<bits/stdc++.h>
#define fo(i,a,b) for (ll (i)=(a);(i)<=(b);++(i))
#define fd(i,b,a) for (ll (i)=(b);(i)>=(a);--(i)) 
#define lc (o<<1)
#define rc ((o<<1)|1) 
#define pi pair<ll,ll>
#define fi first 
#define se second 
using namespace std;
typedef long long ll;
typedef __int128 i128;
constexpr ll mo = 998244353;
int main() {
#ifdef LOCAL
    freopen("data.in", "r", stdin);
    freopen("data.out", "w", stdout);
#endif
    
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

    int n, m, s;
    cin >> n >> m >> s;
    s--;
    vector<vector<int>> e(n);
    vector<int> f(n), dfn(n), d(n), wh(n);
    vector<vector<int>> g(n, vector<int>(20));

    for (int i = 0;i < n - 1;++i) {
        int x, y;
        cin >> x >> y;
        x--; y--;
        e[x].emplace_back(y);
        e[y].emplace_back(x);
    }

    f[s] = s;
    int cnt = 0;
    function<void(int, int)> dfs;
    dfs = [&](int x, int y)->void {
        g[cnt][0] = x;
        wh[cnt] = x;
        dfn[x] = cnt++;
        for (int v : e[x]) {
            if (v == y) continue;
            d[v] = d[x] + 1;
            f[v] = x;
            dfs(v, x);
        }
        };
    dfs(s, s);

    for (int j = 1;j < 20;++j) {
        for (int i = 0;i < n - (1 << (j - 1));++i) {
            int x = g[i][j - 1], y = g[i + (1 << (j - 1))][j - 1];
            g[i][j] = (d[x] < d[y] ? x : y);
        }
    }


    auto ask = [&](int x, int y)->int {
        if (x == y) return x;
        if (dfn[x] > dfn[y]) swap(x, y);

        int l = dfn[x] + 1, r = dfn[y], k = __lg(r - l + 1), a, b;
        a = g[l][k], b = g[r - (1 << k) + 1][k];
        return f[d[a] < d[b] ? a : b];
        };

    while (m--) {
        int x, y;
        cin >> x >> y;
        x--; y--;
        cout << ask(x, y) + 1 << "\n";
    }

    return 0;
}
