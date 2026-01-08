/*Description
Find the minimum number of edges to be deleted to make a Directed Graph a DAG (directed acyclic graph).

Input Format
The first line contains an integer T (1 ≤ T ≤ 50) - the number of testcases.

The first line of each test case contains an integer N. 1 ≤ N ≤ 15.

The next N lines contains N space-separated integers, IsEdge[i][j] which denotes if there is an edge from node i to node j. IsEdge[i][j] = 0 if there is no edge from node i to node j and IsEdge[i][j] = 1 if there is an edge from node i to node j.

Given graph is directed.

Output Format
For each test case print the output in a new line.*/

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
ll n,m;
const ll INF=1e18+1;
ll a[16][16],dp[100000];

ll rec(ll level,ll mask)
{
//base case
    if(level==(n+1))
    {
        return dp[mask]=0;
    }
//cache check
    if(dp[mask]!=-1)
    {
        return dp[mask];
    }
//transitions
    ll ans=INF;
    for(ll i=1; i<=n; i++)
    {
        if((mask&(1<<(i-1)))==0)
        {
            ll x=0;
            for(ll j=1; j<=n; j++)
            {
                if((a[i][j]==1)&&((mask&(1<<(j-1)))!=0))
                {
                    x++;
                }
            }
            ans=min(ans,x+rec(level+1,mask|(1<<(i-1))));
        }
    }
//save and return
    return dp[mask]=ans;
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
        ll x=(1<<n)-1;
        for(ll i=1; i<=n; i++)
        {
            for(ll j=1; j<=n; j++)
            {
                cin>>a[i][j];
            }
        }
        if(n==1){cout<<"0"<<endl; continue;}
        for(ll i=0; i<=x; i++)
        {
            dp[i]=-1;
        }
        ll ans=rec(1,0);
        cout<<ans<<endl;
    }
    return 0;
}
