# How the clock works

The [entry points](../src/provider.cpp) expose immutable metadata and two callbacks. The provider validates input before calculating a reading. The [formatter](../src/format.hpp) measures the UTF-8 bytes before committing any output. A buffer needs the entire label plus its final zero byte. Failed calls preserve the previous buffer and length.

[Clock rules](../src/clock.hpp) select the next visible transition from the supplied instant. Timers are positive integral milliseconds. All evaluation state is private to the call. There is no heap, file access, global locale or background polling thread.

Form JD = 2440587.5 + Unix microseconds / 86400000000. For D = JD - 2451545.0, compute Greenwich mean sidereal hours = 18.697374558 + 24.06570982441908 × D. Add east-positive longitude / 15, wrap modulo 24 and floor displayed fields. For scheduling, divide the remaining sidereal seconds by the sidereal-to-civil rate before rounding milliseconds upward.

[The ABI check](../tools/check-elf.sh) fails the build on unexpected exports, imports, shared libraries or startup hooks. The final Debian payload is extracted and tested again.
