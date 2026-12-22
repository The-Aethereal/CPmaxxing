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
    ll n;cin>>n;
    if(n==1){cout<<1<<endl;return;}
    ll sp=0;ll tmp=n;ll i=2;
    for(i=2;i*i<=n;i++){
        if(n%i==0){sp=i;break;}
    }
    if(sp==0){cout<<n<<endl;return;}
    ll m=n;
    while(m%sp==0)m/=sp;
    ll ans;
    if(m==1)ans=sp;
    else ans=1;
    cout<<ans<<endl;
}