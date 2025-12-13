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
    // unordered_map<int, array<int, 2>> westEastBounds;
    // unordered_map<int, array<int, 2>> northSouthBounds;

    map<pii, array<int, 4>> tileBounds;
    set<pii> tileSet;

    ull bestRect{0};
    while (!feof(stdin))
    {
        int x, y;
        scanf("%d,%d\n", &x, &y);

        // For all existing tiles, do we make a new best rect?
        REP(i, 0, SZ(tiles)-1)
        {
            ull w = abs(tiles[i].first - x+1);
            ull h = abs(tiles[i].second - y+1);
            if (w * h > bestRect)
            {
                bestRect = w * h;
                printf("Best is %d,%d-%d,%d\n", tiles[i].first, tiles[i].second, x, y);
            }
        }
        tiles.emplace_back(x, y);
        tileSet.emplace(x, y);
        tileBounds[{x, y}] = {y, x, y, x};
    }
    printf("%llu\n", bestRect);

    tiles.push_back(tiles[0]);
    REP(i, 1, SZ(tiles) - 1)
    {
        // Dir we went to get to this tile.
        int dir, bnd1, bnd2;

        // X's equal, either 0 or 2 (up or down). Down means this tile has greater y than prior.
        if (tiles[i-1].first == tiles[i].first)
            dir = 2 * (tiles[i - 1].second < tiles[i].second), bnd1=tiles[i].second, bnd2=tiles[i-1].second;
        // Y's must be equal, 1 is right (greater x than prior), 3 is left.
        else
            dir = 2 * (tiles[i - 1].first > tiles[i].first) + 1, bnd1=tiles[i].first, bnd2=tiles[i-1].first;

        // Last tile in this direction bound by this tile's x/y.
        tileBounds[tiles[i - 1]][dir] = bnd1;

        // This tile is bound in opposite direction by last tile's x/y.
        // opposite dir is (dir+2)%4.
        // 0 1 2 3
        // 2 3 0 1
        tileBounds[tiles[i]][(dir + 2) % 4] = bnd2;
    }
    // tiles.pop_back();

    // TODO: update bounds if red tile is next to another tile, like:
    // R1 G G G R2
    // R5 G G G G
    // R4 G G G R3
    //
    // R1 lower bound should be R4, not R5, and right bound of R5 should be R2/R3.

    // Or:
    // R6 G G G  R5
    // R1 G G R2 G
    // .  . . G  G
    // .  . . R3 R4
    // R1 and R2 right bound should be R5x/R4x, R2 up bound should be R5y/R6y.

    // Also need to account for interior filling, so like
    // R6  G   G   G   R5
    // G  (G) (G) (G)  G
    // R1  G   G   R2  G
    // .   .   .   G   G
    // .   .   .   R3  R4
    // The tiles in parentheses need to be recorded somehow (that is, the upper bounds for
    // R2 and R3 need to be updated properly by the R5-R6 segment).

    // If going left, and we have gone up(down), then update all red tiles between endpoints of
    // left segment of upper(lower) bound to be this

    // In other terms, if there is a line segment inside a prospective rectangle, it cannot happen, unless
    // there are two next to each other:
    // R1..............
    // ..............
    //    R2 G G G G G G G R5
    // .............R3


    // Try making best rect such that there is no pair of red tiles inbetween the corners.
    bestRect = 0;
    REP(i, 0, SZ(tiles)-3)
    {
        auto [x, y] = tiles[i];
        REP(j, i+1, SZ(tiles) - 2)
        {
            bool foundIntlSeg = 0;
            bool foundThirdCorner = 1;

            // Bounds of proposed rectangle:
            int left = min(x, tiles[j].first);
            int right = max(x, tiles[j].first);
            int up = min(y, tiles[j].second);
            int down = max(y, tiles[j].second);

            for (int a = 1; a < SZ(tiles); ++a)
            {
                if (a == i+1 || a == j+1)
                    continue;

                // Just check if something is inside the rectangle?
                if (left < tiles[a-1].first && tiles[a-1].first < right && up < tiles[a-1].second && tiles[a-1].second < down
                    // && !((tiles[a].first == x && tiles[a].second == tiles[j].second) ||
                    //   (tiles[a].first == tiles[j].first && tiles[a].second == y))
                    )
                {
                    foundIntlSeg = 1;
                    printf("Skipping %d,%d-%d,%d because of internal point %d,%d\n", x, y, tiles[j].first, tiles[j].second, tiles[a].first, tiles[a].second);
                    break;
                }
                
                
                // // Try checking that there is one that is a third corner?
                // if (tiles[a-1].first == x && tiles[a-1].second == tiles[j].second)
                // {
                //     printf("Found corner for %d,%d-%d,%d at %d,%d\n", x, y, tiles[j].first, tiles[j].second, x, tiles[j].second);
                //     foundThirdCorner = 1;
                // }
                // else if (tiles[a-1].first == tiles[j].first && tiles[a-1].second == y)
                // {
                //     printf("Found corner for %d,%d-%d,%d at %d,%d\n", x, y, tiles[j].first, tiles[j].second, tiles[j].first, y);
                //     foundThirdCorner = 1;
                // }

                if (a == i || a == j)
                    continue;

                // Same x coords, check if x is in rectangle x bounds,
                // and y of segment is in rectangle y bounds.
                if (tiles[a].first == tiles[a-1].first && left <= tiles[a].first && tiles[a].first <= right &&
                    !(left == tiles[a].first && right == tiles[a].first) &&
                    ((up < tiles[a].second && tiles[a].second < down) || (up < tiles[a-1].second && tiles[a-1].second < down)))
                {
                    foundIntlSeg = 1;
                    printf("Skipping %d,%d-%d,%d because of %d,%d and %d,%d\n", x, y, tiles[j].first, tiles[j].second, tiles[a].first, tiles[a].second, tiles[a - 1].first, tiles[a - 1].second);
                    break;
                }
                // Same y coords, check if y is in rectangle y bounds,
                // and x of segment is in rectangle x bounds.
                else if (tiles[a].second == tiles[a-1].second && up <= tiles[a].second && tiles[a].second <= down &&
                    !(up == tiles[a].second && down == tiles[a].second) &&
                    ((left < tiles[a].first && tiles[a].first < right) || (left < tiles[a-1].first && tiles[a-1].first < right)))
                {
                    foundIntlSeg = 1;
                    printf("Skipping %d,%d-%d,%d because of %d,%d and %d,%d\n", x, y, tiles[j].first, tiles[j].second, tiles[a].first, tiles[a].second, tiles[a - 1].first, tiles[a - 1].second);
                    break;
                }

                // Below are checks to make sure not that we can reach the other corner enough
                // (original intended use of tileBounds that I never implemented code to work for
                // edge cases of ), but to make sure we can move *at all* in that direction. It still fails.

                // Horizontal proposed rectangle corners cannot go towards each other:
                if ((x < tiles[j].first && (tileBounds[tiles[i]][1] == x || tileBounds[tiles[j]][3]==tiles[j].first)) ||
                    (tiles[j].first < x && (tileBounds[tiles[i]][3] == x || tileBounds[tiles[j]][1]==tiles[j].first)))
                {
                    foundIntlSeg = 1;
                    printf("Skipping %d,%d-%d,%d because corners cannot horizontally reach\n", x, y, tiles[j].first, tiles[j].second);
                    break;
                }
                else if ((y < tiles[j].second && (tileBounds[tiles[i]][2] == y || tileBounds[tiles[j]][0]==tiles[j].second)) ||
                    (tiles[j].second < y && (tileBounds[tiles[i]][0] == y || tileBounds[tiles[j]][2]==tiles[j].second)))
                {
                    foundIntlSeg = 1;
                    printf("Skipping %d,%d-%d,%d because corners cannot vertically reach\n", x, y, tiles[j].first, tiles[j].second);
                    break;
                }
            }
            if (foundIntlSeg || !foundThirdCorner)
                continue;

            ull w = abs(tiles[j].first - x)+1;
            ull h = abs(tiles[j].second - y)+1;
            printf("w h candidate is %llu x %llu\n", w, h);
            if (w * h > bestRect)
            {
                bestRect = w * h;
                printf("Best is %d,%d-%d,%d\n", tiles[j].first, tiles[j].second, x, y);
            }
        }
    }
    printf("%llu\n", bestRect);
    return 0;
}
