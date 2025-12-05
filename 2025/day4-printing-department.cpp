#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long long ll;
typedef unsigned long long ull;

#define REP(i, a, b) for (auto i = a; i <= b; ++i)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)((x)).size())

int main(void)
{
    vector<bitset<256>> layout;
    string line;
    int cols = -1;

    while (!getline(cin, line).eof())
    {
        layout.emplace_back(line, 0, std::string::npos, '.', '@');

        // auto temp = layout.back().to_string();
        // REP(i, 0, SZ(line)-1)
            // fputc(temp[SZ(temp)-SZ(line)+i], stdout);
        // fputc('\n', stdout);

        cols = SZ(line);
    }

    // printf("- %d -\n", cols);
    int rolls = 0;

    bool flag = true;
    while (flag)
    {
        flag = false;
        REP(row, 0, SZ(layout) - 1)
        {
            REP(col, 0, cols-1)
            {
                constexpr int deltaR[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
                constexpr int deltaC[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
                if (layout[row][col])
                {
                    int n = 0;
                    REP(_, 0, 7)
                    {
                        const int dR = row + deltaR[_];
                        const int dC = col + deltaC[_];
                        if (dR < 0 || dC < 0 || dR >= SZ(layout) || dC >= cols)
                            continue;
                        if (layout[dR][dC])
                            n++;
                    }
                    if (n < 4)
                    {
                        rolls++;
                        flag = true;
                        layout[row][col] = 0;
                        // fputc('X', stdout);
                    }
                    // else
                    //     fputc('@', stdout);
                }
                // else
                //     fputc('.', stdout);
            }
            // fputc('\n', stdout);
        }
    }
    printf("%d\n", rolls);
    return 0;
}
