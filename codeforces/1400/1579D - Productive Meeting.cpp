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
#define vi(v,n) vector<ll> v(n); for(ll i=0;i<n;i++){cin>>v[i];}
#define vin ll n;cin>>n;vector<ll> v(n);for(ll i=0;i<n;i++){cin>>v[i];}
#define fr(i,k,n) for(ll i=k;i<n;i++)
#define fast ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
#define rall(x) (x).rbegin(),(x).rend()
void solve(){
    ll n; cin>>n;
    priority_queue<pi> pq;
    fr(i,0,n){
        ll x; cin>>x;
        if(x>0) pq.push({x,i+1});
    }
    vector<pi> ans;
    while(pq.size()>=2){
        auto x=pq.top(); pq.pop();
        auto y=pq.top(); pq.pop();

        ans.pb({x.ss,y.ss});
        if(--x.ff>0) pq.push(x);
        if(--y.ff>0) pq.push(y);
    }
    cout<<ans.size()<<endl;
    for(auto &e:ans) cout<<e.ff<<" "<<e.ss<<endl;
}
signed main(){
    fast
    ll T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}