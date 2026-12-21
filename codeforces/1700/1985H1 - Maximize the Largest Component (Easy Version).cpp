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
ll n,m;  cin>>n>>m;
vector<string> g(n);
fr(i,0,n){cin>>g[i];}
vec id(n*m,0); vec sz(1,0);
ll k=0, fl=0;
ll dx[4]={-1,1,0,0};
ll dy[4]={0,0,-1,1};
fr(i,0,n){
  fr(j,0,m){
    if(g[i][j]=='#'&&id[i*m+j]==0){
      k++;  ll c=0;
      queue<ll> q;
      q.push(i*m+j); id[i*m+j]=k;
      while(!q.empty()){
        ll u=q.front(); q.pop();
        c++;
        ll x=u/m, y=u%m;
        fr(d,0,4){
          ll nx=x+dx[d], ny=y+dy[d];
          if(nx>=0&&nx<n&&ny>=0&&ny<m){
            if(g[nx][ny]=='#'&&id[nx*m+ny]==0){
              id[nx*m+ny]=k; q.push(nx*m+ny);
            }
          }
        }
      }
      sz.pb(c);
    }
  }
}
ll op=0;
fr(i,1,k+1){
  if(sz[i]>op){op=sz[i];}
}
vec mk(k+1,-1);
for(ll r=0;r<n;r++){
  ll sm=0; fl=0;
  for(ll c=0;c<m;c++){
    if(g[r][c]=='.'){sm++; fl++;}
    fr(dr,-1,2){
      ll nr=r+dr;
      if(nr>=0&&nr<n){
        ll p=id[nr*m+c];
        if(p>0&&mk[p]!=r){
          mk[p]=r;  sm+=sz[p];
        }
      }
    }
  }
  if(sm>op){op=sm;}
}
for(ll c=0;c<m;c++){
  ll sm=0;
  for(ll r=0;r<n;r++){
    if(g[r][c]=='.') sm++;
    for(ll dc=-1;dc<=1;dc++){
      ll nc=c+dc;
      if(nc>=0&&nc<m){
        ll p=id[r*m+nc];
        if(p>0&&mk[p]!=c+n){
          mk[p]=c+n;
          sm+=sz[p];
        }
      }
    }
  }
  if(sm>op) op=sm;
}
cout<<op<<endl;
}