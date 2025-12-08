#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long long ll;
typedef unsigned long long ull;

#define REP(i, a, b) for (auto i = a; i <= b; ++i)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)((x).size()))


int main(void)
{
    vector<string> s;
    string tmp;
    while (!getline(cin, tmp).eof())
        s.push_back(tmp);

    ull total{0}, total2{0};
    bitset<256> beams;
    array<ull, 256> beams2{0};

    auto src = s[0].find_first_not_of('.');
    beams.set(src);
    beams2[src] = 1;

    REP(i, 1, SZ(s)-1)
    {
        ssize_t p = -1;
        while ((size_t)(p = s[i].find_first_of('^', p + 1)) != string::npos)
        {
            if (beams[p])
            {
                if (p >= 1)
                {
                    beams[p - 1] = 1;
                    beams2[p - 1] += beams2[p];
                }
                if (p+1 < SZ(s.back()))
                {
                    beams[p + 1] = 1;
                    beams2[p + 1] += beams2[p];
                }
                beams[p] = 0;
                beams2[p] = 0;
                
                total++;
            }
        }
        
        // REP(j, 0, SZ(s.back())-1)
        //     printf("%4llu%c", beams2[j], " \n"[j == SZ(s.back()) - 1]);
    }

    REP(i, 0, SZ(s.back())-1)
        total2 += beams2[i];
    printf("%llu\n", total2);

    total2 = accumulate(ALL(beams2), 0ull);

    printf("%llu %llu\n", total, total2);
    return 0;
}
