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

constexpr int hashMe(const char *name)
{
    const int hash = name[0] | (name[1] << 8) | (name[2] << 16);
    return hash;
}

void printMe(const int hash)
{
    fputc(hash & 0xFF, stdout);
    fputc((hash>>8) & 0xFF, stdout);
    fputc((hash>>16) & 0xFF, stdout);
}

int main(void)
{
    constexpr int outHash = hashMe("out");
    constexpr int youHash = hashMe("you");
    unordered_map<int, vector<int>> outputs;
    unordered_map<int, vector<int>> inputs;
    inputs[outHash] = {};
    outputs[youHash] = {};

    while (!feof(stdin))
    {
        char dev[3];
        REP(i, 0, 2)
            dev[i] = (char)fgetc(stdin);

        // Discard : in input.
        fgetc(stdin);

        const int device = hashMe(dev);
        while (fgetc(stdin) != '\n' && !feof(stdin))
        {
            REP(i,0,2)
                dev[i] = (char)fgetc(stdin);

            int outp = hashMe(dev);
            outputs[device].emplace_back(outp);
            inputs[outp].emplace_back(device);
        }
    }

    // for (const auto &[v, ns] : outputs)
    // {
    //     printMe(v);
    //     fputc(':', stdout);
    //     for (const auto &n : ns)
    //     {
    //         fputc(' ', stdout);
    //         printMe(n);
    //     }
    //     fputc('\n', stdout);
    // }


    queue<int> bfs;

    bfs.push(youHash);

    ull total = 0;
    while (!bfs.empty())
    {
        int v = bfs.front();
        bfs.pop();
        for (auto &&n : outputs[v])
        {
            if (n == outHash)
                total++;
            else
                bfs.push(n);
        }
    }

    printf("%llu\n", total);

    return 0;
}
