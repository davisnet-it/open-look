# OpenLook on FreeBSD

It all started in September 2026.

I've always had a soft spot for classic UNIX workstations,
particularly Sun Microsystems and the OpenWindows desktop environment.

I came across [Tomaz Stih's OpenLook project](https://github.com/retro-vault/open-look)
and decided to try running it natively on FreeBSD 15.1 amd64.

It wasn't simply a matter of recompiling the sources. Getting XView and
OLWM to work required quite a few changes to the code, including system
calls, terminal handling, RPC, data types, and compatibility with modern
compilers. After many attempts, fixes, and tests, it finally worked.

In December 2026, after upgrading my workstation to FreeBSD 15.2,
I revisited the project. In the meantime, Tomaz had significantly
extended the original repository, adding new applications and, most
importantly for me, the original Sun DeskSet File Manager.

I recovered my September changes, merged them with the new upstream
codebase, and adapted the new components to FreeBSD.

The result is a working native OpenLook desktop on FreeBSD 15.2 amd64,
including:

- OLWM, with virtual desktops
- XView and OLGX
- Sun DeskSet File Manager
- Command Tool and Shell Tool
- Text Editor
- Clock and Calculator
- Disk Tool
- Workspace Properties

MosaiX is currently excluded from the build.

## Screenshots

![OpenLook desktop on FreeBSD](docs/screenshots/openlook-desktop.png)

![Sun DeskSet File Manager on FreeBSD](docs/screenshots/file-manager.png)

## Development and testing environment

All development, compilation, and testing were carried out on my
Sun Ultra 24 workstation:

- 8 GB RAM
- NVIDIA Quadro K2200
- 4 x 512 GB SSDs
- FreeBSD 15.2 amd64
- Clang 21

After all, OpenLook is running on a Sun again.

## Current status

The desktop and applications have been built and tested successfully.
This is still a work in progress, with more testing and code cleanup
to be done.

## Acknowledgements

Many thanks to Tomaz Stih for bringing OpenLook and XView back to
modern UNIX systems, and to the original Sun Microsystems engineers
who created this remarkable desktop environment.

Some things are worth keeping alive.
