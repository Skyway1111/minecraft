#include <bit>
#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>

using U = std::uint64_t;
constexpr U bit(int i) { return U{1} << i; }

static U mix(U x) {
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static U decoration(U w, U x, U z) {
    U s = w ^ 0x6a09e667f3bcc909ULL;
    U lo = mix(s), hi = mix(s + 0x9e3779b97f4a7c15ULL);
    auto next = [&]() {
        U out = std::rotl(lo + hi, 17) + lo;
        hi ^= lo;
        lo = std::rotl(lo, 49) ^ hi ^ (hi << 21);
        hi = std::rotl(hi, 28);
        return out >> 32;
    };
    auto oddWord = [&]() {
        U upper = next() << 32;
        // nextLongJ adds a sign-extended low word.
        return (upper + U(std::int32_t(next()))) | 1;
    };
    U a = oddWord();
    U b = oddWord();
    return w ^ (16 * (a*x + b*z));
}

// For each set of q observation positions, find a seed making all q bits zero.
template<int q, int width>
static bool panel(U x, U z, U zeros, int start) {
    constexpr int words = 1 << (width - 1);
    U col[words][64] = {};
    for (int r = 0; r < words*64; ++r) {
        U w = ~(zeros | (U(r >> 5) << start) | U(r & 31));
        U clear = ~decoration(w,x,z);
        for (; clear; clear &= clear-1)
            col[r/64][std::countr_zero(clear)] |= bit(r%64);
    }
    for (int i=0; i<64; ++i)
        for (int j=0; j<i; ++j)
            for (int k=0; k<j; ++k) {
                U a = col[0][i] & col[0][j] & col[0][k];
                for (int l=0; l<(q==3 ? 1 : k); ++l) {
                    if (a & (q==3 ? ~U{} : col[0][l])) continue;
                    int b = 1;
                    for (; b<words; ++b) {
                        auto c = col[b];
                        if (c[i] & c[j] & c[k] & (q==3 ? ~U{} : c[l])) break;
                    }
                    if (b==words) return false;
                }
            }
    return true;
}

static bool coordinate(std::string_view text, std::int64_t& v) {
    auto end = text.data() + text.size();
    auto [p, ec] = std::from_chars(text.data(), end, v);
    return ec == std::errc{} && p == end;
}

int main(int argc, char** argv) {
    std::int64_t x, z;
    if (argc != 3 || !coordinate(argv[1], x) || !coordinate(argv[2], z)) {
        std::cerr << "Usage: panels chunkX chunkZ\n";
        return 2;
    }
    std::vector<U> masks{0};
    for (int i=5; i<64; ++i) {
        masks.push_back(bit(i));
        for (int j=5; j<i; ++j) {
            masks.push_back(bit(i)|bit(j));
            for (int k=5; k<j; ++k) masks.push_back(bit(i)|bit(j)|bit(k));
        }
    }
    unsigned long long triples=0, quads=0, fail=0;
    #pragma omp parallel for schedule(dynamic, 16) reduction(+:triples,quads,fail)
    for (U t : masks) {
        for (int s=5; s+4<=64; s+=4) {
            if (t & (15ULL << s)) continue;
            ++triples;
            if (!panel<3,4>(x,z,t,s)) ++fail;
        }
        int need = 4 - std::popcount(t);
        for (int s=5; need && s+6<=64; s+=6) {
            if (t & (63ULL << s)) continue;
            ++quads;
            if (panel<4,6>(x,z,t,s)) --need;
        }
        if (need) ++fail;
    }
    std::cout << masks.size() << " masks, " << triples << " triple panels, "
              << quads << " quadruple panels, " << fail << " failures\n";
    return fail != 0;
}
