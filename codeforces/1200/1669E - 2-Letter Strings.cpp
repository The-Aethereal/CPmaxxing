#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
#define lb lower_bound
#define ub upper_bound
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define last(x) (--x.end())
#define vec vector<ll>
#define pi pair<ll,ll>
#define all(x) (x).begin(), (x).end()
#define maxi(v) *max_element(all(v))
#define mini(v) *min_element(all(v))
#define vi(v,n) vector<ll> v(n); for(ll i=0; i<n; i++){cin>>v[i];}
#define vin ll n; cin>>n; vector<ll> v(n); for(ll i=0; i<n; i++){cin>>v[i];}
#define fr(i,k,n) for(ll i=k;i<n; i++)
#define fast ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#define rall(x) (x).rbegin(), (x).rend()

void solve();
signed main(){
    fast
    ll T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}

void solve(){
    ll n;
    cin>>n;
    vector<string> v(n);
    for(ll i=0;i<n;i++)cin>>v[i];
    map<char,ll> a;
      map<char,ll> b;
    map<string,ll> c;
    for(ll i=0;i<n;i++){
        a[v[i][0]]++;
        b[v[i][1]]++;
        c[v[i]]++;
    }
    ll op=0;
    ll tmp=0;
    for(auto &e:a){
        ll k=e.ss;
        op=op+k*(k-1)/2;
    }
    for(auto &e:b){
        ll k=e.ss;
        tmp=k*(k-1)/2;
        op=op+tmp;
    }
    ll dup=0;
    for(auto &e:c){
        ll k=e.ss;
        dup+=k*(k-1)/2;
    }
    op=op-2*dup;
    ll dbg=op;
    cout<<op<<endl;
}