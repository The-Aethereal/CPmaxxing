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
    ll n; cin>>n;
    vector<vector<ll>> g(n+1);
    vector<pi> es;
    vector<ll> dg(n+1,0);
    for(ll i=0;i<n-1;i++){
        ll u,v;   cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
        dg[u]++; dg[v]++;
        es.pb({u,v});
    }
    ll lf=0;
    for(ll i=1;i<=n;i++){
        if(dg[i]==1) lf++;
    }
    ll ans=lf*(n-lf);
    vector<ll> lw(n+1,0), l1(n+1,0);
    for(ll u=1;u<=n;u++){
        for(ll v: g[u]){
            if(dg[v]==1){
                lw[u]++;
                l1[u]=v;
            }
        }
    }
    vector<ll> zc(n+1,0);
    for(ll i=1;i<=n;i++){
        if(dg[i]>=2){
            if(lw[i]==0) zc[i]=1;
        }
    }
    vector<ll> par(n+1,0), od, mrk(n+1,0);
    od.reserve(n);
    par[1]=0;
    mrk[1]=1;
    od.pb(1);
    for(ll i=0;i<(ll)od.size();i++){
        ll u=od[i];
        for(ll w: g[u]){
            if(!mrk[w]){
                mrk[w]=1;
                par[w]=u;
                od.pb(w);
            }
        }
    }
    vector<ll> dn(n+1,0);
    for(ll i=1;i<=n;i++) dn[i]=zc[i];
    for(ll i=n-1;i>=1;i--){
        dn[par[od[i]]]+=dn[od[i]];
    }
    ll tot=dn[1];
    ll dbg=0;
    ll rem=0;
    for(ll y=1;y<=n;y++){
        for(ll x: g[y]){
            ll ok=0;
            if(lw[x]>=2) ok=1;
            else if(lw[x]==1 && l1[x]!=y) ok=1;
            if(ok==0) continue;
            ll z;
            if(par[x]==y) z=tot-dn[x];
            else z=dn[y];
            ll h=dg[x]-lw[x];
            if(dg[y]>=2) h=h-1;
            ans+=z*h;
            dbg++;
        }
    }
    cout<<ans<<endl;
}