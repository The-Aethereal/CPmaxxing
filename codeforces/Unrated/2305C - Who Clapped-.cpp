#ifndef LOCAL
#pragma GCC optimize("O3,unroll-loops")
#endif

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

/* ================================ Type aliases ================================= */
using ll   = long long;
using ull  = unsigned long long;
using ld   = long double;
using pii  = pair<int,int>;
using pll  = pair<ll,ll>;
template<typename T> using vc  = vector<T>;
template<typename T> using vvc = vector<vector<T>>;
using vi  = vector<int>;
using vll = vector<ll>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key(x): # elements < x   |   find_by_order(k): k-th smallest (0-indexed)
// use less_equal<T> instead of less<T> if you need multiset behavior (careful: breaks erase(x))

/* =================================== Macros ====================================== */
#define pb   push_back
#define ff   first
#define ss   second
#define all(x)  (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define SZ(x)   (ll)(x).size()

#define fr(i, a, b) for (ll i = (a); i < (ll)(b); ++i)
#define rf(i, a, b) for (ll i = (a); i >= (ll)(b); --i)

/* ================================== Constants ===================================== */
constexpr ll MOD  = 1'000'000'007LL;
// constexpr ll MOD  = 998'244'353LL;
constexpr ll INF  = 4e18;
constexpr ll NINF = -INF;
constexpr int IINF = 1e9 + 7;

/* ==================================== Fast IO ======================================= */
static inline void fastIO() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

/* ============================= chmin / chmax / division ============================== */
template<typename T> bool ckmin(T &a, const T &b) { return b < a ? (a = b, true) : false; }
template<typename T> bool ckmax(T &a, const T &b) { return b > a ? (a = b, true) : false; }

// Correct for negative operands too (careful integer-division rounding).
template<typename T> T ceil_div(T a, T b)  { if (b < 0) { a = -a; b = -b; } return a >= 0 ? (a + b - 1) / b : -((-a) / b); }
template<typename T> T floor_div(T a, T b) { if (b < 0) { a = -a; b = -b; } return a >= 0 ? a / b : -((-a + b - 1) / b); }

int highestBit(ll x) { return x <= 0 ? -1 : 63 - __builtin_clzll((unsigned long long)x); } // index of MSB, -1 if x<=0

/* ========================= container / coordinate-compression utils =================== */
template<typename T> bool contains(const set<T> &s, const T &x) { return s.find(x) != s.end(); }
template<typename K, typename V> bool contains(const map<K,V> &m, const K &x) { return m.find(x) != m.end(); }

// Sort + dedupe a vector in place.
template<typename T> void remDup(vector<T> &v) {
    sort(all(v));
    v.erase(unique(all(v)), v.end());
}

// Coordinate compression: returns sorted-unique values; use lb_index(vals, x) to map back.
template<typename T> vector<T> compress(vector<T> v) { remDup(v); return v; }
template<typename T> int lb_index(const vector<T> &sortedVals, const T &x) {
    return int(lower_bound(all(sortedVals), x) - sortedVals.begin());
}
// One-call coordinate compression: returns compressed rank (0-indexed) for each element of v.
template<typename T> vector<int> ranks(const vector<T> &v) {
    vector<T> sortedVals = compress(v);
    vector<int> r(v.size());
    for (size_t i = 0; i < v.size(); i++) r[i] = lb_index(sortedVals, v[i]);
    return r;
}

/* ================================== bit / base tricks =================================== */
string toBinary(ll n, int bits = 0) {
    string s;
    if (bits) { for (int i = bits - 1; i >= 0; i--) s += char('0' + ((n >> i) & 1)); return s; }
    if (n == 0) return "0";
    for (; n > 0; n >>= 1) s += char('0' + (n & 1));
    reverse(all(s));
    return s;
}
ll fromBinary(const string &s) { ll res = 0; for (char c : s) res = (res << 1) | (c - '0'); return res; }
bool powerOf2(ll x) { return x > 0 && !(x & (x - 1)); }

