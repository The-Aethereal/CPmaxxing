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
    vec pf(n+2,0);
    ll op=0; ll z=0;
    for(ll i=0;i<n;i++){
        ll cr=0;   ll x=v[i];
       for(ll j=n-1;j>i;j--){
           ll y=v[j];
           op+=pf[y-1]*cr;
         if(y<x){
             cr++;   z++;
         }
       }
        fr(j,x,n+1){
          pf[j]++;
        }
    }
    if(z<0){  cout<<0<<endl;  return;  }
    cout<<op<<endl;
}