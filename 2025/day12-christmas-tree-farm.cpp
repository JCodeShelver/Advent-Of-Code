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


// Problem statement:
// Given a M x N region, determine if a given number of some
// shapes can be non-verlappingly arranged or not.
// Think 0-1 or unbounded knapsack logic?
// Try 

/*
Given:
. . . .
. . . .
. . . .
. . . .

and the shape
* # #
. . #
# # #

* . #
# . #
# # #

* # #
# . .
# # #

* # #
. . #
# # #

the following numbers indicate how many of orientations of the shape can
be placed in that spot on the *.

4 4 0 0
4 4 0 0
0 0 0 0
0 0 0 0
*/

using region = vector<vector<bool>>;
using shape = bitset<9>;

int main(void)
{
    array<shape, 6> shapes;
    
    REP(i, 0, 5)
    {
        // #:\n
        while (fgetc(stdin) != '\n');
        
        int c, j{0};
        
        REP(_,1,3)
        {
            while ((c=fgetc(stdin))!='\n')
                shapes[i][j++] = c == '#';
        }

        // Discard excess newline.
        fgetc(stdin);
    }

    uint m, n, amt[6];
    string s;
    ull total{0};
    while (!getline(cin, s).eof())
    {
        printf("Processing: %s\n", s.c_str());
        sscanf(s.c_str(), "%ux%u: %u %u %u %u %u %u", &m, &n, amt, amt+1, amt+2, amt+3, amt+4, amt+5);
        
        // First check, make sure region can fit enough units for all requested presents.
        ull totalUnits{0};
        REP(i,0,5)
            totalUnits += amt[i] * shapes[i].count();

        printf(" -> Space: %llu, Min Units: %llu\n", (ull)(m * n), totalUnits);
        if ((uint)(m * n) < totalUnits)
        {
            puts(" -> Rejected because too small.");
            printf(" -> %llu->%llu\n", total, total);
            continue;
        }
        
        // Check if large enough to fit each one in 3x3 space.
        uint sCnt{0};
        REP(i,0,5)
            sCnt += amt[i];
        printf(" -> Spaced Shapes Count: %d, Req Shapes: %d\n", (m / 3 * n / 3), sCnt);
        if (m/3 * n/3 >= sCnt)
        {
            puts(" -> Accepted because guaranteed large enough.");
            printf(" -> %llu->%llu\n", total, total + 1);
            total++;
            continue;
        }
        
        // Actual logic for search:
        //...
        puts("Simple Method failed.");
        exit(EXIT_SUCCESS);
    }
    printf("%llu\n", total);
    return 0;
}
