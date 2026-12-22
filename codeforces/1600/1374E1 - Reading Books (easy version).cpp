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
ll n,k;  cin>>n>>k;
vec v1,v2,v3;
ll z=0,fg=0;
fr(i,0,n){
   ll t,a,b;   cin>>t>>a>>b;
if(a==1&&b==1){   v3.pb(t); }
 else if(a==1&&b==0){
     v1.pb(t);
 }else if(a==0&&b==1){ v2.pb(t); }
 else{ z++; }
}
sort(all(v1));
   sort(all(v2));
ll s1=v1.size(),s2=v2.size(),s3=v3.size();
ll mn=s1;
if(s2<mn){ mn=s2; }
ll chk=s3+mn;
if(chk<k){
    cout<<-1<<endl;   return;
}
vec v;
for(ll i=0;i<s3;i++){ v.pb(v3[i]); }
fr(i,0,mn){
 ll sm=v1[i]+v2[i];   v.pb(sm);
}
sort(all(v));
ll op=0,x=0;
for(ll i=0;i<k;i++){ op+=v[i]; x++; }
ll tmp=op;
if(fg==0){ cout<<tmp<<endl; }
}