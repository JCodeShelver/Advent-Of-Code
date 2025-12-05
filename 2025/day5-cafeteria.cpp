#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef long long ll;
typedef unsigned long long ull;

#define REP(i, a, b) for (auto i = a; i <= b; ++i)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)((x).size()))

// Lazy Dynamic Segment tree used for range-minimum query,
// and how many occurances of min occurs in a range.
// Uninitialized segments are assumed to be all 0, and thus
// count on those segments is R-L+1.
class SegmentTree
{
    private:
        struct node
        {
            node *lc = nullptr, *rc = nullptr;

            // minimum
            ull cnt;
            int min{0}, lazy{0};

            node(ull l, ull r) : cnt(r - l + 1) {}
        } *root = nullptr;

        ull limL, limR;


        // Propogate lazy changes to children if there exist lazy changes.
        // Children are created as needed.
        void pushdown(node *p, ull L, ull R)
        {
            // No lazy changes to propogate.
            if (!p->lazy)
                return;

            ull mid = (L + R) >> 1;
            if (p->lc == nullptr)
                p->lc = new node(L, mid);

            // p->lc->min += p->lazy, p->lc->lazy += p->lazy;
            p->lc->min = p->lazy, p->lc->lazy = p->lazy;

            if (p->rc == nullptr)
                p->rc = new node(mid + 1, R);

            // p->rc->min += p->lazy, p->rc->lazy += p->lazy;
            p->rc->min = p->lazy, p->rc->lazy = p->lazy;

            p->lazy = 0;
        }


        // Given two <min, occurances> pairs, return
        // minimum of them, adding occurance count if equal.
        pair<int, ull> merge(pair<int, ull> a, pair<int, ull> b)
        {
            if (a.first < b.first)
                return a;
            if (b.first < a.first)
                return b;
            return {a.first, a.second + b.second};
        }

        void upd(ull l, ull r, int k, node *&p, ull L, ull R)
        {
            // If p not initialized, initialize to [L, R)
            if (p == nullptr)
                p = new node(L, R);

            // Node p's segment [L, R] is a subsegment (or equal) to
            // the updating segment [l,r]. Just propogate changes to p.
            if (l <= L && R <= r)
            {
                // p->min += k, p->lazy += k;
                p->min = k, p->lazy = k;
                return;
            }

            // We are concerned with some subset of current node's interval.
            // Ensure we propogate down changes to subintervals.
            pushdown(p, L, R);

            ull mid = (L + R) >> 1;

            // We will be updating the left half somehow (start point l in first half).
            // Recurse into left child.
            if (l <= mid)
                upd(l, r, k, p->lc, L, mid);

            // We need to modify the right half, recurse into right child.
            if (r >= mid + 1)
                upd(l, r, k, p->rc, mid + 1, R);

            // No children exist means we are updating some subset of [L, R],
            // but there were no lazy changes pending, and l > mid and r < mid+1
            // These check if one or both children do not exist, meaning that child
            // is implicitly an all-0 segment, so the min of it is 0 and the count
            // is its length.
            // That means _this segment, p,_ has 0 as the min, and at least whatever
            // child is missing amount of 0s. The left and right missing branches set
            // count to the length of the missing child's segment, plus however many
            // zeroes are in the other child if its min is 0.
            if (p->lc == nullptr && p->rc == nullptr)
                p->min = 0,
                p->cnt = R - L + 1;
            else if (p->lc == nullptr)
                p->min = 0,
                p->cnt = mid - L + 1 + p->rc->cnt * !p->rc->min;
            else if (p->rc == nullptr)
                p->min = 0,
                p->cnt = R - mid + p->lc->cnt * !p->lc->min;
            // We have both children, so merge their min data to get this
            // segment's min+cnt.
            else
                tie(p->min, p->cnt) = merge({p->lc->min, p->lc->cnt}, {p->rc->min, p->rc->cnt});
        }

        // Query tree for value over [l, r]
        pair<int, ull> qry(ull l, ull r, node *p, ull L, ull R)
        {
            // No segment? Return 0 as min for segment, and number is
            // amount of overlap in node p (how much of [l, r] overlaps with
            // [L, R])
            if (p == nullptr)
                return {0, min(r, R) - max(l, L) + 1};

            // If query entirely contains this node, return
            // the count of this node's min.
            if (l <= L && R <= r)
                return {p->min, p->cnt};

            pushdown(p, L, R);

            ull mid = (L + R) >> 1;

            pair<int, ull> res = {INT_MAX, 0ull};

            if (l <= mid)
                res = merge(res, qry(l, r, p->lc, L, mid));
            if (r >= mid + 1)
                res = merge(res, qry(l, r, p->rc, mid + 1, R));
            return res;
        }

    public:
        SegmentTree(ull l, ull r) : root(nullptr), limL(l), limR(r) {}

        void upd(ull l, ull r, int k)
        {
            upd(l, r, k, root, limL, limR);
        }

        pair<int,ull> qry(ull l, ull r)
        {
            return qry(l, r, root, limL, limR);
        }
};

int main(void)
{
    string s;

    SegmentTree theTree(0ull, numeric_limits<ull>::max() - 1);

    while (!getline(cin, s).eof() && SZ(s) > 0)
    {
        ull start = 0, end = 0;
        auto [ptr, ec] = from_chars(s.c_str(), s.c_str() + SZ(s), start);
        from_chars(ptr + 1, s.c_str() + SZ(s), end);

        theTree.upd(start, end, 1);

        printf("%llu - %llu\n", start, end);
    }

    // cin.ignore();

    ull fresh = 0ull;
    while (!getline(cin, s).eof())
    {
        fputs(s.c_str(), stdout);
        fputs(" is ", stdout);

        ull id;
        auto [ptr, ec] = from_chars(s.c_str(), s.c_str() + SZ(s), id);
        if (theTree.qry(id, id).first)
        {
            fresh++;
            fputs("fresh",stdout);
        }
        else
            fputs("spoiled", stdout);

        printf(", fresh=%llu\n", fresh);
    }

    printf("%llu\n", fresh);

    // Number of fresh is how many non-zero, so
    // get number of 0 over whole thing (this access root node),
    // and subtract it from original tree range [0..ULONGLONGMAX-1].
    printf("%llu\n", numeric_limits<ull>::max() - theTree.qry(0ull, numeric_limits<ull>::max() - 1).second);
    return 0;
}
