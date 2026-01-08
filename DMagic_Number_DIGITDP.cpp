/*Description
A number N is said to be D-Magic if digit D appears in the decimal representation of the number on only even positions. You have to tell the number of D-Magic numbers in the range A to B(both inclusive) that are multiple of M. Since the answer can be large, print the number of integers modulo 109 + 7.
It is given that the number of digits in A and B is the same and A ≤ B.

Input Format
The first line of the input contains one integer T - the number of test cases. Then T test cases follow.
The first line of each test case contains two space-separated integers M and D.
The second line of each test case contains one integer A.
The third line of each test case contains one integer B.

Output Format
Print single integer denoting the number of D-Magic numbers in the range A to B(both inclusive) that are multiple of M, modulo 109 + 7.

Constraints
1 ≤ T ≤ 5
1 ≤ M ≤ 2000
0 ≤ D ≤ 9
1 ≤ A ≤ B ≤ 10^2000 */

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
//#define vector v
//#define minheappr priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>>
#define minheap priority_queue<ll,vector<ll>,greater<ll>>

//IMPORTANT NOTES ------>cout<<ans;  cout<<flush; -----> IN THE TIME OF INTERACTIVE PROBLEM

ll M= 1e9+7,n,m,d;
st a,b;
ll is_prime[1000001],lp[1000001],hp[1000001],dp[2002][2][2][2002];
ll Mod=998244353;
const ll INF = 1e18+1;
vector<vector<ll>> G;
//ll dp[201][201],a[201][201];
//BINARY EXPONENTIATION FUNCTION
ll binaryexp(ll a,ll b)
{
    ll ans=1;
    while(b>0)
    {
        if(b&1)
        {
            ans=((ans*a));
        }
        b>>=1;
        a=((a*a));
    }
    return ans;
}
//SIEVE ALGORITHM
void prime_check()
{
    for(ll i=0; i<1000001; i++)
    {
        is_prime[i]=1;
        lp[i]=i;
        hp[i]=0;
    }
    is_prime[0]=0;
    is_prime[1]=0;
    hp[1]=1;
    for(ll i=2; i<1000001; i++)
    {
        if(is_prime[i]==0)
        {
            continue;
        }
        b.pb(i);
        lp[i]=min(i,lp[i]);
        hp[i]=max(i,hp[i]);
        for(ll j=(2*i); j<1000001; j+=i)
        {
            is_prime[j]=0;
            lp[j]=min(i,lp[j]);
            hp[j]=max(i,hp[j]);
        }
    }
}
//MONOTONE DEQUE DATA-STRUCTURE FOR SLIDING WINDOW
struct monotone_deque
{
    deque<ll> q;
//INSERTION OF ELEMENT IN MONOTONE DEQUE
    void Insert(ll x)
    {
        while((q.empty()==0)&&(q.back()>x))
        {
            q.pop_back();
        }
        q.push_back(x);
    }
//REMOVING OF ELEMENT FROM DEQUE
    void Remove(ll x)
    {
        if((q.empty()==0)&&(q.front()==x))
        {
            q.pop_front();
        }
    }
//MINIMUM ELEMENT EXTRACTING FROM DEQUE
    ll getMin()
    {
        ll ans;
        if(!q.empty())
        {
            ans=q.front();
        }
        else
        {
            ans=0;
        }
        return ans;
    }
};
ll rec(ll level,ll lotig, ll hitig, ll sum)
{
//base case
    if(level==n)
    {
        if(sum==0)
        {
            return dp[level][lotig][hitig][sum]=1;
        }
        else
        {
            return dp[level][lotig][hitig][sum]=0;
        }
    }
//cache check
    if(dp[level][lotig][hitig][sum]!=-1)
    {
        return dp[level][lotig][hitig][sum];
    }
//transitions
    ll ans=0;
    ll lo=0,hi=9;
    if(lotig==1)
    {
        lo=int(a[level]-'0');
    }
    if(hitig==1)
    {
        hi=int(b[level]-'0');
    }
    for(ll i=lo; i<=hi ; i++)
    {
        if((level%2)==1)
        {
            if(i!=d)
            {
                continue;
            }
            else
            {
                if((lotig==1)&&(hitig==1)&&(i==lo)&&(i==hi))
                {
                    ans=(ans+rec(level+1,1,1,(((sum*10)+i)%m)))%M;
                }
                else if((lotig==1)&&(i==lo))
                {
                    ans=(ans+rec(level+1,1,0,(((sum*10)+i)%m)))%M;
                }
                else if((hitig==1)&&(i==hi))
                {
                    ans=(ans+rec(level+1,0,1,(((sum*10)+i)%m)))%M;
                }
                else
                {
                    ans=(ans+rec(level+1,0,0,(((sum*10)+i)%m)))%M;
                }
            }
        }
        else{
        if(i==d)
        {
            continue;
        }
        if((lotig==1)&&(hitig==1)&&(i==lo)&&(i==hi))
        {
            ans=(ans+rec(level+1,1,1,(((sum*10)+i)%m)))%M;
        }
        else if((lotig==1)&&(i==lo))
        {
            ans=(ans+rec(level+1,1,0,(((sum*10)+i)%m)))%M;
        }
        else if((hitig==1)&&(i==hi))
        {
            ans=(ans+rec(level+1,0,1,(((sum*10)+i)%m)))%M;
        }
        else
        {
            ans=(ans+rec(level+1,0,0,(((sum*10)+i)%m)))%M;
        }
    }
    }
//save and return
    return dp[level][lotig][hitig][sum]=ans;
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
        cin>>m>>d;
        cin>>a>>b;
        n=a.size();
        for(ll i=0; i<=n; i++)
        {
            for(ll j=0; j<=1; j++)
            {
                for(ll k=0; k<=1; k++)
                {
                    for(ll l=0; l<=m; l++)
                    {
                        dp[i][j][k][l]=-1;
                    }
                }
            }
        }
        ll ans=rec(0,1,1,0);
        cout<<ans<<endl;
    }
    return 0;
}
