/*Description
Find the number of ways to Tile NxM rectangle with dominoes. A domino is 2 * 1 or 1 * 2 rectangle.

Input Format
The first line contains an integer T (1 ≤ T ≤ 100) - the number of testcases.

The first line of each test case contains two space-separated integers N, M. 1 ≤ N, M ≤ 12.*/

#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#define ll long long int
#define pb push_back
#define ub upper_bound
#define lb lower_bound
#define st string
#define fi first
#define se second
ll M =1e9+7;
ll INF = 1e18 + 9;

// Ordered Set (unique elements)
typedef tree<
ll,
null_type,
less<ll>,
rb_tree_tag,
tree_order_statistics_node_update>
ordered_set;

// Ordered Multiset (duplicate elements)
typedef tree<
pair<ll,ll>,
     null_type,
     less<pair<ll,ll>>,
     rb_tree_tag,
     tree_order_statistics_node_update>
     ordered_multiset;


// Syntax for finding the number of strictly smaller values than any particular value "val" ------------>  s.order_of_key(val)
// Syntax for finding k-th smallest element in the current length container -------->*s.find_by_order(k-1)

ll binaryexp(ll a,ll b)
{
    ll ans=1;
    while(b>0)
    {
        if(b&1)
        {
            ans=((ans*a)%M);
        }
        b>>=1;
        a=((a*a)%M);
    }
    return ans;
}

ll fact(ll x)
{
    ll ans=1;
    for(ll i=1; i<=x; i++)
    {
        ans=(ans*i)%M;
    }
    return ans;
}
ll n,m;
ll dp[1002][11][1026];

ll rec(ll row,ll col,ll mask)
{
//base case
    if(row==n)
    {
        //Checking that no extra part of previous row is coming to this row or not because if any part is coming then it means that the tiling is not perfect
        if(mask==0)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
//cache state
    if(dp[row][col][mask]!=-1)
    {
        return dp[row][col][mask];
    }

//transitions
    ll ans;
    if(mask&(1<<col))
    {
        //When the cell is already filled
        ll z=mask-(1<<col);
        if(col==m-1)
        {
            //If it is last column then go to the first column of the next row
            ans=rec(row+1,0,z);
        }
        else
        {
            //Otherwise go to the next column of the same row
            ans=rec(row,col+1,z);
        }
    }
    else
    {
        //When the cell is not filled

        ll z=mask|(1<<col);
        if(col==m-1)
        {
            //If it is last column then go to the first column of the next row
            //As it is last column no scope for filling with horizontal block (1 x 2 type)
            //fill it by vertical domingo (2 x 1 type)
            ans=rec(row+1,0,z);
        }
        else
        {
            //fill it by vertical domingo (2 x 1 type)
            ans=rec(row,col+1,z);

            if((mask&(1<<(col+1)))==0)
            {
                //If next cell in the column is free then we can fill it with horizontal block
                ll w=mask|(1<<(col+1));
                ans=(ans+rec(row,col+1,w))%M;
            }
        }
    }

    //save and return
    return dp[row][col][mask]=ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    //freopen("zone_in_input.txt", "r", stdin);   // Read input file
    //freopen("zone_in_output.txt", "w", stdout); // Write output file
    ll T;
    T=1;
    while (T--)
    {
        memset(dp,-1,sizeof(dp));
        cin>>n>>m;
        swap(n,m);
        ll ans=rec(0,0,0);

        cout<<ans<<endl;
    }
    return 0;
}
