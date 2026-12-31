#define _GNU_SOURCE

#include <errno.h>
#include <sched.h>
#include <stdio.h>
#include <string.h>
#include <sys/mount.h>
#include <unistd.h>

int main(int argc, char** argv) {
    int idx = 1;
    int clean_env = 0;

    if (idx < argc && strcmp(argv[idx], "--clean-env") == 0) {
        clean_env = 1;
        idx++;
    }
    if (idx >= argc) {
        fprintf(stderr, "teegris_exec: missing command\n");
        return 1;
    }

    // Enter a private mount namespace so TEE daemons always execute and load
    // libraries/TAs from ramdisk /vendor (00:02), never from stock /dev/block/dm-4.
    if (unshare(CLONE_NEWNS) != 0) {
        fprintf(stderr, "teegris_exec: unshare(CLONE_NEWNS) failed: %s\n", strerror(errno));
        return 2;
    }

    // Receive future mounts (e.g. /data after decrypt) from OrangeFox/init,
    // but never propagate our /vendor detach/bind back to the parent namespace.
    if (mount(NULL, "/", NULL, MS_REC | MS_SLAVE, NULL) != 0) {
        fprintf(stderr, "teegris_exec: mount(/, MS_REC|MS_SLAVE) failed: %s\n", strerror(errno));
        return 3;
    }

    // Detach any stock /vendor mount currently shadowing ramdisk /vendor.
    while (umount2("/vendor", MNT_DETACH) == 0) {
    }

    // Bind ramdisk /vendor onto itself as a private mount so subsequent mounts
    // of /dev/block/dm-4 in the parent namespace cannot shadow it here.
    if (mount("/vendor", "/vendor", NULL, MS_BIND, NULL) != 0) {
        fprintf(stderr, "teegris_exec: bind /vendor failed: %s\n", strerror(errno));
        return 4;
    }
    if (mount(NULL, "/vendor", NULL, MS_PRIVATE, NULL) != 0) {
        fprintf(stderr, "teegris_exec: mount(/vendor, MS_PRIVATE) failed: %s\n", strerror(errno));
        return 5;
    }

    if (clean_env) {
        char* empty_env[] = {NULL};
        execve(argv[idx], &argv[idx], empty_env);
    } else {
        execv(argv[idx], &argv[idx]);
    }
    fprintf(stderr, "teegris_exec: exec %s failed: %s\n", argv[idx], strerror(errno));
    return 127;
}