/* ========================== prefix / suffix / interval utilities ========================= */
template<typename T> vector<T> prefSum(const vector<T> &a) {
    vector<T> p(a.size() + 1, T(0));
    for (size_t i = 0; i < a.size(); i++) p[i + 1] = p[i] + a[i];
    return p; // sum of [l, r) = p[r] - p[l]
}
template<typename T> vector<T> suffSum(const vector<T> &a) {
    vector<T> s(a.size() + 1, T(0));
    for (ll i = (ll)a.size() - 1; i >= 0; i--) s[i] = s[i + 1] + a[i];
    return s; // sum of [l, r) = s[l] - s[r]
}

// Merge overlapping/touching closed intervals [l, r].
vector<pll> mergeIntervals(vector<pll> v) {
    sort(all(v));
    vector<pll> res;
    for (auto &[l, r] : v) {
        if (!res.empty() && l <= res.back().second) ckmax(res.back().second, r);
        else res.push_back({l, r});
    }
    return res;
}

/* ==================================== grid directions ===================================== */
constexpr int dx4[] = {1, -1, 0, 0};
constexpr int dy4[] = {0, 0, 1, -1};
constexpr int dx8[] = {1, -1, 0, 0, 1, 1, -1, -1};
constexpr int dy8[] = {0, 0, 1, -1, 1, -1, 1, -1};

