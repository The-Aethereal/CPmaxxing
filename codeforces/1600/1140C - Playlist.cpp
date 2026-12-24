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
    //cin>>T;
    while(T--){
        solve();
    }
    return 0;
}

void solve(){
ll n,k;   cin>>n>>k;
  vector<pi> v(n);
fr(i,0,n){   cin>>v[i].ss>>v[i].ff;
}
sort(rall(v));
  priority_queue<ll,vec,greater<ll>> q;
ll sm=0,op=0; ll tp=0,xd=0;
fr(i,0,n){
  q.push(v[i].ss);  sm+=v[i].ss;
  tp++;
   if(tp>k){
     sm-=q.top();
     q.pop();   tp--;
   }
  xd=sm*v[i].ff;
  if(xd>op){   op=xd;}
}
cout<<op<<endl;
}