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
    string s;
    getline(cin, s);
    vector<ull> problemAdd;
    vector<ull> problemMult;

    ull p;
    from_chars_result convRes = std::from_chars(s.c_str(), s.c_str() + SZ(s), p);
    problemAdd.emplace_back(p);
    problemMult.emplace_back(p);

    while (convRes.ptr != s.c_str()+SZ(s))
    {
        while (*convRes.ptr == ' ')
            convRes.ptr++;
        convRes = from_chars(convRes.ptr, s.c_str() + SZ(s), p);
        problemAdd.emplace_back(p);
        problemMult.emplace_back(p);
    }

    while (!getline(cin, s).eof())
    {
        printf("Processing: %s\n", s.c_str());

        if (s[0] == '+' || s[0] == '*')
            break;

        convRes.ptr = s.c_str();

        REP(i, 0, SZ(problemAdd) - 1)
        {
            while (*convRes.ptr == ' ')
                convRes.ptr++;

            convRes = from_chars(convRes.ptr, s.c_str() + SZ(s), p);
            printf("%llu - pA:%llu, pM:%llu\n", p, problemAdd[i], problemMult[i]);
            problemAdd[i] += p;
            problemMult[i] *= p;

            printf("%llu - pA:%llu, pM:%llu\n", p, problemAdd[i], problemMult[i]);
        }
    }

    int i = 0;
    auto it = s.begin();
    ull total = 0ull;
    while (i < SZ(problemAdd))
    {
        while (*it == ' ')
            it++;
        total += (*it == '*') ? problemMult[i] : problemAdd[i];
        it++;
        i++;
    }

    printf("%llu\n", total);

    return 0;
}
