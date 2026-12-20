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
    ll n,k;
      cin>>n>>k;
    vec a,b; ll mx=0,fl=0;
    fr(i,0,n){
        ll x; cin>>x;
        if(x>0){
            a.pb(x);
            if(x>mx){ mx=x; }
        }else if(x<0){
            ll y=-x;
            b.pb(y);   if(y>mx) mx=y;
        }else{ fl++; }
    }
    sort(rall(a));   sort(rall(b));
    ll op=0; ll sa=a.size(); ll sb=b.size();
    ll tmp=0;
    for(ll i=0;i<sa;i+=k){
        op+=2*a[i];
        tmp+=a[i];
    }
    for(ll i=0;i<sb;i+=k){  op+=2*b[i];  }
    if(mx>0){
        op-=mx;
    }
    cout<<op<<endl;
}