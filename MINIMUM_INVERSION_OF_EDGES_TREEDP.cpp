/*Description
You are given a graph of N nodes having N-1 directed edges. If we don't take the direction of edges into consideration then the graph is a tree.
You have to find all the nodes u, such that it is possible to move from node u to all the other nodes by changing the direction of minimum number of edges.
Print the minimum number of inversions required such that it is possible to reach all the nodes from a node u. After that print all the possible node u in ascending order in the next line.

Input Format
The first line contains an integer T ( 1 ≤ T ≤ 10^5) - the number of test cases.
The first line of each test case contains an integer N( 1 ≤ N≤ 10^5).
The next N-1 lines contain a description of an edge → ui, vi (1 ≤ ui, vi ≤ N, ui≠vi,). Vertices ui and vi are connected by a directed edge from ui to vi.
It is guaranteed that sum of all N over all test cases does not exceed 10^6.

Output Format
Print the minimum number of inversions required such that it is possible to reach all the nodes from a node u. After that print all the possible node u in ascending order in the next line.*/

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
ll k1,k2,n;
ll M=1e8;
st l,r;
const ll INF=1e18+1;
vector<vector<ll>> T;
unordered_map<ll,unordered_set<ll>> m;
ll indp[100001],outdp[100001];

//indfs
void indfs(ll vertex, ll par)
{
    ll ans=0;
    for(auto child : T[vertex])
    {
        if(child==par)
        {
            continue;
        }
        if(((m[vertex]).find(child))==(m[vertex].end()))
        {
            ans++;
        }
        indfs(child,vertex);
        ans+=indp[child];
    }
    indp[vertex]=ans;
}

//outdfs
void outdfs(ll vertex, ll par)
{
    ll ans=0;
    if(par>0)
    {
        ans+=(outdp[par]+indp[par]-indp[vertex]);
        if(((m[par]).find(vertex))==((m[par]).end()))
        {
            ans--;
        }
        else
        {
            ans++;
        }
    }
    outdp[vertex]=ans;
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
        cin>>n;
        unordered_map<ll,unordered_set<ll>> q;
        vector<vector<ll>> G(n+1);
        for(ll i=1; i<n; i++)
        {
            ll u,v;
            cin>>u>>v;
            G[u].pb(v);
            G[v].pb(u);
            q[u].insert(v);
        }
        T=G;
        m=q;
        for(ll i=0; i<=n; i++)
        {
            indp[i]=0;
            outdp[i]=0;
        }
        indfs(1,0);
        outdfs(1,0);
        ll a[n+1];
        ll ans=INF;
        vector<ll> v;
        for(ll i=1; i<=n; i++)
        {
            a[i]=indp[i]+outdp[i];
            ans=min(ans,a[i]);
        }
        for(ll i=1; i<=n; i++)
        {
            if(a[i]==ans)
            {
                v.pb(i);
            }
        }
        cout<<ans<<endl;
        for(ll i=0; i<v.size(); i++)
        {
            cout<<v[i]<<" ";
        }
        cout<<endl;
    }
    return 0;
}
