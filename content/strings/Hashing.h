/**
 * Author: 
 * Date: 
 * Description: 
 */
#pragma once
using u64 = uint64_t;
struct StringHash { // write the gen.cpp line first
    static constexpr u64 mod = (1ull<<61) - 1;
    static inline const u64 base = uniform_int_distribution<ll>(256, mod - 1)(rng);
    ll n;
    vector<u64> hash, pow;
    static u64 add(u64 a, u64 b) {
        a += b; 
        if (a >= mod) a -= mod;
        return a;
    }
	static u64 mul(u64 a, u64 b) const {
		__uint128_t z = (__uint128_t)a * b;
		u64 x = (u64)(z & mod) + (u64)(z >> 61);
		if (x >= mod) x -= mod;
		return x;
	}
    StringHash(const string& s) : n(s.size()), 
        hash(n + 1), pow(n + 1, 1)
    {
        for (ll i = 0; i < n; i++) {
            pow[i + 1] = mul(pow[i], base);
            hash[i + 1] = add(mul(hash[i], base), s[i]);
        }
    }
    u64 get(ll l, ll r) const { // returns hash for s[l..r]
        u64 x = add(hash[r+1], mod - mul(hash[l], pow[r-l+1]));
        return x;
    }
    u64 concatenate(u64 h_a, u64 h_b, ll len_b) const {
        return add(mul(h_a, pow[len_b]), h_b);
    }
};