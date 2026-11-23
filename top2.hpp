#pragma once
#include <bits/stdc++.h>
using namespace std;
// 色の異なる上位 2 つを保持する (cmp(x, y) が true なら x の方が良い)
template <class Data, class Color = int, class Cmp = less<Data>>
struct Top2 {
    using P = pair<Data, Color>;
    optional<P> a, b;
    // best : a
    // 2nd-best : b (a と色が異なる中での best)
    Cmp cmp;
    void push(const Data& d, const Color& c) {
        if (a && a->second == c) {
            if (cmp(d, a->first)) a->first = d;
        } else if (!a || cmp(d, a->first))
            b = a, a = P(d, c);
        else if (!b || cmp(d, b->first))
            b = P(d, c);
    }
    // 色 c 以外での best
    optional<P> get(const Color& c) const { return a && !(a->second == c) ? a : b; }
    void merge(const Top2& o) {
        for (auto& p : {o.a, o.b})
            if (p) push(p->first, p->second);
    }
    Top2& operator+=(const Top2& x) {
        merge(x);
        return *this;
    }
    Top2 operator+(const Top2& x) const { return Top2(*this) += x; }
};
