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
    ll n,x;cin>>n>>x;
    ll ans=0;
    ll N1=n-x;ll low=2*(x-1);
    if(N1>0){
        for(ll i=1;i*i<=N1;i++){
            if(N1%i==0){
                ll d1=i; ll d2=N1/i;
                if(d1%2==0&&d1>=low&&d1>=2) ans++;

                if(d2!=d1){
                    if(d2%2==0&&d2>=low&&d2>=2)
                    ans++;
                }
            }
        }
    }
    if(x>=2){
        ll N2=n+x-2;ll low2=2*(x-1);
        if(N2>0){
            for(ll i=1;i*i<=N2;i++){
                if(N2%i==0){
                    ll d1=i;ll d2=N2/i;
                    if(d1%2==0&&d1>low2)ans++;
                    if(d2!=d1){
                        if(d2%2==0&&d2>low2)ans++;
                    }
                }
            }
        }
    }
    cout<<ans<<endl;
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