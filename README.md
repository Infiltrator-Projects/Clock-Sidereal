# Local Sidereal Clock

Local mean sidereal time (LST) tracks Earth's rotation relative to the celestial reference frame, rather than the Sun. It helps describe which right ascension is crossing the local meridian.

At the model's J2000 reference instant, 1 January 2000 at 12:00 UTC, Greenwich reads approximately 18:41:50 LST. At longitude 15 degrees east the same model reads 19:41:50 LST. These are calculated reference values, not observations.

## Version 1.0.17

The review reproduced no clock-specific defect in the previous build. The rewrite retains the documented display rules and checks refresh boundaries, failed calls and short output buffers.

This freestanding C++20 module implements the existing version 1 clock interface. It has no dynamic imports, startup constructors or runtime library dependencies. The pinned Common checkout supplies the public interface, test loader and packaging helpers. Neither build requires ICU.

## Build and test

Use a Linux checkout with Git, GNU Make, GCC and G++ with C++20 support, binutils, Bash and dpkg.

```sh
git submodule update --init --recursive
make -j4 check
make -j4 audit-authorities
make -j4 sanitise
```

Use `make deb` for portable amd64 and `make native-deb` for a trained native package. The release workflow tests rewrite branches. Publication runs only on main.

[Illustrated guide](docs/GUIDE.pdf) · [Clock model](docs/MODEL.md) · [Benchmarks](docs/COMPARISON.md) · [Verification](docs/VALIDATION.md) · [Packaging](docs/PACKAGING.md) · [Source history](SOURCE.md)
