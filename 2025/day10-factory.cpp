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
// Most number of lights in input is 10, and most number of buttons is 13.

int main(void)
{
    ull total{0};
    string s;
    while (!getline(cin, s).eof())
    {
        // Load in lights to goal var.
        int len = s.find_first_of(']') - 1;
        // String constructor will set lowest bits to string characters but
        // will mean bit 0 (lowest bit) is the last character in the substring.
        // So all references in buttons need to be turned into LIGHT_NUM-1-REF, or
        // len-ref
        bitset<10> goal(s, 1, len, '.', '#');

        int G = (int)goal.to_ulong();

        cout << ((string_view)goal.to_string('.', '#')).substr(10-len) << ' ' << len << "   buttons: ";

        vector<bitset<10>> buttons(13);
        vi B;

        size_t p = len;
        int b = 0;
        // While buttons remain:
        while ((p = s.find_first_of('(', p + 1)) != string::npos)
        {
            // Since max num of lights is 10, numbers will be 0-9, so can just parse character. 
            // Inc p to num, then process char, then inc p to comma thing to be skipped again.
            while (s[++p] != ' ')
                buttons[b].set(len - 1 - ((int)s[p] - '0')), ++p;

            cout << b << ": " << ((string_view)buttons[b].to_string('.', '#')).substr(10-len) << ' ';
            B.emplace_back((int)buttons[b].to_ulong());
            b++;
        }

        cout << "   joltages: ";
        // s[p] == ' ', so just before joltages.
        while (s[++p] != '{')
            ;

        // s[p] is '{'

        // These numbers can and often are 2+ digits, parse using from_chars.
        vi joltages(len);
        const char *ptr = s.data() + p;
        REP(i, 1, len)
        {
            // Assign joltages to each light, since each light is at index len-1-l instead of l.
            ptr = from_chars(ptr + 1, s.c_str() + SZ(s), joltages[len - i]).ptr;
            cout << joltages[len - i] << " \n"[i == len];
        }
        
        // Minimum number of presses to get to goal state...
        // Capped at number of buttons, since pressing buttons multiple times is a no-op.
        
        // Example with 5 buttons:
        // {}, {0}, {1}, {2}, {3}, {4}, {01}, {02}, {03}, {04}, {05}
        // 00000 00001 00010 00100 01000 10000 00011
        auto minWeight = SZ(B);
        REP(comb, 0u, (1u << SZ(B)) - 1)
        {
            int state{0};
            for (int bit = 0; bit != SZ(B); ++bit)
                state ^= (comb & (1 << bit) ? B[bit] : 0);
            if (state == G && popcount(comb) < minWeight)
            {
                minWeight = popcount(comb);
            }
        }
        printf("Total %llu->%llu\n", total, total + minWeight);
        total += minWeight;
    }

    printf("%llu\n", total);

    return 0;
}
