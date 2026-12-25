/* Fluid Games entry for Heroes III (VCMI) */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define PATH(buf, ...) do { if (snprintf(buf, sizeof buf, __VA_ARGS__) >= (int)sizeof buf) return 1; } while (0)

int main(void)
{
    const char *root = getenv("U1_GAME_ROOT");
    const char *runtime = getenv("U1_GAME_RUNTIME");
    const char *save = getenv("U1_GAME_SAVE");
    if (!root || !runtime || !save || root[0]!='/' || runtime[0]!='/' || save[0]!='/' || !getenv("DOOM_U1_DATA_FD")) {
        fputs("Launch Heroes III from Fluid Games.\n", stderr);
        return 1;
    }
    char src[1024], dst[1024], dir[1024], libs[2048];
    const char *names[] = {"Data", "Maps", "Mp3"};
    if (mkdir(save, 0755) && errno != EEXIST) { perror(save); return 1; }
    PATH(dir, "%s/vcmi", save);
    struct stat folder;
    if ((mkdir(dir, 0755) && errno != EEXIST) || lstat(dir,&folder) || !S_ISDIR(folder.st_mode)) return 1;
    for (int i = 0; i < 3; ++i) {
        struct stat st;
        PATH(src, "%s/%s", root, names[i]);
        PATH(dst, "%s/vcmi/%s", save, names[i]);
        int existing = !lstat(dst, &st);
        if ((existing && !S_ISLNK(st.st_mode)) || (!existing && errno != ENOENT)) {
            fprintf(stderr, "Preserving existing path %s\n", dst);
            return 1;
        }
        if (lstat(src, &st) || !S_ISDIR(st.st_mode)) {
            if (i < 2) { fprintf(stderr, "Missing folder: %s\n", names[i]); return 1; }
            if (existing && unlink(dst)) return 1;
            continue;
        }
        if (existing && unlink(dst)) return 1;
        if (symlink(src, dst)) { perror(dst); return 1; }
    }
    if (setenv("XDG_DATA_HOME", save, 1) || setenv("XDG_CONFIG_HOME", save, 1) ||
        setenv("XDG_CACHE_HOME", save, 1))
        return 1;

    /* default settings on first run only */
    PATH(dst, "%s/vcmi/settings.json", save);
    if (lstat(dst, &folder)) {
        if (errno != ENOENT) return 1;
        PATH(src, "%s/defaults/settings.json", runtime);
        FILE *in = fopen(src, "rb"), *out = in ? fopen(dst, "wbx") : NULL;
        if (!out) { perror("settings"); return 1; }
        for (int c; (c = fgetc(in)) != EOF;) fputc(c, out);
        int bad = ferror(in) || ferror(out);
        fclose(in);
        if (fclose(out) || bad) { unlink(dst); return 1; }
    } else if (!S_ISREG(folder.st_mode)) return 1;

    const char *audio = getenv("U1_GAME_AUDIO_CARD");
    if (setenv("SDL_VIDEODRIVER", "dummy", 1) || setenv("SDL_RENDER_DRIVER", "software", 1) ||
        setenv("SDL_AUDIODRIVER", audio && *audio ? "alsa" : "dummy", 1) ||
        setenv("SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS", "1", 1))
        return 1;

    PATH(dst, "%s/launch.log", save);
    int logfd = open(dst, O_WRONLY | O_CREAT | O_TRUNC | O_NOFOLLOW, 0600);
    if (logfd < 0 || dup2(logfd, 2)<0 || dup2(logfd, 1)<0) return 1;
    if (logfd > 2) close(logfd);

    PATH(dir, "%s/engine", runtime);
    PATH(libs, "/userdata/fluid-mali-g52/lib:%s/engine:%s/lib", runtime, runtime);
    if (setenv("LD_LIBRARY_PATH", libs, 1)) return 1;
    if (chdir(dir)) { perror(dir); return 1; }
    char *args[] = {"./vcmiclient", "--nointro", "--disable-video", NULL};
    execv(args[0], args);
    perror("vcmiclient");
    return 1;
}
