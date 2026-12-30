# Local Sidereal Clock

Sidereal time describes orientation relative to the celestial reference frame. Local mean sidereal time is the right ascension on the meridian in the mean equinox convention. Apparent sidereal time additionally accounts for nutation. A sidereal rotation takes about 23 h 56 min of nominal solar time.

The InfiltratorOS clock resource `sidereal` implements the [Local Sidereal Clock reference](docs/reference/README.md). The reference covers the selected historical convention, calculations, numerical limits, worked examples, vocabulary, public interface and sources.

- [Offline reconstruction and independent testing](docs/reference/REBUILD.md)
- [Feature and evidence register](docs/reference/COVERAGE.md)
- [Illustrated reading guide](docs/GUIDE.pdf)
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Local Sidereal Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

This is a compact linear approximation with a UTC-like input. It does not supply DUT1, TT, nutation or a full precession model. Treat its epoch as a numerical reference, distinct from a rigorous TT definition of J2000. A sky pointing calculation needs its own precision assessment.
