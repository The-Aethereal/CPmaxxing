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
    string s;
    cin>>s;
    ll n=s.size();
    vector<set<ll>> g(26);
    fr(i,0,n-1){
        ll u=s[i]-'a';
        ll v=s[i+1]-'a';
        g[u].insert(v);
        g[v].insert(u);
    }
    fr(i,0,26){
        if(g[i].size()>2){
            cout<<"NO"<<endl;
            return;
        }
    }
    string ans="";
    vec vis(26,0);
    ll tot=0;
    fr(i,0,26){
        if(vis[i]==0){
            if(g[i].size()<=1){
                ll cur=i;
                while(cur!=-1){
                    vis[cur]=1;
                    ans.pb((char)('a'+cur));
                    ll nxt=-1;
                    for(auto to:g[cur]){
                        if(vis[to]==0){
                            nxt=to;
                            break;
                        }
                    }
                    cur=nxt;
                }
            }
        }
    }
    if(ans.size()<26){
        cout<<"NO"<<endl;
    }else{
        cout<<"YES"<<endl;
        cout<<ans<<endl;
    }
}