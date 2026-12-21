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
#define vin ll n; cin>>n; vector<ll> v(n); for(ll i=0;i<n;i++){cin>>v[i];}
#define fr(i,k,n) for(ll i=k;i<n;i++)
#define fast ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#define rall(x) (x).rbegin(), (x).rend()
void solve(){
    string s;cin>>s;
    ll n=s.size();
    ll tot=0;
    for(ll i=0;i<n;i++)if(s[i]=='A')tot++;
    ll prev=-1;
    ll mn=1e9;
    for(ll i=0;i<n;i++)if(s[i]=='B'){
        if(prev==-1){
            ll len=i;
            if(len<mn)mn=len;
        }else{
            ll len=i-prev-1;
            if(len<mn)mn=len;
        }
        prev=i;
    }
    if(prev!=-1){
        ll len=n-1-prev;
        if(len<mn)mn=len;
        ll ans=tot-mn;
        cout<<ans<<endl;
    }else{
        cout<<0<<endl;
    }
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