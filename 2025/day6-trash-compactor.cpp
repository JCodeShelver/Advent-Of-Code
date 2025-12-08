#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long long ll;
typedef unsigned long long ull;

#define REP(i, a, b) for (auto i = a; i <= b; ++i)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)((x).size()))


void solvePartOne(void)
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
}

void solvePartTwo(void)
{
    vector<string> s;
    string tmp;
    while (!getline(cin, tmp).eof())
        s.push_back(tmp);

    ull total = 0;
    int col = 0;

    ull added = 0;
    ull multd = 1;
    bool add = s.back()[col] == '+';

    // Over all lines:
    while (col <= SZ(s[0]))
    {
        bool commit = true;

        string buf;
        REP(i, 0, SZ(s) - 2)
        {
            if (s[i][col] != ' ' && s[i][col] != '\0')
            {
                buf.push_back(s[i][col]);
                commit = false;
            }
        }

        if (commit)
        {
            printf("Total: %llu %c +%llu *%llu -> %llu\n", total, "*+"[add], added, multd, total + (add ? added : multd));
            total += (add) ? added : multd;
            added = 0;
            multd = 1;
            add = s.back()[col+1] == '+';
        }
        else
        {
            ull p;
            from_chars(buf.c_str(), buf.c_str() + SZ(buf), p);
            added += p;
            multd *= p;
        }

        col++;
    }

    printf("%llu\n", total);
}

int main(void)
{
    solvePartTwo();

    return 0;
}
