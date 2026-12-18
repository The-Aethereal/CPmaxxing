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
    ll n,k;
    cin>>n>>k;
    vector<vector<ll>> a(n,vector<ll>(k));
    vec pw(k);
    map<ll,ll> mp;
    pw[0]=1;
    fr(i,1,k)pw[i]=pw[i-1]*3;
    fr(i,0,n){
        fr(j,0,k)cin>>a[i][j];
        ll z=0;
        fr(j,0,k){
            z+=a[i][j]*pw[j];
        }
        mp[z]=i;
    }
    vec d(n,0);
    fr(i,0,n){
      fr(j,i+1,n){
            ll z=0;
            fr(t,0,k){
                ll x;
                if(a[i][t]==a[j][t])x=a[i][t];
                else{
                    x=3-a[i][t]-a[j][t];
                }
                z+=x*pw[t];
            }
            auto it=mp.find(z);
            if(it!=mp.end()){
                ll w=it->ss;
                if(w>j){
                    d[i]++;  d[j]++;
                    d[w]++;
                }
            }
        }
    }
    ll op=0;
    fr(i,0,n){
        op+=d[i]*(d[i]-1)/2;
    }
    cout<<op<<endl;
}