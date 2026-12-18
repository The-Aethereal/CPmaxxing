#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ld long double
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define vec vector<ll>
#define pi pair<ll,ll>
#define all(x) (x).begin(), (x).end()
#define fr(i,k,n) for(ll i=k;i<n;i++)
#define fast ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

void solve(){
    ll n;cin>>n;
    string x;cin>>x;
    string a(n,'0'),b(n,'0');
    bool f=0;ll i;
ll dummy=0;
    for(i=0;i<n;i++){
        int d=x[i]-'0';
        if(!f){if(d==0){
            a[i]='0';b[i]='0';
            }
            else if(d==1){
                a[i]='1';b[i]='0';f=1;
                }
                else{a[i]='1';b[i]='1';
                }
                }
                else{a[i]='0';b[i]=char('0'+d);
                }
                }
                cout<<a<<endl;cout<<b<<endl;
                }
signed main(){
    fast;
ll T=1;cin>>T;
while(T--){solve();
}return 0;
}