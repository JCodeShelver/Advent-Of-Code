#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long long ll;
typedef unsigned long ul;

#define REP(i, a, b) for (auto i = a; i <= b; ++i)

int main(void)
{
    int dial = 50;
    int move;
    int dir;
    int passwd = 0;
    while ((dir = fgetc(stdin)) != EOF && dir != '\n')
    {
        scanf("%d\n", &move);
        printf("dir: %c move: %d\n", dir, move);
        int toZeroStart = 100 - dial;   // 100 99 98 ... 1
        if (dir == 'L')
        {
            toZeroStart = (dial ? dial : 100); // 100 1 2 ... 99
        }

        // move not enough to get to another 0. (move 98 left is -98, need -99 say)
        if (move < toZeroStart)
        {
            dial = (dial + (dir == 'L' ? -move : move)) % 100;
            if (dial < 0)
                dial += 100;
        }
        // Gets to 0.
        else
        {
            dial = 0;
            move -= toZeroStart;

            // Add how many times we get to zero.
            passwd += move / 100 + 1;
            move %= 100;

            dial = (dial + (dir == 'L' ? -move : move)) % 100;
            if (dial < 0)
                dial += 100;
            if (move && !dial)
                passwd++;
        }

    }
    cout << passwd << '\n';
    return 0;
}
