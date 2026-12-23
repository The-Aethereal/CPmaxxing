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
    ll l,r; cin>>l>>r;
    ll n=r-l+1;
    vec v(n);
    fr(i,0,n){ cin>>v[i]; }
    vec b0(18,0),b1(18,0);
    ll k=0;
    fr(i,0,n){
        ll x=i+l;   ll y=v[i];
        fr(j,0,17){
          if((x>>j)&1){ b0[j]++; }
          if((y>>j)&1){   b1[j]++; }
        }
        k+=y;
    }
    ll op=0; ll fl=0;
    fr(j,0,17){
      ll z=n-b0[j];
      if(b0[j]==z){
          fl++;
      }else{
          if(b0[j]!=b1[j]){   op+=(1LL<<j); }
      }
    }
    cout<<op<<endl;
}