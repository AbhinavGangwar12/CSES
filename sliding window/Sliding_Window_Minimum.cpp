#include<iostream>
#include<deque>
#include<utility>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, w;
    long long x, a, b, c;
    if(!(cin >> n >> w >> x >> a >> b >> c))return 0;
    deque<pair<long long, int>> q;

    long long curr = x;
    long long ans = 0;
    for(int i = 0 ; i < n; i++){
        if(i > 0){
            curr = (curr * a + b) % c;
        }
        while(!q.empty() && q.front().second <= i - w){
            q.pop_front();
        }
        while(!q.empty() && q.back().first >= curr){
            q.pop_back();
        }
        q.emplace_back(curr, i);
        if( i >= w -1 ){
            ans ^= q.front().first;
        }
    }
    cout<<ans<<endl;
    return 0;
}