/* ================================ binary search on answer =================================== */
// Smallest x in [lo, hi] with check(x) == true, assuming check is monotonic (false...false,true...true).
// Returns hi+1 if no such x exists.
template<typename Pred> ll bsFirstTrue(ll lo, ll hi, Pred check) {
    hi++; // hi now acts as the "not found" sentinel
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (check(mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
// Largest x in [lo, hi] with check(x) == true, assuming check is monotonic (true...true,false...false).
// Returns lo-1 if no such x exists.
template<typename Pred> ll bsLastTrue(ll lo, ll hi, Pred check) {
    return bsFirstTrue(lo, hi, [&](ll x) { return !check(x); }) - 1;
}

/* ========================================= random ========================================== */
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll randint(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }

/* ================================ modular arithmetic / number theory ======================== */
ll binpow(ll a, ll b, ll m = MOD) {
    a %= m; if (a < 0) a += m;
    ll res = 1;
    while (b > 0) {
        if (b & 1) res = (__int128)res * a % m;
        a = (__int128)a * a % m;
        b >>= 1;
    }
    return res;
}

// Extended Euclid: returns g = gcd(a, b) and sets x, y such that a*x + b*y = g.
ll extGCD(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGCD(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}
// Modular inverse for ANY modulus m (works even when m is not prime, as long as gcd(a, m) == 1).
// Returns -1 if the inverse doesn't exist. Use this instead of mint::inv() when MOD isn't prime.
ll modInvAny(ll a, ll m) {
    ll x, y;
    ll g = extGCD(a, m, x, y);
    if (g != 1) return -1;
    return (x % m + m) % m;
}

struct mint {
    ll v;
    mint(ll x = 0) { v = x % MOD; if (v < 0) v += MOD; }
    mint operator+(const mint &o) const { return mint(v + o.v); }
    mint operator-(const mint &o) const { return mint(v - o.v); }
    mint operator*(const mint &o) const { return mint((__int128)v * o.v % MOD); }
    mint operator-() const { return mint(-v); }
    mint &operator+=(const mint &o) { return *this = *this + o; }
    mint &operator-=(const mint &o) { return *this = *this - o; }
    mint &operator*=(const mint &o) { return *this = *this * o; }
    bool operator==(const mint &o) const { return v == o.v; }
    bool operator!=(const mint &o) const { return v != o.v; }
    mint pow(ll b) const { mint a = *this, r = 1; while (b) { if (b & 1) r *= a; a *= a; b >>= 1; } return r; }
    mint inv() const { return pow(MOD - 2); } // assumes MOD is prime; use modInvAny() otherwise
    mint operator/(const mint &o) const { return *this * o.inv(); }
    friend mint operator+(ll a, const mint &b) { return mint(a) + b; }
    friend mint operator*(ll a, const mint &b) { return mint(a) * b; }
    friend ostream &operator<<(ostream &os, const mint &m) { return os << m.v; }
    friend istream &operator>>(istream &is, mint &m) { ll x; is >> x; m = mint(x); return is; }
};

struct Combinatorics {
    vector<mint> fact, inv_fact;
    Combinatorics(int n = 0) { build(n); }
    void build(int n) {
        fact.assign(n + 1, 1);
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
        inv_fact.assign(n + 1, 1);
        inv_fact[n] = fact[n].inv();
        for (int i = n - 1; i >= 0; i--) inv_fact[i] = inv_fact[i + 1] * (i + 1);
    }
    mint nCr(int n, int r) { if (r < 0 || r > n) return 0; return fact[n] * inv_fact[r] * inv_fact[n - r]; }
    mint nPr(int n, int r) { if (r < 0 || r > n) return 0; return fact[n] * inv_fact[n - r]; }
};

// Deterministic Miller-Rabin, correct for all n < 2^64.
ll modpowSafe(unsigned long long a, unsigned long long b, unsigned long long m) {
    unsigned long long res = 1; a %= m;
    while (b) { if (b & 1) res = (__uint128_t)res * a % m; a = (__uint128_t)a * a % m; b >>= 1; }
    return res;
}
bool isPrime(unsigned long long n) {
    if (n < 2) return false;
    for (unsigned long long p : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL})
        if (n % p == 0) return n == p;
    unsigned long long d = n - 1; int r = 0;
    while (d % 2 == 0) { d /= 2; r++; }
    for (unsigned long long a : {2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,31ULL,37ULL}) {
        unsigned long long x = modpowSafe(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int i = 0; i < r - 1; i++) {
            x = (__uint128_t)x * x % n;
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

/* ===================================== matrix ops ======================================= */
using Mat = vector<vector<ll>>;
Mat matmul(const Mat &A, const Mat &B) {
    int n = A.size(), m = B[0].size(), k = B.size();
    Mat C(n, vector<ll>(m, 0));
    for (int i = 0; i < n; i++)
        for (int l = 0; l < k; l++) { if (!A[i][l]) continue;
            for (int j = 0; j < m; j++)
                C[i][j] = (C[i][j] + (__int128)A[i][l] * B[l][j]) % MOD;
        }
    return C;
}
Mat matpow(Mat A, ll p) {
    int n = A.size();
    Mat R(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) R[i][i] = 1;
    while (p) { if (p & 1) R = matmul(R, A); A = matmul(A, A); p >>= 1; }
    return R;
}

/* ======================================== hashing ============================================ */
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

struct StringHash {
    static constexpr ll M1 = 1'000000007LL, M2 = 998244353LL;
    int n;
    ll base1, base2;
    vector<ll> h1, h2, p1, p2;
    StringHash(const string &s) {
        n = (int)s.size();
        base1 = randint(131, 1000000);
        base2 = randint(131, 1000000);
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        p1.assign(n + 1, 1); p2.assign(n + 1, 1);
        for (int i = 0; i < n; i++) {
            h1[i + 1] = (h1[i] * base1 + s[i]) % M1;
            h2[i + 1] = (h2[i] * base2 + s[i]) % M2;
            p1[i + 1] = p1[i] * base1 % M1;
            p2[i + 1] = p2[i] * base2 % M2;
        }
    }
    pll get(int l, int r) const {
        ll x1 = ((h1[r] - h1[l] * p1[r - l]) % M1 + M1) % M1;
        ll x2 = ((h2[r] - h2[l] * p2[r - l]) % M2 + M2) % M2;
        return {x1, x2};
    }
};

/* ========================================== DSU =============================================== */
struct DSU {
    vector<int> p, sz;
    int components;
    DSU(int n) : p(n), sz(n, 1), components(n) { iota(all(p), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b]; components--;
        return true;
    }
    int size(int x) { return sz[find(x)]; }
};

/* ======================================= Fenwick tree ========================================== */
template<typename T>
struct Fenwick {
    int n;
    vector<T> bit;
    Fenwick(int n) : n(n), bit(n + 1, T(0)) {}
    void add(int i, T delta) { for (++i; i <= n; i += i & (-i)) bit[i] += delta; }
    T query(int i) const { T s = 0; for (++i; i > 0; i -= i & (-i)) s += bit[i]; return s; }
    T range(int l, int r) const { return r < l ? T(0) : query(r) - (l ? query(l - 1) : T(0)); }
};

template<typename T>
struct FenwickRange {
    int n;
    Fenwick<T> B1, B2;
    FenwickRange(int n) : n(n), B1(n), B2(n) {}
    void rangeAdd(int l, int r, T delta) {
        B1.add(l, delta); B1.add(r + 1, -delta);
        B2.add(l, delta * l); B2.add(r + 1, -delta * (T)(r + 1));
    }
    T prefixSum(int i) const { return i < 0 ? T(0) : (T)(i + 1) * B1.query(i) - B2.query(i); }
    T rangeSum(int l, int r) const { return prefixSum(r) - prefixSum(l - 1); }
};

/* ==================================== Segment Tree (point update) ============================== */
template<typename T>
struct SegTree {
    int n;
    vector<T> t;
    T ident;
    function<T(T, T)> merge;
    SegTree(int n, T ident, function<T(T, T)> merge) : n(n), t(2 * n, ident), ident(ident), merge(merge) {}
    SegTree(const vector<T> &a, T ident, function<T(T, T)> merge) : n(a.size()), t(2 * a.size()), ident(ident), merge(merge) {
        for (int i = 0; i < n; i++) t[n + i] = a[i];
        for (int i = n - 1; i > 0; i--) t[i] = merge(t[2 * i], t[2 * i + 1]);
    }
    void update(int i, T val) { for (t[i += n] = val; i > 1; i >>= 1) t[i >> 1] = merge(t[i], t[i ^ 1]); }
    T query(int l, int r) const {
        T resL = ident, resR = ident;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) resL = merge(resL, t[l++]);
            if (r & 1) resR = merge(t[--r], resR);
        }
        return merge(resL, resR);
    }
};

/* ================================== Lazy Segment Tree (range update) =========================== */
template<typename T, typename L>
struct LazySegTree {
    int n;
    vector<T> t;
    vector<L> lazy;
    vector<bool> pending;
    T ident;
    L lazyIdent;
    function<T(T, T)> combine;
    function<T(T, L, int)> applyTag;
    function<L(L, L)> mergeTag;

    LazySegTree(const vector<T> &a, T ident, L lazyIdent,
                function<T(T, T)> combine, function<T(T, L, int)> applyTag, function<L(L, L)> mergeTag)
        : n(a.size()), t(4 * n), lazy(4 * n, lazyIdent), pending(4 * n, false),
          ident(ident), lazyIdent(lazyIdent), combine(combine), applyTag(applyTag), mergeTag(mergeTag) {
        build(1, 0, n - 1, a);
    }
    void build(int v, int l, int r, const vector<T> &a) {
        if (l == r) { t[v] = a[l]; return; }
        int m = (l + r) / 2;
        build(2 * v, l, m, a); build(2 * v + 1, m + 1, r, a);
        t[v] = combine(t[2 * v], t[2 * v + 1]);
    }
    void tag(int v, int l, int r, L val) {
        t[v] = applyTag(t[v], val, r - l + 1);
        lazy[v] = pending[v] ? mergeTag(val, lazy[v]) : val;
        pending[v] = true;
    }
    void pushDown(int v, int l, int r) {
        if (!pending[v]) return;
        int m = (l + r) / 2;
        tag(2 * v, l, m, lazy[v]);
        tag(2 * v + 1, m + 1, r, lazy[v]);
        lazy[v] = lazyIdent; pending[v] = false;
    }
    void update(int ql, int qr, L val, int v = 1, int l = -1, int r = -1) {
        if (v == 1 && l == -1 && r == -1) { l = 0; r = n - 1; }
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { tag(v, l, r, val); return; }
        pushDown(v, l, r);
        int m = (l + r) / 2;
        update(ql, qr, val, 2 * v, l, m);
        update(ql, qr, val, 2 * v + 1, m + 1, r);
        t[v] = combine(t[2 * v], t[2 * v + 1]);
    }
    T query(int ql, int qr, int v = 1, int l = -1, int r = -1) {
        if (v == 1 && l == -1 && r == -1) { l = 0; r = n - 1; }
        if (qr < l || r < ql) return ident;
        if (ql <= l && r <= qr) return t[v];
        pushDown(v, l, r);
        int m = (l + r) / 2;
        return combine(query(ql, qr, 2 * v, l, m), query(ql, qr, 2 * v + 1, m + 1, r));
    }
};

/* ================================= Sparse Table (idempotent) ==================================== */
template<typename T, typename F = function<T(const T&, const T&)>>
struct SparseTable {
    vector<vector<T>> table;
    vector<int> logs;
    F merge;
    SparseTable(const vector<T> &a, F merge) : merge(merge) {
        int n = a.size(), LOG = 32 - __builtin_clz(max(n, 1));
        logs.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) logs[i] = logs[i / 2] + 1;
        table.assign(LOG + 1, vector<T>(n));
        table[0] = a;
        for (int j = 1; j <= LOG; j++)
            for (int i = 0; i + (1 << j) <= n; i++)
                table[j][i] = merge(table[j - 1][i], table[j - 1][i + (1 << (j - 1))]);
    }
    T query(int l, int r) const {
        int j = logs[r - l + 1];
        return merge(table[j][l], table[j][r - (1 << j) + 1]);
    }
};

/* ================================= LCA (binary lifting) ======================================== */
struct LCA {
    int n, LOG;
    vector<vector<int>> up;
    vector<int> depth;
    vector<vector<int>> &g;
    LCA(vector<vector<int>> &g, int n) : n(n), g(g) {
        LOG = max(1, 32 - __builtin_clz(max(n, 1)));
        up.assign(LOG + 1, vector<int>(n, -1));
        depth.assign(n, 0);
    }
    void build(int root) {
        vector<char> visited(n, 0);
        vector<int> st;
        st.reserve(n);
        st.push_back(root); visited[root] = 1; up[0][root] = -1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : g[u]) if (!visited[v]) {
                visited[v] = 1;
                depth[v] = depth[u] + 1;
                up[0][v] = u;
                st.push_back(v);
            }
        }
        for (int j = 1; j <= LOG; j++)
            for (int v = 0; v < n; v++)
                up[j][v] = up[j - 1][v] == -1 ? -1 : up[j - 1][up[j - 1][v]];
    }
    int kth_anc(int u, int k) {
        for (int j = 0; j <= LOG && u != -1; j++) if (k & (1 << j)) u = up[j][u];
        return u;
    }
    int lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        u = kth_anc(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int j = LOG; j >= 0; j--)
            if (up[j][u] != up[j][v]) { u = up[j][u]; v = up[j][v]; }
        return up[0][u];
    }
    int dist(int u, int v) { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }
};

