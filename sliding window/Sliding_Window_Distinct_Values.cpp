#include<iostream>
#include<vector>
#include<map>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, w;
    if(!(cin >> n >> w))return 0;
    map<int,int> mp;
    vector<int> arr(n);
    for(int i = 0;i < n; i++){
        cin>>arr[i];
    }
    int low = 0, high = 0;
    while(high < n){
        while(high - low >= w && !mp.empty()){
            mp[arr[low]]--;
            if(mp[arr[low]] == 0){
                mp.erase(arr[low]);
            }
            low++;
        }
        mp[arr[high++]]++;
        if(high > w -1){
            cout<<mp.size()<<" ";
        }
    }
    return 0;
}