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

        cout << ((string_view)goal.to_string('.', '#')).substr(10-len) << ' ' << len << "   buttons: ";

        vector<bitset<10>> buttons(13);
        cout.flush();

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
    }

    return 0;
}
