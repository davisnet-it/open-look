/* Linux adapters for optional Solaris desktop services. */
#include "linux_port.h"
#include "support/ce.h"
#include <errno.h>
#ifdef __FreeBSD__

struct fm_mount_snapshot {
    size_t size;
    size_t offset;
    unsigned char data[];
};

static int fm_mount_read(void *cookie, char *buffer, int length)
{
    struct fm_mount_snapshot *snapshot = cookie;
    size_t count = snapshot->size - snapshot->offset;

    if (length <= 0)
        return 0;

    if (count > (size_t)length)
        count = (size_t)length;

    memcpy(buffer, snapshot->data + snapshot->offset, count);
    snapshot->offset += count;

    return (int)count;
}

static int fm_mount_close(void *cookie)
{
    free(cookie);
    return 0;
}

FILE *fm_openmnttab(void)
{
    struct statfs *mounts;
    struct fm_mount_snapshot *snapshot;
    FILE *stream;
    int count = getmntinfo(&mounts, MNT_NOWAIT);
    size_t size;

    if (count <= 0)
        return NULL;

    if ((size_t)count > (SIZE_MAX - sizeof(*snapshot)) /
                         sizeof(*mounts)) {
        errno = EOVERFLOW;
        return NULL;
    }

    size = (size_t)count * sizeof(*mounts);
    snapshot = malloc(sizeof(*snapshot) + size);

    if (!snapshot)
        return NULL;

    snapshot->size = size;
    snapshot->offset = 0;
    memcpy(snapshot->data, mounts, size);

    stream = funopen(snapshot, fm_mount_read, NULL,
                     NULL, fm_mount_close);

    if (!stream)
        free(snapshot);

    return stream;
}

int fm_getmntent(FILE *stream, struct mnttab *entry)
{
    static struct statfs mnt;

    if (fread(&mnt, sizeof(mnt), 1, stream) != 1)
        return -1;

    entry->mnt_special = mnt.f_mntfromname;
    entry->mnt_mountp = mnt.f_mntonname;
    entry->mnt_fstype = mnt.f_fstypename;
    entry->mnt_mntopts = (mnt.f_flags & MNT_RDONLY) ? "ro" : "rw";
    entry->mnt_time = "0";

    return 0;
}

#else

FILE *fm_openmnttab(void)
{
    return fopen(MNTTAB, "r");
}

int fm_getmntent(FILE *stream, struct mnttab *entry)
{
    struct mntent *mnt = getmntent(stream);
    if (!mnt) return -1;
    entry->mnt_special = mnt->mnt_fsname;
    entry->mnt_mountp = mnt->mnt_dir;
    entry->mnt_fstype = mnt->mnt_type;
    entry->mnt_mntopts = mnt->mnt_opts;
    entry->mnt_time = "0";
    return 0;
}

#endif
int volmgt_running(void) { return 0; }
int volmgt_check(char *path) { (void)path; errno = ENOSYS; return 0; }
/* File Manager's original -C mode handles absent Classing Engine services. */
int ce_begin(void *unused) { (void)unused; return ENOSYS; }
CE_NAMESPACE ce_get_namespace_id(char *name) { (void)name; return NULL; }
CE_ATTRIBUTE ce_get_attribute_id(CE_NAMESPACE ns, char *name)
{ (void)ns; (void)name; return NULL; }
char *ce_get_attribute(CE_NAMESPACE ns, CE_ENTRY e, CE_ATTRIBUTE attr)
{ (void)ns; (void)e; (void)attr; return NULL; }
CE_ENTRY ce_get_entry(CE_NAMESPACE ns, int count, ...)
{ (void)ns; (void)count; return NULL; }

char *media_findname(char *name) { (void)name; errno = ENOSYS; return NULL; }

int fm_snprintf(char *buffer, size_t size, const char *format, ...)
{
    va_list args;
    int length;
    va_start(args, format);
    length = vsnprintf(buffer, size, format, args);
    va_end(args);
    if (length < 0 || (size_t)length >= size) {
        fputs("filemgr: formatted path or command exceeds its buffer\n", stderr);
        exit(EXIT_FAILURE);
    }
    return length;
}
char *fm_hasmntopt(struct mnttab *entry, const char *option)
{
#ifdef __FreeBSD__
    return strcmp(entry->mnt_mntopts, option) == 0
        ? entry->mnt_mntopts : NULL;
#else
    struct mntent mnt = {0};
    mnt.mnt_opts = entry->mnt_mntopts;
    return hasmntopt(&mnt, option);
#endif
}
