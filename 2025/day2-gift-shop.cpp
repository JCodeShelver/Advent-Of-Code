#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long long ll;
typedef unsigned long long ull;

#define REP(i, a, b) for (auto i = a; i <= b; ++i)


ull processRange(ull s, ull t)
{
    char buf[21];
    ull ret = 0ull;
    REP(i, s, t)
    {
        auto [ptr, ec] = to_chars(buf, buf + 21, i);
        const int len = ptr - buf;
        // Odd length, do not consider.
        // if (len & 1)
        //     continue;

        // if (!strncmp(buf, buf+(len/2), len/2))
        if (regex_match(buf, ptr, basic_regex("^(\\d+?)\\1+$")))
        {
            // write(STDOUT_FILENO, buf, ptr-buf);
            // fputc('\n', stdout);
            ret += i;
        }
    }
    return ret;
}

int main(void)
{
    ull s, t, total{0};
    while (scanf("%llu-%llu,", &s, &t) != EOF)
        total+=processRange(s,t);
    printf("%llu\n", total);
    return 0;
}

// Set of all strings {w.w}
// 11 22 33 44 55 66 77 88 99 multiple of 11 * [1..9]
// none of length 3
// [10..99]*100 + [10..99] = [10..99] * 101
// 1010 1111 1212 1313 1414 1515 1616 1717 1818 1919
// 2020 2121... 3030...4040...9090 9191 9292 9393 9494 9595 9696 9797 9898 9999

// Guess for length 6: [100..999] * 10^3+1 or [100..999] * 1001
// 100100 101101....999999

// [ 10^n, 10^(n+1)-1 ] * 10^(n+1)+1
// [ 10^(2n+1)+10^n, 10^(2n+2)-1 ]
// n=0: [ 11, 99]
// n=1: [ 1010, 9999]
