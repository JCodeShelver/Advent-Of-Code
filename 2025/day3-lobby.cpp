#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long long ll;
typedef unsigned long ull;

#define REP(i, a, b) for (auto i = a; i <= b; ++i)

// Start of bank to look at (will be looked at)
// End of bank (first past end of data)
// Digits to leave at end to not check (1st of 12 will not scan the last 11 digits)
const char* findFirstBest(const char *start, const char *end, const int digitsLeft)
{
    const char *ret = start;
    REP(i, start+1, end-1 - digitsLeft)
    {
        if (*i > *ret)
            ret = i;
    }

    return ret;
}

int main(int argc, char **argv)
{
    int d = atoi(argv[1]);
    string s;

    ull total = 0;
    while (!getline(cin, s).eof())
    {
        const char *c = s.c_str();
        REP(i, 1, d)
        {
            c = findFirstBest(c, s.c_str() + s.length(), d - i);
            fputc(*c, stdout);
            total += (*c - '0') * pow(10, d - i);
            c++;
        }
        fputc('\n', stdout);
        // const char *d1 = s.c_str();
        // REP(i, 1, s.length() - 2)
        // {
        //     if (s[i] > *d1)
        //         d1 = s.c_str()+i;
        // }

        // const char *d2 = d1+1;
        // REP(i, d2+1, s.c_str() + s.length() - 1)
        // {
        //     if (*i > *d2)
        //         d2 = i;
        // }
        // int joltage = (*d1 - '0') * 10 + (*d2 - '0');
        // printf("%lld +%d %lld\n", total, joltage, total+joltage);
        // total += joltage;
    }
    printf("%lld\n", total);

    return 0;
}