/* ===================================== graph algorithms ======================================== */
vector<ll> bfs(int src, const vector<vector<int>> &g) {
    vector<ll> dist(g.size(), -1);
    queue<int> q;
    dist[src] = 0; q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
    }
    return dist;
}

vector<ll> dijkstra(int src, const vector<vector<pll>> &g) {
    vector<ll> dist(g.size(), INF);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    dist[src] = 0; pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto &[v, w] : g[u]) {
            if (dist[u] + w < dist[v]) { dist[v] = dist[u] + w; pq.push({dist[v], v}); }
        }
    }
    return dist;
}

#ifdef LOCAL
struct Timer {
    chrono::steady_clock::time_point start = chrono::steady_clock::now();
    ~Timer() {
        auto end = chrono::steady_clock::now();
        cerr << "Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << "ms\n";
    }
} timer_;
#endif

#ifdef LOCAL
template<typename T> void dbg_out(const T &x);

template<typename A, typename B>
void dbg_out(const pair<A, B> &p) { cerr << "(" << p.first << ", " << p.second << ")"; }

inline void dbg_out(const string &s) { cerr << '"' << s << '"'; }

template<size_t I = 0, typename... Ts>
void dbg_tuple(const tuple<Ts...> &t) {
    if constexpr (I < sizeof...(Ts)) {
        if constexpr (I > 0) cerr << ", ";
        cerr << get<I>(t);
        dbg_tuple<I + 1>(t);
    }
}
template<typename... Ts> void dbg_out(const tuple<Ts...> &t) { cerr << "("; dbg_tuple(t); cerr << ")"; }

