/*
 * Declares public XView interfaces, types, and attributes for sys
 * read.
 *
 * (c) Copyright 1989 Sun Microsystems, Inc.
 * Sun design patents pending in the U.S. and foreign countries.
 *
 * Adapted to the CMake build system by Tomaz Stih
 *
 */
#if !defined(SYS_READ__H)
#define SYS_READ__H

#include <sys/types.h>
#include <xview/pkg.h>
#include <xview_private/ntfy.h>


pkg_private ssize_t notify_read(int fd, void *buf, size_t nbytes);

#endif
