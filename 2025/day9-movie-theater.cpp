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
    // Scan input, and per tile processed, try to form a rectangle with all other
    // tiles loaded and see if it is better.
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

    // Part 2:
    // All red tiles form a line of green tiles between them and the previous red tile,
    // ending in a loop. Interior of this region is also all green. We need largest opposite-corner-red
    // rectangle area where all other tiles are red or green.
    
    // Regex has confirmed no segments will be like R---R---R, or similiar (no 3 colinear consecutive pts).
    // (^\d+(?=,\d+$))(?:[^\n]+\n\1){2,}
    // ((?<=^[^,]+,)\d+)(?:\n[^,]+,\1){2,}
    // This regex confirms no points are duplicated: (^.+$)(?:.|\n)+\1
    
    // Need to just check that a rectangle does not go outside of interior region.
    // Since all points will eventually be connected to two segments, and assuming non-intersecting rectilinear
    // region is formed by the red-tile segments, then each tile will have an inside and outside.
    
    // So, given a horizontal segment (same y's, diff x's), either above or below this segment will be out of the
    // region. Similarly for vertical, either left or right is off limits.
    
    // Given two red tiles for a rectangle, it will have at least three red corners (if both width and length
    // greater than 1), since going any further past the red tile that isn't an opposite corner would go out of the
    // rectilinear region. SO:
    
    /*
    
    going from ampersand up right to other ampersand (best rectangle on test input from part 1), does not work as
    there is no third red corner.
    ..............
    .......#XXX&..
    .......X...X..
    ..#XXXX#...X..
    ..X........X..
    ..&XXXXXX#.X..
    .........X.X..
    .........#X#..
    ..............
    
    no third red corner (or in other words, no consecutive triples of reds that form two perpendicular sides of a
    rectangle) implies not valid rectangle.
    
    This does not cover everything, see:
    ..............
    .......&XXX#..
    .......X...X..
    ..#XXXX#...X..
    ..X........X..
    ..#XXXXXX#.X..
    .........X.X..
    .........#X&..
    ..............
    
    There is a red tile in top right that works, but it fails because of the lower left region.
    
    If proposed rectangle has red tile inside of it, then there will be some quadrant relative to it
    that is out of the rectilinear region, so it is invalid.
    */

    // Scan consecutive triple rectangles, and rule out if interior tile present. NOT ENOUGH, see:
    /*
    ..............
    .......&XXX#..
    .......X...X..
    ..&XXXX#...X..
    ..X........X..
    ..#XXXXXX#.X..
    .........X.X..
    .........#X#..
    ..............
    that rectangle has no interior red and has three red corners, but
    
    Best rect here does not have three red corners, and is made of opposite reds that are
    not ends of a triple.
    ....#XXX#..
    ....X...X..
    ....#X#.X..
    ......X.X..
    ......X.#X#
    ......X...X
    ......#XXX#
    
    */
   
    // New approach, just figure out what the interior is, and per rectangle, check:
    // if segment is inside rectangle, fail,
    // that each red tile along perimeter lists appropriate directions as inside. For this:
    /*
    ....#XXX&..
    ....X...X..
    ....#X#.X..
    ......X.X..
    ......X.#X#
    ......X...X
    ......&XXX#
    
    // Directions to check for all red tiles in perimeter depend on which direction we are going.
    // So for BL-TR rectangles, find red tiles on left edge, and test the vertical segment formed by them
    // and previous tile on left edge (init to BL), ensure it can go right and up (ignore TL corner if red).
    // Scanning top edge start from TR going left: Any horizontal red segment must permit down and left (ignore TL).
    // Scanning right edge start from TR going down: any vert must permit down and left, ignore BR.
    // Scanning bottom edge from BL going right: any h-seg must permit up and right, ignore BR.
    
    The triangle below fails due to the red tile below TR corner.
    ....#XXXXX&
    ....X.....X
    ....#X#.#X#
    ......X.X..
    ......X.#X#
    ......X...X
    ......&XXX#

    The shown rectangle should be valid (perhaps not max but should be considered), but isn't, as
    TR corner's horizontal segment does not recognize down as interior (since that part isn't.)
    ....#XXXXX#
    ....X.....X
    ....#X#.&X#
    ......X.X..
    ......X.#X#
    ......X...X
    ......&XXX#
    
    the biggest rectangle is marked with &.
    Assume the lower-left corner started the search: the other corner is above and right of me, so
    I must check up and right accessibility.
    
    Are therer segments in me? NO. (unneeded check maybe?)
    
    Do the segments I am connected to recognize up and right as interior? YES
    Check other corner, do my segments recognize down and left as interior: YES
    CHeck red tiles along perimeter: first one is above me, do I recognize up and right? YES
    Nothing on top edge, it would need to recognize down and right.
    On right edge there is one, does it recognize down and left, YES.
    nothing on bottom edge, it would need to recognize up and right.
    
    ......#X&..
    ......X.X..
    ....#X#.X..
    ....X...X..
    ....X...X..
    ....#X#.X..
    ......X.X..
    ......X.#X#
    ......X...X
    ......&XXX#
    
    Go around points, count left and right turns, this tells you if it CW or CCW
    Per red tile, if it is a left(right) turn and we are CW(CCW), then 3 regions are interior, else 1 is interior.
    When flagging what quadrants are okay per tile:
        rightmost tile that is highest has down-left quadrant okay only.
        Iterate along from this tile to determine which quadrants are okay for each tile.
        
        Went down to get here: 
    
    Case: BL and TR corners:
        BL, check up and right
        TR, check down and left
        left edge red, check up and right
        top edge red, check down and left (if it sees right as interior, then cannot make it to )
    */
    
    // Put in the first tile at end of tiles list, so we can iterate over all edges of the red tiles.
    tiles.push_back(tiles[0]);
    REP(i, 2, SZ(tiles) - 1)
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