template<typename T, typename = void> struct is_iterable : false_type {};
template<typename T> struct is_iterable<T, void_t<decltype(begin(declval<T>())), decltype(end(declval<T>()))>> : true_type {};

template<typename T>
void dbg_out(const T &x) {
    if constexpr (is_iterable<T>::value) {
        cerr << "{";
        bool first = true;
        for (const auto &e : x) { if (!first) cerr << ", "; first = false; dbg_out(e); }
        cerr << "}";
    } else {
        cerr << x;
    }
}
template<typename T> void dbg_out(stack<T> s) { vector<T> v; while (!s.empty()) { v.pb(s.top()); s.pop(); } reverse(all(v)); dbg_out(v); }
template<typename T> void dbg_out(queue<T> q) { vector<T> v; while (!q.empty()) { v.pb(q.front()); q.pop(); } dbg_out(v); }
template<typename T, typename C, typename Cmp> void dbg_out(priority_queue<T, C, Cmp> pq) { vector<T> v; while (!pq.empty()) { v.pb(pq.top()); pq.pop(); } dbg_out(v); }

void dbg_print() { cerr << "\n"; }
template<typename T, typename... Rest>
void dbg_print(const T &x, const Rest &...rest) {
    dbg_out(x);
    if (sizeof...(rest)) cerr << " | ";
    dbg_print(rest...);
}
#define debug(...) cerr << "[" << #__VA_ARGS__ << "] = ", dbg_print(__VA_ARGS__)
#else
#define debug(...) 42
#endif

