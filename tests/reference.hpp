// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Test-only model. Deliberately does not include any provider header.
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <numbers>
#include <string>

namespace reference {
using namespace std::chrono;
using Time = std::int64_t;
constexpr Time S=1'000'000, D=86'400*S;
struct Case { Time t; int z; bool fine; double lat,lon; };
inline Time wrap(Time x,Time d) { return (x%d+d)%d; }
inline std::string digits(Time x,int width=2)
{
    const auto s=std::to_string(x);
    return std::string(s.size()<static_cast<unsigned>(width) ? width-s.size() : 0,'0')+s;
}
inline std::string hms(Time t,bool fine)
{
    return digits(t/3600)+":"+digits(t/60%60)+(fine?":"+digits(t%60):"");
}
inline std::string expected_label(Case x)
{
    const long double since=x.t/static_cast<long double>(D)-10957.5L;
    const long double hours=18.697374558L+24.06570982441908L*since+x.lon/15.0L;
    return hms(wrap(static_cast<Time>(std::floor(hours*3600)),86400),x.fine)+" LST";
}
} // namespace reference
