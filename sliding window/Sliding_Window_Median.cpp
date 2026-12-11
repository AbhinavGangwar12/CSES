#include<iostream>
#include<vector>
#include<set>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, w;
    if(!(cin >> n >> w))return 0;
    vector<int> arr(n);
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }
    multiset<int> low, high;
    auto balance = [&](){
        while(low.size() > high.size() + 1){
            high.insert(*low.rbegin());
            low.erase(prev(low.end()));
        }
        while(low.size() < high.size()){
            low.insert(*high.begin());
            high.erase(high.begin());
        }
    };
    auto insert = [&](int val){
        if(low.empty() || val <= *low.rbegin()){
            low.insert(val);
        }
        else{
            high.insert(val);
        }
        balance();
    };
    auto erase = [&](int val) {
        auto it_high = high.find(val);
        if (it_high != high.end()) {
            high.erase(it_high);
        } else {
            low.erase(low.find(val));
        }
        balance();
    };
    for(int i = 0; i < w; i++){
        insert(arr[i]);
    }
    cout<<*low.rbegin()<<" ";
    for(int i = w; i < n; i++){
        insert(arr[i]);
        erase(arr[i - w]);
        cout<<*low.rbegin()<<" ";
    }
    return 0;
}