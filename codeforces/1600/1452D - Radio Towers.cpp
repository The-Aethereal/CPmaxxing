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

void solve(){
  ll n;   cin>>n;
    ll md=998244353; ll iv=499122177;
   vec v(n+5,0);
 v[1]=1; v[2]=1;
    ll op=1; ll t=0;
   fr(i,3,n+1){
       v[i]=(v[i-1]+v[i-2])%md;
       t+=v[i]%2;
   }
    ll x=v[n];
  fr(i,0,n){
      op=(op*iv)%md;
  }
    ll rs=(x*op)%md;
   if(n<1){ cout<<0<<endl; return; }
  cout<<rs<<endl;
}

signed main(){
    fast
    ll T=1;
    //cin>>T;
    while(T--){
        solve();
    }
    return 0;
}