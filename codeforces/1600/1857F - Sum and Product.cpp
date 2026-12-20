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
    map<ll,ll> cnt;
    for(ll a: v) cnt[a]++;
    ll m; cin>>m;
    while(m--){
        ll x,y; cin>>x>>y;
        ll d=(ll)x*x-4*(ll)y;
        if(d<0){ cout<<0<<" "; continue; }
        ll rt=sqrtl((ld)d);
        while((ll)rt*rt>d) rt--;
        while((ll)(rt+1)*(rt+1)<=d) rt++;
        if((ll)rt*rt!=d){ cout<<0<<" "; continue; }
        ll u=(x-rt)/2, w=(x+rt)/2;
        ll k1=cnt.count(u)?cnt[u]:0, k2=cnt.count(w)?cnt[w]:0;
        cout<<(u==w ? k1*(k1-1)/2 : k1*k2)<<" ";
    }
    cout<<endl;
}