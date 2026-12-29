// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "format.hpp"

namespace dial {

constexpr bool valid(Input x) noexcept { return x.lon>=-180 && x.lon<=180; }
inline constexpr long double rate = 24.06570982441908L/24;
inline constexpr Time j2000 = 10957*day + day/2;

// Remove complete turns before adding the sub-day phase. Even hundreds
// of millennia from the origin this preserves sub-millisecond changes.
constexpr long double phase(Input x) noexcept
{
    const Time days = floor_div(x.us,day) - j2000/day;
    const Time fraction = modulo(x.us,day) - day/2;
    // Express the daily excess in units of 10^-14 hour. Removing whole
    // turns per Julian century keeps both products inside signed 64 bits
    // across the complete input range, before the first floating conversion.
    constexpr Time unit=100'000'000'000'000LL;
    constexpr Time extra=6'570'982'441'908LL;
    constexpr Time century=36'525;
    constexpr Time turns=24*unit;
    const Time drift=(days/century)*(century*extra%turns)+(days%century)*extra;
    const long double reduced=(drift%turns)*(3600.0L/unit);
    const long double seconds = reduced + 18.697374558L*3600
        + fraction*rate/second + static_cast<long double>(x.lon)*240;
    const long double t = seconds - static_cast<Time>(seconds/86400)*86400;
    return t < 0 ? t+86400 : t;
}
struct Reading { unsigned seconds; bool fine; };
constexpr Reading read(Input x) noexcept
{
    return {static_cast<unsigned>(phase(x)),x.fine};
}
constexpr std::uint32_t next(Input x) noexcept
{
    const auto now = phase(x);
    const unsigned span = x.fine ? 1 : 60;
    const auto end = (static_cast<unsigned>(now)/span+1)*span;
    const auto delay = (end-now)*1000/rate;
    const auto ms = static_cast<std::uint32_t>(delay);
    return ms + (delay>ms);
}
inline void write(Text &out, Reading v, bool vertical, const char *) noexcept
{
    out.hms(v.seconds,v.fine,vertical);
    out.suffix("LST",vertical);
}
static_assert(read({j2000,0,true,0,0}).seconds == 18*3600+41*60+50);
} // namespace dial
