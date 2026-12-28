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
    ll n,m,k;  cin>>n>>m>>k;
    vi(v,n);
    ll c=m-1;
    if(k<c){ c=k; }
    ll u=m-1-c;  ll d=n-m;
    vec r;   ll z=0;
    fr(p,0,c+1){
        ll mn=2000000005;
        for(ll q=0;q<=u;q++){
            ll x=v[p+q];
            ll y=v[p+q+d];   ll mx=x;
            if(y>mx){
                mx=y;
            }
            if(mx<mn){  mn=mx; }
            z++;
        }
        r.pb(mn);
    }
    ll ans=maxi(r);
    cout<<ans<<endl;
}