/* ========================================= solve ================================================ */
const ll inf=4e18;
void solve();
int main() {
    fastIO();
    int T = 1;
    cin >> T;
    while (T--) solve();
    return 0;
}


vll lft(const vll &v){
    ll n=v.size();
    vll b(n,inf);

    fr(i,1,n) b[i]=min(b[i-1],v[i-1]-(i-1));
    return b;
}

vll rgt(const vll &v){
    ll n=v.size();
    vll b(n,inf);

    for(ll i=n-2;i>=0;i--) b[i]=min(b[i+1],v[i+1]+(i+1));
    return b;
}
vector<bool> pick(const vll &v){
    ll n=v.size();
    vll l=lft(v),r=rgt(v);

    vector<bool> c(n,false);
    fr(i,0,n){
        if(l[i]>v[i]-i && r[i]>v[i]+i) c[i]=true;
    }
    return c;
}
vll sim(const vll &v,const vector<bool> &c){
    ll n=v.size();
    vll h(n,inf);
    fr(i,0,n){
        if(c[i]) h[i]=v[i];
    }
    fr(i,1,n) h[i]=min(h[i],h[i-1]+1);
    for(ll i=n-2;i>=0;i--) h[i]=min(h[i],h[i+1]+1);
    return h;
}
void solve(){
    ll n; cin>>n;
    vll v(n); fr(i,0,n)cin>>v[i];
    vector<bool> c=pick(v);
    vll h=sim(v,c);
    fr(i,0,n){
        if(h[i]!=v[i]){
            cout<<-1<<endl;
            return;
        }
    }
    ll s=0;
    fr(i,0,n){
        if(c[i]) s++;
    }
    cout<<s<<endl;
}
