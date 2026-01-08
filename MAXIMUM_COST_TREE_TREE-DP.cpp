/*You are given a tree consisting exactly of 𝑛 vertices. Each vertex 𝑣 of this tree has a value 𝑎𝑣 assigned to it.
Let 𝑑𝑖𝑠𝑡(𝑥,𝑦) be the distance between the vertices 𝑥 and 𝑦. The distance between the vertices is the number of edges on the simple path between them.
Let's define the cost of the tree as the following value: firstly, let's fix some vertex of the tree. Let it be 𝑣. Then the cost of the tree is
Your task is to calculate the maximum as well as minimum possible cost of the tree if you can choose 𝑣 arbitrarily to calculate the answer for both the case.

Input Format
The first line contains an integer T ( 1 ≤ T ≤ 10^5) - the number of test cases.
The first line of each test case contains an integer N( 1 ≤ N≤ 10^5).

The second line of each test case contains N space-separated integers  1 ≤ ai ≤ 10^5.
The next N-1 lines contain a description of an edge → ui, vi (1 ≤ ui, vi ≤ N, ui≠vi,). Vertices ui and vi are connected by an undirected edge.

It is guaranteed that sum of all N over all test cases does not exceed 10^6.

Output Format
For each test print the maximum and minimum cost in a new line.*/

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
ll indp[100001],outdp[100001],val[100001],sum[100001];
ll total;
//indfs
void indfs(ll vertex, ll par)
{
    ll ans=(sum[vertex]-val[vertex]);
    for(auto child : T[vertex])
    {
        if(child==par)
        {
            continue;
        }
        indfs(child,vertex);
        ans+=indp[child];
    }
    indp[vertex]=ans;
}

//outdfs
void outdfs(ll vertex, ll par)
{
    ll ans=(total-sum[vertex]);
    if(par>0)
    {
        ans+=outdp[par];
        ans+=(indp[par]-indp[vertex]-sum[vertex]);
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

//dfs for subtree sum
void dfs(ll vertex,ll par)
{
    ll ans=val[vertex];
    for(auto child : T[vertex])
    {
        if(child==par)
        {
            continue;
        }
        dfs(child,vertex);
        ans+=sum[child];
    }
    sum[vertex]=ans;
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
        total=0;
        for(ll i=1; i<=n; i++)
        {
            cin>>val[i];
            total+=val[i];
        }
        vector<vector<ll>> G(n+1);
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
            indp[i]=0;
            outdp[i]=0;
            sum[i]=0;
        }
        dfs(1,0);
        indfs(1,0);
        outdfs(1,0);
        ll a[n+1];
        ll ans1=0,ans2=INF;

        for(ll i=1; i<=n; i++)
        {
            a[i]=indp[i]+outdp[i];
            ans1=max(ans1,a[i]);
            ans2=min(ans2,a[i]);
        }
        cout<<ans1<<" "<<ans2<<endl;
    }
    return 0;
}
