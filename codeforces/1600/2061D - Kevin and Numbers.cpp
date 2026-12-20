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
    ll n,m;
    cin>>n>>m;
 vec a(n);
    ll sa=0,sb=0;
    fr(i,0,n){
        cin>>a[i];
     sa+=a[i];
    }
    priority_queue<ll> pq;
    fr(i,0,m){
        ll x;
        cin>>x;
        sb+=x;
        pq.push(x);
    }
    if(sa!=sb){
        cout<<"No"<<endl;
        return;
    }
    sort(all(a));
    ll c=0;
    ll ok=1;
    ll dmy=0;
    while(!pq.empty()){
        ll u=pq.top();
        pq.pop();
        ll v=a.back();
        if(u<v){
            ok=0;
            break;
        }
        if(u==v){
            a.pop_back();
        }else{
            if(c>=n-m){
                ok=0;
                break;
            }
            c++;
            pq.push(u/2);
            pq.push((u+1)/2);
        }
    }
    if(ok==1){
        cout<<"Yes"<<endl;
    }else{
        cout<<"No"<<endl;
    }
}