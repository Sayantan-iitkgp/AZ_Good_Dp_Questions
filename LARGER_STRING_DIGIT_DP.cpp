/*Description
String P is given, consisting of uppercase alphabets. You have to find the number of strings Q, such that string Q is lexicographically larger than string P and reverse of string Q is lexicographically larger than the reverse of string P. Since the answer can be large, print the number of integers modulo 109 + 7.

Input Format
The first line of the input contains one integer T - the number of test cases. Then T test cases follow.
The first line and only line of input contain string P.

Output Format
For each test case, print the number of strings Q.

Constraints
1 ≤ T ≤ 100
1 ≤ |P| ≤ 10^5 where |P| is the length of string P.
It is guaranteed that the sum of |P| for all test cases is not greater than 10^5.*/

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

ll M= 1e9+7,n;
st s;
ll is_prime[1000001],lp[1000001],hp[1000001],dp[100001][3];
ll Mod=998244353;
const ll INF = 1e18+1;
vector<vector<ll>> G;
vector<ll> b;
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
ll rec(ll level,ll flag)
{
//base case
    if(level==n){
        if(flag==2){return dp[level][flag]=1;}
        else{return dp[level][flag]=0;}
    }
//cache check
   if(dp[level][flag]!=-1){return dp[level][flag];}
//transitions
    ll ans=0;
    ll x=int(s[level]-'A');
    if(flag==1){
            ans=(ans+rec(level+1,1))%M;
        for(ll i=x+1;i<=25;i++){
            ans=(ans+rec(level+1,2))%M;
        }
    }
    else if(flag==2){
        for(ll i=0;i<x;i++){
            ans=(ans+rec(level+1,0))%M;
        }
        for(ll i=x;i<=25;i++){
            ans=(ans+rec(level+1,2))%M;
        }
    }
    else{
        for(ll i=0; i<=x;i++){
            ans=(ans+rec(level+1,0))%M;
        }
        for(ll i=x+1;i<=25;i++){
            ans=(ans+rec(level+1,2))%M;
        }
    }
//save and return
    return dp[level][flag]=ans;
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
    cin>>s;
    n=s.size();
    memset(dp,-1,sizeof(dp));
    ll ans=rec(0,1);
    cout<<ans<<endl;
    }
    return 0;
}
