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
    ll d=abs(n-m); ll x=max(n,m);
    ll c=n+m;
    if(k<d||k>x){
        cout<<-1<<endl;  return;
    }
    string s="";
    ll f=0;
    if(n>=m){
        f=1;
        fr(i,0,k){s.pb('0');}
        ll r=n-k;
        fr(i,0,r){
            s.pb('1');
            s.pb('0');
        }
        ll e=m-r;
        for(ll i=0;i<e;i++){  s.pb('1'); }
    }
    else{
        f=2;
        for(ll i=0;i<k;i++){ s.pb('1'); }
        ll r=m-k;
        fr(i,0,r){ s.pb('0');   s.pb('1'); }
        ll e=n-r;
        fr(i,0,e){
            s.pb('0');
        }
    }
    if(f==1) c=0;
    cout<<s<<endl;
}