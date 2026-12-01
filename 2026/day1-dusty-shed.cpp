#include <bits/stdc++.h>
using namespace std;

typedef vector<uint16_t> vi;
typedef pair<int,int> ii;
typedef long double ld;
typedef unsigned long long ull;
typedef long long ll;

#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end
#define rep(i, a, b) for (auto i = a; i < b; ++i)
#define trav(it, v) for (auto it : v)

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    // Part 1: get 3 most common IDs, multiply them together.
    // Part 2:  "    least                                  "
    unordered_map<uint16_t, uint16_t> counts;

    uint16_t temp;
    uint16_t maxOccurredTimes{0};
    while (cin >> temp)
    {
        counts[temp] = 1 + counts[temp];
        maxOccurredTimes = max(maxOccurredTimes, counts[temp]);
    }

    vector<vi> freqBuckets(maxOccurredTimes);
    trav(const &it, counts)
        freqBuckets[it.second - 1].push_back(it.first);

    uint32_t prod = 1;
    uint8_t breakout = 0;
    // for (int i = sz(freqBuckets) - 1; i > 0; --i)
    //     trav(n, freqBuckets[i]){
    //         breakout++;
    //         prod *= n;
    //         if (breakout == 3){cout<<prod<<"\n";return 0;}
    //     }
    rep(i, 0, sz(freqBuckets))
        trav(n, freqBuckets[i]){
            breakout++;
            prod *= n;
            if (breakout == 3){cout<<prod<<"\n";return 0;}
        }

    return 0;
}
