# Local Sidereal Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

Sidereal time describes orientation relative to the celestial reference frame. Local mean sidereal time is the right ascension on the meridian in the mean equinox convention. Apparent sidereal time additionally accounts for nutation. A sidereal rotation takes about 23 h 56 min of nominal solar time.

Set d=U/D−10957.5 days and H=18.697374558+24.06570982441908d+longitude/15 hours. Wrap H modulo 24 and floor 3600H for the fine display. For stability split d into whole and partial days. Discard the integer number of 24-hour rotations. Accumulate the excess 0.06570982441908 using integer units of 10⁻¹⁴ hours and modular reduction before adding the fraction. Divide the remaining angular seconds to the next visible unit by 24.06570982441908/24 before rounding up to milliseconds.
