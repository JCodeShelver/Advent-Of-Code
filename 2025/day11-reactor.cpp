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

constexpr uint hashMe(const char *name)
{
    const uint hash = name[0] | (name[1] << 8) | (name[2] << 16);
    return hash;
}

void printMe(const int hash)
{
    fputc(hash & 0xFF, stdout);
    fputc((hash>>8) & 0xFF, stdout);
    fputc((hash>>16) & 0xFF, stdout);
}

void populatePostState(const char *stateName, int stateHash, unordered_set<int> &postSet, SimpleQueue &toAdd)
{
    fputs("Post ", stdout);
    fputs(stateName, stdout);
    fputc(':', stdout);

    toAdd.push(stateHash);
    // postSet.insert(stateHash);
    // fputc(' ', stdout);
    // printMe(stateHash);
    while (!toAdd.empty())
    {
        auto p = toAdd.pop();
        
        for (auto &&o : outputs[p])
        {
            if (!postSet.contains(o))
            {
                toAdd.push(o);
                postSet.insert(o);
                fputc(' ', stdout);
                printMe(o);
            }
        }
    }
    fputc('\n', stdout);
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

void solvePartTwo(void)
{
    constexpr int inHash = hashMe("svr");
    constexpr int dacHash = hashMe("dac");
    constexpr int fftHash = hashMe("fft");
    constexpr int outHash = hashMe("out");

    SimpleQueue bfs;
    auto it = inDeg.cbegin(), ite = inDeg.cend();
    while (it != ite)
    {
        if (!it->second)
            bfs.push(it->first);
        it++;
    }

    SimpleQueue toAdd;
    unordered_set<int> postDac;
    unordered_set<int> postFft;
    populatePostState("DAC", dacHash, postDac, toAdd);
    populatePostState("FFT", fftHash, postFft, toAdd);

    unordered_map<int, ull> paths;
    paths[inHash] = 1;

    while (!bfs.empty())
    {
        int f = bfs.pop();
        int v = f & 0xFFFFFF;
        bool dacFlag = f & 0x1000000;
        bool fftFlag = f & 0x2000000;
        // bool dacFlag = postDac.contains(v);
        // bool fftFlag = postFft.contains(v);

        printMe(v);
        printf(": paths %llu, d:%d, f:%d\n", paths[v], dacFlag, fftFlag);
        for (auto &&n : outputs[v])
        {
            printf(" -> ");
            printMe(n);
            printf(": inDeg %llu, cpaths %llu->", inDeg[n], paths[n]);
            
            if (n == outHash)
            {
                // if (dacFlag && fftFlag)
                    paths[n] += paths[v];
            }
            else
            {
                // Flag is set once visited,
                if (n==dacHash || postDac.contains(v))
                    dacFlag = 1;
                if (n == fftHash || postFft.contains(v))
                    fftFlag = 1;

                // Don't add to post-dac/fft state if not currently on hash.
                // Avoid adding path count to a post d/f device if we are not in a post d/f device
                if (!((!dacFlag && postDac.contains(n)) || (!fftFlag && postFft.contains(n))))
                // if (!((postDac.contains(n) && v != dacHash) || (postFft.contains(n) && v != fftHash)))
                    paths[n] += paths[v];

                // Subtract from indegree of neighbor, and add it to search if it has no more incoming edges.
                if (!--inDeg[n])
                    bfs.push((dacFlag<<24)|(fftFlag<<25)|n);
            }

            printf("%llu, dac:%d, fft:%d\n", paths[n], dacFlag, fftFlag);
        }
    }

    printf("%llu\n", paths[outHash]);
}

int main(void)
{
    while (true)
    {
        char dev[3];
        REP(i, 0, 2)
            dev[i] = (char)fgetc(stdin);

        // Discard : in input.
        fgetc(stdin);

        if (feof(stdin))
            break;

        const uint device = hashMe(dev);
        if (!inDeg.contains(device))
            inDeg[device] = 0;

        while (fgetc(stdin) != '\n')
        {
            REP(i,0,2)
                dev[i] = (char)fgetc(stdin);

            uint outp = hashMe(dev);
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

    // solvePartOne();
    solvePartTwo();

    return 0;
}
