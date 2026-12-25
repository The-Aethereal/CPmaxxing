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
    ll n, m;
    cin>>n>>m;
    string s;
    cin>>s;
    ll cr=0, cc=0;
    ll mnr=0, mxr=0, mnc=0, mxc=0;
    ll r=1, c=1;
    ll sz=s.size();
    ll chk=0;
    fr(i,0,sz){
        ll ncr=cr, ncc=cc;
        if(s[i]=='L'){
            ncc--;
        } else if(s[i]=='R'){
            ncc++;
        } else if(s[i]=='U'){
            ncr--;
        } else {
            ncr++;
        }
        ll tmnr=min(mnr,ncr);
        ll tmxr=max(mxr,ncr);
        ll tmnc=min(mnc,ncc);
        ll tmxc=max(mxc,ncc);
        if(tmxr-tmnr>=n){
            break;
        }
        if(tmxc-tmnc>=m){
            break;
        }
        cr=ncr;  cc=ncc;
        mnr=tmnr; mxr=tmxr;
        mnc=tmnc; mxc=tmxc;
        r=1-mnr;
        c=1-mnc;
    }
    cout<<r<<" "<<c<<endl;
}