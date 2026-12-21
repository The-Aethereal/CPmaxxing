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
    vin
    ll m=1;
    while(m<=n){
        m<<=1;
    }
    vec sq;
    for(ll k=0;k*k<m;k++){
        sq.pb(k*k);
    }
    ll sz=sq.size();
    vec f(m,0);
    f[0]=1;
    ll p=0;
    ll b=0;
    fr(i,0,n){
        p^=v[i];
        fr(j,0,sz){
            b+=f[p^sq[j]];
        }
        f[p]++;
    }
    ll tot=n*(n+1)/2;
    ll res=tot-b;
    if(res<0){
        res=0;
    }
    cout<<res<<endl;
}