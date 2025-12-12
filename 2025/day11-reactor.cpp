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

struct SimpleQueue
{
    struct qNode
    {
        qNode *next;
        int val;

        qNode(int v) : next(nullptr), val(v) {}
    } *head{nullptr}, *tail{nullptr};

    size_t sz{0};

    void push(int v)
    {
        qNode *n = new qNode(v);
        if (!sz)
            head = tail = n;
        else
            tail->next = n, tail = n;
        sz++;
    }

    int pop()
    {
        if (!sz)
            return -1;
        sz--;
        qNode *temp = head;
        int removed = temp->val;
        head = head->next;

        if (head == nullptr)
            tail = nullptr;
        delete temp;
        return removed;
    }
    
    int empty()
    {
        return sz == 0;
    }
};

unordered_map<int, vi> outputs;
unordered_map<int, ull> inDeg;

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

void solvePartOne(void)
{
    constexpr int inHash = hashMe("you");
    constexpr int outHash = hashMe("out");

    SimpleQueue bfs;
    auto it = inDeg.cbegin(), ite = inDeg.cend();
    while (it != ite)
    {
        if (!it->second)
            bfs.push(it->first);
        it++;
    }

    unordered_map<int, ull> paths;
    paths[inHash] = 1;

    while (!bfs.empty())
    {
        int v = bfs.pop();
        for (auto &&n : outputs[v])
        {
            paths[n] += paths[v];
            if (--inDeg[n] == 0)
                bfs.push(n);
        }
    }

    printf("%llu\n", paths[outHash]);
}

// void solvePartTwo(const int outHash)
// {
//     constexpr int svrHash = hashMe("svr");
//     constexpr int dacHash = hashMe("dac");
//     constexpr int fftHash = hashMe("fft");

//     unordered_set<int> postFft;
//     unordered_set<int> postDac;

//     for (auto &&o : outputs[fftHash])
//         postFft.insert(o);
//     for (auto &&o : outputs[dacHash])
//         postDac.insert(o);

//     // queue<int> bfs;
//     SimpleQueue bfs;
//     bfs.push(svrHash);

//     ull total = 0;
//     while (!bfs.empty())
//     {
//         int f = bfs.pop();
//         int v = f & 0xFFFFFF;
//         for (auto &&n : outputs[v])
//         {
//             bool dacFlag = f & 0x1000000;
//             bool fftFlag = f & 0x2000000;

//             if (n == outHash)
//             {
//                 if (dacFlag && fftFlag)
//                     total++;
//             }
//             else
//             {
//                 if (n == dacHash)
//                 {
//                     dacFlag = true;
//                 }
//                 else if (n == fftHash)
//                 {
//                     fftFlag = true;
//                 }

//                 if ((!fftFlag && postFft.contains(n)) || (!dacFlag && postDac.contains(n)))
//                 {
//                     ;
//                 }
//                 else
//                 {
//                     int hashedN = (((int)dacFlag) << 24) | (((int)fftFlag) << 25) | n;

//                     // for (int i = 31; i >= 0; --i)
//                     // {
//                     //     fputc((hashedN & (1<<i)) ? '1' : '0', stdout);
//                     //     if (i == 24 || i == 16 || i == 8)
//                     //         fputc(' ', stdout);
//                     // }
//                     // fputc('\n', stdout);

//                     // 0..7 is dev[0], 8..15 is dev[1], 16..23 is dev[2]
//                     bfs.push(hashedN);
//                 }
//             }
//         }
//     }

//     printf("%llu\n", total);
// }

int main(void)
{
    while (!feof(stdin))
    {
        char dev[3];
        REP(i, 0, 2)
            dev[i] = (char)fgetc(stdin);
            
        // Discard : in input.
        fgetc(stdin);

        const int device = hashMe(dev);
        if (!inDeg.contains(device))
            inDeg[device] = 0;

        while (fgetc(stdin) != '\n' && !feof(stdin))
        {
            REP(i,0,2)
                dev[i] = (char)fgetc(stdin);

            int outp = hashMe(dev);
            outputs[device].emplace_back(outp);
            inDeg[outp]++;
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

    constexpr int outHash = hashMe("out");
    solvePartOne();
    // solvePartTwo(outHash);

    return 0;
}
