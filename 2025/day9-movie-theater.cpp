#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;

#define REP(i, a, b) for (auto i = a; i <= b; ++i)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)((x).size()))

// Supply number of connections to make. Sample input uses 10 connections on 20 pairs,
// and 1000 connections on 1000 pairs for real input.
// For part 2, use conns=-1
int main(void)
{
    vector<pii> tiles;
    unordered_map<int, array<int, 2>> westEastBounds;
    unordered_map<int, array<int, 2>> northSouthBounds;

    ull bestRect{0};
    while (!feof(stdin))
    {
        int x, y;
        scanf("%d,%d\n", &x, &y);
        
        // // For all existing tiles, do we make a new best rect?
        // REP(i, 0, SZ(tiles)-1)
        // {
        //     ull w = abs(tiles[i].first - x+1);
        //     ull h = abs(tiles[i].second - y+1);
        //     if (w * h > bestRect)
        //     {
        //         bestRect = w * h;
        //         printf("Best is %d,%d-%d,%d\n", tiles[i].first, tiles[i].second, x, y);
        //     }
        // }
        if (!westEastBounds.contains(y))
            westEastBounds[y] = {}
        tiles.emplace_back(x, y);
    }
    printf("%llu\n", bestRect);
    
    // Need to ensure all tiles in rectangle that aren't corners are red or green.
    // R           1
    // R G R G R   2 . . . 3
    // R G G G G   6 . . . .
    // R G G G R   5 . . . 4
    
    // Given segment endpoints. Interior is allowed. Opposite corners must be on boundary.
    // 
    // 
    // G
    // R G G G
    
    // Record which directions are okay for each point. Make sure to update last point added too when adding new one.
    // 3,2  3,10   Update for 3,2 that it can go dir[2], and for 3,10 that it can go dir[0].
    
    // Then, when making rectangles, only
    // consider those that travel in only okay directions (0, 1, 2, 3, 01, 03, 12, 23).
    // Guaranteed that (0 || 1 || 2 || 3)
    // 1d searches: if (dir) then search for farthest with =x,<y / >x,=y / =x,>y / <x,=y.
    //      Use hashmap to contain highest and lowest or westest and eastest points for a given x/y.
    //      1,3  5,3   ->  for Y-coord 3, westest is 1, eastest is 5.
    //      unordered_map<ycoord, array<int,2>> ycoord -> westest,eastest
    //      unordered_map<xcoord, array<int,2>> xcoord -> highest, lowest (in terms of y, would be lesser y's, higher y's)
    // 2d searches: hmmmm
    //     need to consider that interior allows going in directions not directly connected.
    //     Imagine we had it such that the interior is recorded so that dir[] will mark true if we can
    //      travel a direction via greens only or red, regardless (figure out how later).
    //     Then, when making rectangles, check that two adj. dirs are okay, find all points 
    
    // For each direction, store how far in that direction we can go.
    return 0;
}
