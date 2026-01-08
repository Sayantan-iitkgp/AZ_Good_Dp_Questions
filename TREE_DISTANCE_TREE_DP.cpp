/*Description
You are given a tree with n vertices and a positive number k. Find the number of distinct pairs of the vertices that have a distance of exactly k between them. Note that pairs (v, u) and (u, v) are considered to be the same pair.
The distance between two vertices of a tree is the length (in edges) of the shortest path between these vertices.

Input Format:
N<=100000
K<=500
Test Cases =T<=100000
SUM OF N OVER ALL TEST CASES LESS THAN EQUALS TO 100000

OUTPUT
For each test case, print the number of distinct pairs of the tree's vertices which have a distance of exactly k between them in a new line.*/

#include<bits/stdc++.h>
using namespace std;
#define ll long long int
#define pb push_back
#define pf push_front
#define st string
//#define for(i,a,b) for(ll i=a; i<=b; i++)
#define rfor(i,a,b) for(ll i=a; i>=b; i--)
#define ub upper_bound
#define lb lower_bound
#define Min min_element
#define Max max_element
#define ld long double
#define endl "\n"
/*#define minheappr priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>>
#define minheap priority_queue<ll,vector<ll>,greater<ll>>*/
//IMPORTANT NOTES ------>cout<<ans;  cout<<flush; -----> IN THE TIME OF INTERACTIVE PROBLEM
ll n,k;
const ll INF=1e18+1;
vector<vector<ll>> T,indp,outdp;
//ll indp[100001][501],outdp[100001][501];
void indfs(ll vertex,ll par)
{
    for(auto child : T[vertex])
    {
        if(child==par)
        {
            continue;
        }
        indfs(child,vertex);
        for(ll i=1; i<=k; i++)
        {
            indp[vertex][i]+=indp[child][i-1];
        }
    }
}
void outdfs(ll vertex,ll par)
{
    for(ll i=1; i<=k; i++)
    {
        outdp[vertex][i]+=outdp[par][i-1];
        if((i>=2)&&(par!=0))
        {
            outdp[vertex][i]+=indp[par][i-1];
            outdp[vertex][i]-=indp[vertex][i-2];
        }
    }
    for(auto child : T[vertex])
    {
        if(child==par)
        {
            continue;
        }
        outdfs(child,vertex);
    }
}
//MAIN RUNNING FUNCTION
int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);
    cout.tie(NULL);
    ll t;
    cin>>t;
    while(t--)
    {
        cin>>n>>k;
        vector<vector<ll>> G(n+1),a(n+1),b(n+1);
        for(ll i=1; i<n; i++)
        {
            ll u,v;
            cin>>u>>v;
            G[u].pb(v);
            G[v].pb(u);
        }
        T=G;
        for(ll i=0; i<=n; i++)
        {
            for(ll j=0; j<=k; j++)
            {
                a[i].pb(0LL);
                b[i].pb(0LL);
            }
            if(i>0)
            {
                a[i][0]=1;
                b[i][0]=1;
            }
        }
        indp=a;
        outdp=b;
        indfs(1,0);
        outdfs(1,0);
        /*for(ll i=1;i<=n;i++){
            for(ll j=0;j<=k;j++){
                cout<<outdp[i][j]<<" ";
            }
            cout<<endl;
        }*/
        ll ans=0;
        for(ll i=1; i<=n; i++)
        {
            ans+=indp[i][k];
            ans+=outdp[i][k];
        }
        ans/=2;
        cout<<ans<<endl;
    }
    return 0;
}


