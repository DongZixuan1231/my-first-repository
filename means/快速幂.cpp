#include <iostream>
using namespace std;
/*高效计算大整数幂，O(logn);
核心思想：将a^b拆解为多个a^(2^k)的乘积
如：a^13=a^(1101)=a^8*a^4*a^1*/
//计算(base^exp)%mod
long long mod_pow(long long base,long long exp,long long mod){
    long long result=1%mod;//应对mod==1的情况
    base%=mod;
    while(exp>0){
        if(exp&1)//当前二进制位为1
            result =(result*base)%mod;
        base=(base*base)%mod;//base倍增a^(2^k)
        exp>>=1;//指数右移
    }
    return result;
}


//factorize函数
/*将正整数n分解成质因数的乘积形式，并统计每个质因数出现次数
返回值是一个map<long long,int>,键为质因数，值为对应的指数（质因数出现次数）
map<long long,int> factorize(long long n)
eg:factorize(60) 返回{ {2,2}，{3,1}，{5,1} } 60=2*2*3*5        */
map<long long,int>fac;
for(long long i=2;i*i<=n;i++){
    while(n%i==0){
        fac[i]++;
        n/=i;
    }
}