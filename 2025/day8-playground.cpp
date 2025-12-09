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

struct UnionFindSet
{
    vi repr;
    int setCnt;

    UnionFindSet(int sz) : repr(sz, -1), setCnt(sz) {}

    bool merge(int x, int y)
    {
        x = find(x);
        y = find(y);
        if (x == y)
            return 0;

        setCnt--;

        // Ensure x is the larger set.
        if (-repr[x] < -repr[y])
            swap(x, y);

        // Update size.
        repr[x] += repr[y];
        // Merge smaller into larger.
        repr[y] = x;
        return 1;
    }

    int find(int x)
    {
        if (repr[x] < 0)
            return x;
        return repr[x] = find(repr[x]);
    }

    int size(int x)
    {
        return -repr[find(x)];
    }

    bool together(int x, int y)
    {
        return find(x)==find(y);
    }
    
    ull prod3()
    {
        int k1{0}, k2{0}, k3{0};
        REP(i, 0, SZ(repr) - 1)
        {
            if (repr[i] < 0)
            {
                if (-repr[i] > k1)
                    k3=k2,k2=k1,k1 = -repr[i];
                else if (-repr[i] > k2)
                    k3 = k2, k2 = -repr[i];
                else if (-repr[i] > k3)
                    k3 = -repr[i];
            }
        }

        return (ull)k1 * (ull)k2 * k3;
    }
};

// Supply number of connections to make. Sample input uses 10 connections on 20 pairs,
// and 1000 connections on 1000 pairs for real input.
// For part 2, use conns=-1
int main(int argc, char **argv)
{
    int conns = atoi(argv[1]);

    vector<array<int,3>> boxes;

    using pqType = tuple<ld, int, int>;
    auto comp = [](pqType lhs, pqType rhs) { return get<0>(lhs) > get<0>(rhs); };
    
    priority_queue<pqType, vector<pqType>, decltype(comp)> pq(comp);
    while (!feof(stdin))
    {
        int x, y, z;
        scanf("%d,%d,%d\n", &x, &y, &z);
        REP(i,0,SZ(boxes)-1)
        {
            ld d = hypot((ld)x - boxes[i][0], (ld)y - boxes[i][1], (ld)z - boxes[i][2]);
            pq.emplace(d, i, SZ(boxes));
        }
        boxes.push_back({x,y,z});
    }

    UnionFindSet uf(SZ(boxes));
    
    if (conns > 0)
    {
        REP(i, 1, conns)
        {
            auto closest = pq.top();
            pq.pop();
            uf.merge(get<1>(closest), get<2>(closest));
        }
    }
    else
    {
        int lastX1, lastX2;
        while (uf.setCnt > 1)
        {
            auto closest = pq.top();
            pq.pop();
            uf.merge(get<1>(closest), get<2>(closest));
            lastX1 = boxes[get<1>(closest)][0];
            lastX2 = boxes[get<2>(closest)][0];
        }
        printf("Mult: %llu\n", (ull)lastX1 * lastX2);
    }

    printf("Circuits: %d\n", uf.setCnt);

    printf("%llu\n", uf.prod3());
    return 0;
}
