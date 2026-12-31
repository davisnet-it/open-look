/*
 * Implements the sys read routines used by the XView notify module.
 *
 * (c) Copyright 1989 Sun Microsystems, Inc.
 * Sun design patents pending in the U.S. and foreign countries.
 *
 * Adapted to the CMake build system by Tomaz Stih
 *
 */
#include <xview_private/sys_read_.h>
#ifdef __FreeBSD__
#include <unistd.h>
#endif
#ifndef SVR4
#ifndef __linux__
#ifdef __FreeBSD__
#include <sys/syscall.h>
#else
#include <syscall.h>
#endif
#else
#include "linux_select.h"
#endif
#else /* SVR4 */
#include <sys/syscall.h>
#endif /* SVR4 */
#include <xview_private/ntfy.h>

extern ssize_t __read(int fd, void *buf, size_t count);

pkg_private ssize_t
notify_read(int fd, void *buf, size_t nbytes)
{
#if defined(__FreeBSD__)
    return (ssize_t)__syscall((quad_t)SYS_read, fd, buf, nbytes);
#elif !defined(__linux__)
    return (syscall(SYS_read, fd, buf, nbytes));
#else
#ifdef __GLIBC__
    return (__read(fd, buf, nbytes));
#else
    return (sys_read(fd, buf, (off_t)nbytes));
#endif
#endif
}
