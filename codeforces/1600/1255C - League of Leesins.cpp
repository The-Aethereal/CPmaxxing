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
    ll n;cin>>n;
    vector<vec> g(n+1);
    vector<vec> a(n-2,vec(3));
    ll z=0,fl=0;
    fr(i,0,n-2){
      fr(j,0,3){
          cin>>a[i][j];
          g[a[i][j]].pb(i); z+=a[i][j];
      }
    }
    vec p(n+1,0); vec u(n+1,0);
    ll st=0;
    fr(i,1,n+1){
        if(g[i].size()==1){
            st=i;  break;
        }
    }
    p[1]=st; u[st]=1;
    ll t0=g[st][0], x1=0;
    fr(j,0,3){
        ll vl=a[t0][j];
        if(g[vl].size()==2){ x1=vl; }
    }
    p[2]=x1;   u[x1]=1;
    fr(i,3,n+1){
        ll prv=p[i-2], cur=p[i-1]; ll nxt=0;
        for(ll ix:g[prv]){
            ll ok=0;
            fr(j,0,3){
                if(a[ix][j]==cur){ ok=1; }
            }
            if(ok){
              fr(j,0,3){
                  if(!u[a[ix][j]]){ nxt=a[ix][j]; fl++; }
              }
            }
        }
        p[i]=nxt; u[nxt]=1;
    }
    fr(i,1,n+1){ cout<<p[i];
        if(i<n){cout<<" ";} }
    cout<<endl;
}