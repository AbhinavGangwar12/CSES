#include<iostream>
#include<vector>
using namespace std;

#define ll long long 
using namespace std;

const ll MOD = 1e9+7;
const ll MOD2 = 2 * (MOD - 1);

ll power(ll n, ll pow, ll MOD){
    ll res = 1;
    while(pow){
        if(pow & 1)res = (res * n) % MOD;
        n = (n * n) % MOD;
        pow >>= 1;
    }
    return res;
}

ll modInverse(ll n, ll m){
    return power(n, m-2, m);
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n;
    if(!(cin >> n))return 0;
    ll num_divisors = 1;
    ll sum_divisors = 1;
    ll cnt_mod = 1;
    vector<pair<ll,ll>> primes(n);
    for(ll i = 0; i < n; i++){
        cin >> primes[i].first >> primes[i].second;
    }
    for(ll i = 0; i < n; i++){
        ll x = primes[i].first;
        ll k = primes[i].second;

        num_divisors = (num_divisors * (k + 1)) % MOD;

        ll num = (power(x, k + 1, MOD) - 1 + MOD) % MOD;
        ll den = modInverse(x-1, MOD);
        ll term_sum = (num * den) % MOD;

        sum_divisors = (sum_divisors * term_sum) % MOD;

        cnt_mod = cnt_mod * (k+1) % MOD2;
    }
    ll prod_divisors = 1;
    for (ll i = 0; i < n; i++) {
        ll x = primes[i].first;
        ll k = primes[i].second;
        ll exp = 0;

        if (k % 2 == 0) {
            exp = ((k / 2) % (MOD - 1)) * (cnt_mod) % (MOD - 1);
        } else {
            exp = (k % (MOD - 1)) * (cnt_mod / 2) % (MOD - 1);
        }

        prod_divisors = prod_divisors * power(x, exp, MOD) % MOD;
    }
    cout << num_divisors << " " << sum_divisors << " " << prod_divisors << "\n";
    return 0;
}